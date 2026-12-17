/**
 * 编译：执行一条编译命令，只返回结果，不碰 vscode，也不弹任何提示。
 * Go 和 C++ 的命令行分别由 goBuildCommand 和 cppFlags.cppBuildArgs 拼出。
 */
import { spawn } from 'child_process';
import { createHash } from 'crypto';
import * as fs from 'fs';
import * as path from 'path';

export interface CompileCommand {
    command: string;
    args: string[];
    /** 追加到 PATH 最前面的目录（编译器不在 PATH 里时） */
    extraPath?: string;
}

export type CompileResult =
    | { ok: true; stderr: string }
    | { ok: false; stderr: string; exitCode: number | null; spawnError?: Error };

/** 非 ASCII 字符转成 _uXXXX，避免二进制文件名在部分平台上出问题 */
export function toAsciiFilename(input: string): string {
    return Array.from(input)
        .map((ch) => {
            const code = ch.charCodeAt(0);
            return code < 128 ? ch : `_u${code.toString(16).padStart(4, '0')}`;
        })
        .join('');
}

/** 二进制放在源文件同目录，运行完即删 */
export function binaryPathFor(srcPath: string): string {
    const { dir, name } = path.parse(srcPath);
    const ext = process.platform === 'win32' ? '.exe' : '.bin';
    return path.join(dir, toAsciiFilename(name) + ext);
}

/** go build <额外参数> -o <二进制> <源文件>；额外参数必须在文件名前面：go 的 flag 解析遇到第一个非 flag 参数就停止 */
export function goBuildCommand(srcPath: string, goCommand: string, extraArgs: readonly string[]): CompileCommand {
    return { command: goCommand, args: ['build', ...extraArgs, '-o', binaryPathFor(srcPath), srcPath] };
}

function envWithPath(extraPath: string | undefined): NodeJS.ProcessEnv {
    if (!extraPath) {
        return process.env;
    }
    const key = Object.keys(process.env).find((k) => k.toUpperCase() === 'PATH') ?? 'PATH';
    return { ...process.env, [key]: `${extraPath}${path.delimiter}${process.env[key] ?? ''}` };
}

export function compile(cmd: CompileCommand): Promise<CompileResult> {
    return new Promise((resolve) => {
        let settled = false;
        const finish = (result: CompileResult): void => {
            if (!settled) {
                settled = true;
                resolve(result);
            }
        };

        let stderr = '';
        try {
            const child = spawn(cmd.command, cmd.args, { env: envWithPath(cmd.extraPath) });
            // g++ 的报错写在 stderr，个别工具写在 stdout，两路都收
            child.stdout.on('data', (chunk) => {
                stderr += chunk;
            });
            child.stderr.on('data', (chunk) => {
                stderr += chunk;
            });
            child.on('error', (err) => finish({ ok: false, stderr, exitCode: null, spawnError: err }));
            child.on('close', (code) =>
                finish(code === 0 ? { ok: true, stderr } : { ok: false, stderr, exitCode: code }),
            );
        } catch (err) {
            finish({ ok: false, stderr, exitCode: null, spawnError: err as Error });
        }
    });
}

/** 编译缓存键：编译命令（含参数、额外 PATH）+ 源文件内容，任一变化都要重新编译 */
export function buildSignature(cmd: CompileCommand, srcPath: string): string {
    const hash = createHash('sha1');
    hash.update(cmd.command);
    hash.update('\0');
    hash.update(cmd.extraPath ?? '');
    hash.update('\0');
    for (const arg of cmd.args) {
        hash.update(arg);
        hash.update('\0');
    }
    hash.update(fs.readFileSync(srcPath));
    return hash.digest('hex');
}
