/**
 * 一次评测：保存 → 编译 → 逐个运行 → 判定 → 推送结果。
 * 这是 judge 目录里唯一知道面板与编辑器存在的模块；compile / run / compare 只返回数据。
 */
import * as fs from 'fs';
import * as path from 'path';
import * as vscode from 'vscode';
import { languageOf, type Language } from '../../shared/language';
import type { Problem, RunResult, TestCase } from '../../shared/problem';
import { applyDebugLines, describeDebugChange } from '../editor/debugEdit';
import { logger } from '../logger';
import { compileOutput } from '../outputChannel';
import type { JudgePanel } from '../panel/JudgePanel';
import { writeProblem } from '../problem/testFile';
import { settings } from '../settings';
import { isOutputCorrect } from './compare';
import { binaryPathFor, buildSignature, compile, goBuildCommand, type CompileCommand, type CompileResult } from './compile';
import { resolveCppCompiler } from './cppCompiler';
import { cppBuildArgs, cppPchFlags, splitFlags } from './cppFlags';
import { ensurePch } from './cppPch';
import { extractReadMarker, unreadHint } from './readMarker';
import { killRunning, runBinary } from './run';

/** 插件自带的 C++ 头文件目录（相对插件根目录） */
export const CPP_SUPPORT_DIR = 'cpp';
export const DBG_HEADER = 'gocph-dbg.h';
/** 插件自带的 bits/stdc++.h 所在目录（给没有这个文件的 clang++ 用） */
export const FALLBACK_INCLUDE_DIR = 'include';

export class JudgeSession {
    private cancelled = false;
    /** 正在评测时为 true，避免连按 Alt+1 时两次评测互抢同一个二进制 */
    private running = false;
    /** 上一次成功编译的缓存：同源码、同编译命令不用再编译 */
    private lastBuild?: { srcPath: string; key: string };

    constructor(
        private readonly panel: JudgePanel,
        /** 插件安装目录，用来找自带的 dbg.h */
        private readonly extensionPath: string,
        /** 插件的全局存储目录，放预编译头 */
        private readonly storagePath: string,
        /** 更新状态栏文字（text 支持 $(icon) 语法） */
        private readonly setStatus?: (text: string, tooltip: string) => void,
    ) {}

    /** 全部运行：只编译一次，用例顺序执行，中途可停止；全部通过后按设置把 dbg 注释掉 */
    async runAll(problem: Problem): Promise<void> {
        const allPassed = await this.run(problem, problem.tests);
        if (allPassed && settings.commentDbgWhenAllPass()) {
            await this.commentDebugLines(problem.srcPath);
        }
    }

    async runSingle(problem: Problem, id: number): Promise<void> {
        const test = problem.tests.find((t) => t.id === id);
        if (!test) {
            logger.error('用例不存在', id);
            return;
        }
        await this.run(problem, [test]);
    }

    stop(): void {
        this.cancelled = true;
        killRunning();
    }

    /** 返回是否跑完了全部给定用例且都通过（编译失败、被停止、没有用例都算 false） */
    private async run(problem: Problem, tests: readonly TestCase[]): Promise<boolean> {
        if (this.running) {
            logger.log('已有评测在进行，忽略这次触发');
            return false;
        }
        this.running = true;
        this.cancelled = false;
        const language = languageOf(problem.srcPath) ?? 'go';
        const total = tests.length;
        try {
            this.setStatus?.('$(sync~spin) 运行中…', 'GoCPH: 正在编译 / 运行测试');
            if (!(await this.prepare(problem, language))) {
                this.setStatus?.('$(error) 编译失败', 'GoCPH: 编译失败，详情见「GoCPH」输出面板');
                return false;
            }
            const binPath = binaryPathFor(problem.srcPath);
            let passed = 0;
            for (const test of tests) {
                if (this.cancelled) {
                    logger.log('评测已取消');
                    break;
                }
                if (await this.judgeOne(problem.srcPath, binPath, test, language)) {
                    passed++;
                }
                this.setStatus?.(`$(sync~spin) 运行中 ${passed}/${total}`, 'GoCPH: 正在运行测试');
            }
            if (this.cancelled) {
                this.setStatus?.('$(debug-stop) 已停止', 'GoCPH: 评测已停止');
                return false;
            }
            const allPassed = total > 0 && passed === total;
            this.setStatus?.(
                allPassed ? `$(check) 全部通过 ${passed}/${total}` : `$(warning) 通过 ${passed}/${total}`,
                allPassed ? 'GoCPH: 全部用例通过' : 'GoCPH: 有用例没通过',
            );
            return allPassed;
        } finally {
            this.running = false;
            this.panel.post({ command: 'not-running' });
        }
    }

    /** 全部通过后收尾：注释掉 dbg 调用（只注释不取消），面板里已有的调试输出不受影响 */
    private async commentDebugLines(srcPath: string): Promise<void> {
        try {
            const document = await vscode.workspace.openTextDocument(srcPath);
            const result = await applyDebugLines(document, 'comment');
            if (result.action === 'commented') {
                logger.log('全部通过，自动注释调试代码', result.calls);
                this.panel.notify(`全部通过，${describeDebugChange(result)}（Alt+3 恢复）`, 'success');
            }
        } catch (err) {
            logger.error('自动注释调试代码失败', err);
        }
    }

    /** 按语言拼出编译命令 */
    private async compileCommand(srcPath: string, language: Language): Promise<CompileCommand> {
        if (language === 'go') {
            return goBuildCommand(srcPath, settings.goCommand(), settings.goArgs());
        }
        const compiler = resolveCppCompiler(settings.cppCompiler());
        const dbgHeader = path.join(this.extensionPath, CPP_SUPPORT_DIR, DBG_HEADER);
        const fallbackIncludeDir = path.join(this.extensionPath, CPP_SUPPORT_DIR, FALLBACK_INCLUDE_DIR);
        const options = {
            platform: process.platform,
            userFlags: splitFlags(settings.cppFlags()),
            sanitize: settings.cppSanitize(),
            includeHeader: dbgHeader,
            fallbackIncludeDir,
            srcPath,
            binPath: binaryPathFor(srcPath),
        };
        const plain = cppBuildArgs(options);
        const pch = await ensurePch({
            command: compiler.command,
            extraPath: compiler.extraPath,
            flags: cppPchFlags(plain),
            dbgHeader,
            fallbackIncludeDir,
            cacheRoot: path.join(this.storagePath, 'pch'),
            onBuildStart: () => this.panel.notify('正在预编译头文件：只在第一次或改了编译参数后做一次，之后编译会快很多'),
        });
        if (!pch.ok) {
            logger.error('预编译头失败，改为直接编译', pch.error);
        }
        const args = pch.ok ? cppBuildArgs({ ...options, includeHeader: pch.header }) : plain;
        return { command: compiler.command, args, extraPath: compiler.extraPath };
    }

    /** 保存源文件与用例文件，然后编译；编译失败把错误写进输出面板 */
    private async prepare(problem: Problem, language: Language): Promise<boolean> {
        try {
            const document = await vscode.workspace.openTextDocument(problem.srcPath);
            await document.save();
            writeProblem(problem);
        } catch (err) {
            logger.error('保存失败', err);
            this.panel.notify('保存文件失败，请手动保存后重试', 'error');
            return false;
        }

        compileOutput.hide();
        this.panel.post({ command: 'compiling-start', srcPath: problem.srcPath });
        const command = await this.compileCommand(problem.srcPath, language);
        const binPath = binaryPathFor(problem.srcPath);
        // 源码内容和编译命令都没变（比如只改了面板里的用例）就直接复用上次编译的程序
        const key = buildSignature(command, problem.srcPath);
        if (this.lastBuild?.srcPath === problem.srcPath && this.lastBuild.key === key && fs.existsSync(binPath)) {
            logger.log('源码和编译参数都没变，复用上次编译的程序');
            this.panel.post({ command: 'compiling-stop' });
            return true;
        }
        logger.log('编译', command.command, command.args.join(' '));
        const result = await compile(command);
        this.panel.post({ command: 'compiling-stop' });
        const ok = this.reportCompile(result, language);
        this.lastBuild = ok ? { srcPath: problem.srcPath, key } : undefined;
        return ok;
    }

    private reportCompile(result: CompileResult, language: Language): boolean {
        if (!result.ok) {
            logger.error('编译失败', result);
            const hint =
                language === 'go'
                    ? '提示: Go 是否已安装？请检查设置中的 Go命令。'
                    : '提示: C++ 编译器是否已安装？Windows 可以用 winget install BrechtSanders.WinLibs.POSIX.UCRT 安装，或在设置「C++编译器」里填写 g++ 的完整路径。';
            compileOutput.show(
                result.spawnError
                    ? `无法启动编译器：${result.spawnError.message}\n\n${hint}`
                    : `退出码: ${result.exitCode} 编译错误:\n${result.stderr}`,
            );
            this.panel.post({ command: 'not-running' });
            return false;
        }
        if (result.stderr.trim() && !settings.hideStderrWhenCompiledOk()) {
            compileOutput.show(`编译警告:\n${result.stderr}`);
        }
        return true;
    }

    private async judgeOne(srcPath: string, binPath: string, test: TestCase, language: Language): Promise<boolean> {
        this.panel.post({ command: 'running', srcPath, id: test.id });
        const raw = await runBinary(binPath, test.input, settings.timeoutMs(), { unlimitedStack: language === 'cpp' });
        const { stderr, read } = extractReadMarker(raw.stderr);
        const run = { ...raw, stderr };

        const stderrFails = !settings.ignoreStderr() && run.stderr.trim() !== '';
        const crashed = (run.code !== null && run.code !== 0) || run.signal !== null || stderrFails;
        const result: RunResult = {
            ...run,
            id: test.id,
            pass: !crashed && isOutputCorrect(test.output, run.stdout),
            unread: unreadHint(test.input, read),
        };
        logger.log('用例结果', test.id, result.pass, `${result.time}ms`);
        this.panel.post({ command: 'run-single-result', srcPath, result });
        return result.pass;
    }
}
