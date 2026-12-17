/**
 * C++ 格式化的纯逻辑（不依赖 vscode，可单测）：找 clang-format、拼参数、执行格式化。
 * 插件内置配置在 `cpp/clang-format.yml`（来自 funcdfs/Algorithm 根目录的 .clang-format）。
 */
import { spawn } from 'child_process';
import * as fs from 'fs';
import * as path from 'path';

function exe(name: string, platform: NodeJS.Platform): string {
    return platform === 'win32' && !name.toLowerCase().endsWith('.exe') ? `${name}.exe` : name;
}

function onPath(name: string, env: NodeJS.ProcessEnv, platform: NodeJS.Platform): boolean {
    const dirs = (env.PATH ?? env.Path ?? '').split(path.delimiter).filter(Boolean);
    return dirs.some((dir) => fs.existsSync(path.join(dir, exe(name, platform))));
}

/** 一个目录下以某个前缀开头的子目录（VS Code 扩展带版本号、winget 包带随机后缀） */
function versionedDirs(root: string, prefix: string): string[] {
    const join = path.win32.join;
    try {
        return fs
            .readdirSync(root)
            .filter((name) => name.startsWith(prefix))
            .map((name) => join(root, name));
    } catch {
        return [];
    }
}

/** Windows 上的常见安装位置，按优先级排列（固定用 Windows 路径分隔符，任何平台上生成结果一致） */
export function windowsClangFormatCandidates(env: NodeJS.ProcessEnv): string[] {
    const join = path.win32.join;
    const file = exe('clang-format', 'win32');
    const candidates: string[] = [];
    const local = env.LOCALAPPDATA;
    if (local) {
        candidates.push(join(local, 'Microsoft', 'WinGet', 'Links', file));
        const packages = join(local, 'Microsoft', 'WinGet', 'Packages');
        for (const dir of versionedDirs(packages, 'BrechtSanders.WinLibs')) {
            candidates.push(join(dir, 'mingw64', 'bin', file));
        }
        for (const dir of versionedDirs(packages, 'LLVM.LLVM')) {
            candidates.push(join(dir, 'LLVM', 'bin', file));
        }
    }
    for (const root of ['C:\\Program Files\\LLVM', 'C:\\Program Files (x86)\\LLVM']) {
        candidates.push(join(root, 'bin', file));
    }
    for (const root of ['C:\\msys64\\ucrt64', 'C:\\msys64\\mingw64', 'C:\\msys64\\clang64', 'C:\\msys64\\clangarm64', 'C:\\mingw64', 'C:\\MinGW']) {
        candidates.push(join(root, 'bin', file));
    }
    // 装了微软 C/C++ 扩展的话它自带一份 clang-format
    const home = env.USERPROFILE ?? env.HOME;
    if (home) {
        const extensions = join(home, '.vscode', 'extensions');
        for (const dir of versionedDirs(extensions, 'ms-vscode.cpptools')) {
            candidates.push(join(dir, 'LLVM', 'bin', file));
        }
    }
    return candidates;
}

/**
 * 找到要用的 clang-format：设置里填了就用设置的；否则 PATH 里找；Windows 再找常见安装位置。
 * 都找不到返回 undefined（调用方负责提示用户安装）。
 */
export function resolveClangFormat(
    setting: string,
    platform: NodeJS.Platform = process.platform,
    env: NodeJS.ProcessEnv = process.env,
): string | undefined {
    if (setting.trim()) {
        return setting.trim();
    }
    if (onPath('clang-format', env, platform)) {
        return 'clang-format';
    }
    if (platform !== 'win32') {
        return undefined;
    }
    return windowsClangFormatCandidates(env).find((p) => fs.existsSync(p));
}

/** 用 clang-format 格式化一段 C++ 源码，返回格式化后的文本 */
export function runClangFormat(command: string, styleFile: string, filename: string, text: string): Promise<string> {
    return new Promise((resolve, reject) => {
        let stdout = '';
        let stderr = '';
        let child: ReturnType<typeof spawn>;
        try {
            child = spawn(command, [`--style=file:${styleFile}`, `--assume-filename=${filename}`], {
                stdio: ['pipe', 'pipe', 'pipe'],
            });
        } catch (err) {
            reject(err as Error);
            return;
        }
        child.stdout?.on('data', (chunk) => {
            stdout += chunk;
        });
        child.stderr?.on('data', (chunk) => {
            stderr += chunk;
        });
        child.on('error', (err) => reject(err));
        child.on('close', (code) => {
            if (code === 0) {
                resolve(stdout);
            } else {
                reject(new Error(stderr.trim() || `clang-format 退出码 ${code}`));
            }
        });
        child.stdin?.once('error', () => undefined);
        child.stdin?.end(text);
    });
}

/** 插件自带的 clang-format 配置路径 */
export function bundledStyleFile(extensionPath: string): string {
    return path.join(extensionPath, 'cpp', 'clang-format.yml');
}
