/**
 * 打开 C++ 文件时，把插件自带 dbg.h 的位置告诉已安装的 C++ 语言服务（写在用户设置里，一台机器配一次）：
 * - clangd：clangd.fallbackFlags（只对没有 compile_commands.json 的文件生效，不影响正经的 CMake 工程）；
 * - 微软 C/C++ 扩展：C_Cpp.default.forcedInclude / includePath / defines / cppStandard。
 *
 * 只改插件自己的条目，值没变就不写；插件升级换了安装目录会自动改成新路径。
 * 「gocph.配置C++语言服务」关掉时把插件加过的条目清掉。
 */
import * as path from 'path';
import * as vscode from 'vscode';
import { languageOfId } from '../../shared/language';
import { CPP_SUPPORT_DIR, DBG_HEADER, FALLBACK_INCLUDE_DIR } from '../judge/session';
import { logger } from '../logger';
import { settings } from '../settings';
import { clangdFallbackFlags, cppToolsSettings, type CppLspPaths, type CppToolsSettings } from './cppLspFlags';

const CLANGD_IDS = ['llvm-vs-code-extensions.vscode-clangd'];
const CPPTOOLS_IDS = ['ms-vscode.cpptools', 'anysphere.cpptools'];

const installed = (ids: readonly string[]): boolean => ids.some((id) => vscode.extensions.getExtension(id) !== undefined);

/** 只看用户设置这一层，工作区里的设置是用户自己的，不碰 */
function globalValue<T>(section: string, key: string): T | undefined {
    return vscode.workspace.getConfiguration(section).inspect<T>(key)?.globalValue;
}

async function updateIfChanged(section: string, key: string, value: unknown): Promise<boolean> {
    if (JSON.stringify(globalValue(section, key)) === JSON.stringify(value)) {
        return false;
    }
    await vscode.workspace.getConfiguration(section).update(key, value, vscode.ConfigurationTarget.Global);
    return true;
}

async function syncClangd(paths: CppLspPaths, enabled: boolean): Promise<boolean> {
    const existing = globalValue<string[]>('clangd', 'fallbackFlags') ?? [];
    const next = clangdFallbackFlags(existing, paths, enabled);
    return updateIfChanged('clangd', 'fallbackFlags', next.length > 0 ? next : undefined);
}

async function syncCppTools(paths: CppLspPaths, enabled: boolean): Promise<boolean> {
    const keys = ['forcedInclude', 'includePath', 'defines', 'cppStandard'] as const;
    const existing: CppToolsSettings = {};
    for (const key of keys) {
        Object.assign(existing, { [key]: globalValue('C_Cpp', `default.${key}`) });
    }
    const next = cppToolsSettings(existing, paths, enabled);
    let changed = false;
    for (const key of keys) {
        changed = (await updateIfChanged('C_Cpp', `default.${key}`, next[key])) || changed;
    }
    return changed;
}

async function sync(paths: CppLspPaths): Promise<void> {
    const enabled = settings.configureCppLsp();
    try {
        const clangd = installed(CLANGD_IDS) && (await syncClangd(paths, enabled));
        const cpptools = installed(CPPTOOLS_IDS) && (await syncCppTools(paths, enabled));
        if (clangd) {
            logger.log(`[cppLsp] 已${enabled ? '写入' : '清除'} clangd.fallbackFlags`);
            // clangd 只在启动时读 fallbackFlags；它自己也会提示重启，这里直接重启省一步
            void vscode.commands.executeCommand('clangd.restart').then(undefined, () => undefined);
        }
        if (cpptools) {
            logger.log(`[cppLsp] 已${enabled ? '写入' : '清除'} C_Cpp.default.*`);
        }
    } catch (err) {
        logger.error(`[cppLsp] 写入语言服务设置失败: ${String(err)}`);
    }
}

export function registerCppLsp(extensionPath: string): vscode.Disposable {
    const supportDir = path.join(extensionPath, CPP_SUPPORT_DIR);
    const paths: CppLspPaths = {
        header: path.join(supportDir, DBG_HEADER),
        includeDir: path.join(supportDir, FALLBACK_INCLUDE_DIR),
    };

    // 每个窗口只在第一次碰到 C++ 文件时同步一次，纯 Go 用户不会被改设置
    let synced = false;
    const syncOnce = (document: vscode.TextDocument): void => {
        if (!synced && languageOfId(document.languageId) === 'cpp') {
            synced = true;
            void sync(paths);
        }
    };
    vscode.workspace.textDocuments.forEach(syncOnce);

    return vscode.Disposable.from(
        vscode.workspace.onDidOpenTextDocument(syncOnce),
        vscode.workspace.onDidChangeConfiguration((event) => {
            if (event.affectsConfiguration('gocph.配置C++语言服务')) {
                synced = true;
                void sync(paths);
            }
        }),
        // 先装插件、后装 clangd / C/C++ 扩展的情况
        vscode.extensions.onDidChange(() => {
            if (synced) {
                void sync(paths);
            }
        }),
    );
}
