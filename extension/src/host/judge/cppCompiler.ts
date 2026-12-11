/**
 * 找 C++ 编译器：设置里填了就用设置的；否则先在 PATH 里找默认编译器，
 * 找不到时再看 Windows 上的常见安装位置（winget 装的 WinLibs、MSYS2）。
 * VS Code 启动后才装的编译器不在当前进程的 PATH 里，靠这一步也能找到，不用重启 VS Code。
 */
import * as fs from 'fs';
import * as path from 'path';
import { cppDefaultCompiler } from './cppFlags';

export interface ResolvedCompiler {
    command: string;
    /** 编译器所在目录不在 PATH 里时，编译时要临时加进 PATH */
    extraPath?: string;
}

function exe(name: string, platform: NodeJS.Platform): string {
    return platform === 'win32' && !name.toLowerCase().endsWith('.exe') ? `${name}.exe` : name;
}

function onPath(name: string, env: NodeJS.ProcessEnv, platform: NodeJS.Platform): boolean {
    const dirs = (env.PATH ?? env.Path ?? '').split(path.delimiter).filter(Boolean);
    return dirs.some((dir) => fs.existsSync(path.join(dir, exe(name, platform))));
}

/** Windows 上的常见安装位置，按优先级排列 */
export function windowsCandidates(env: NodeJS.ProcessEnv, name: string): string[] {
    const file = exe(name, 'win32');
    const candidates: string[] = [];
    const local = env.LOCALAPPDATA;
    if (local) {
        candidates.push(path.join(local, 'Microsoft', 'WinGet', 'Links', file));
        const packages = path.join(local, 'Microsoft', 'WinGet', 'Packages');
        try {
            for (const dir of fs.readdirSync(packages)) {
                if (dir.startsWith('BrechtSanders.WinLibs')) {
                    candidates.push(path.join(packages, dir, 'mingw64', 'bin', file));
                }
            }
        } catch {
            // 没装过 winget 包
        }
    }
    for (const root of ['C:\\msys64\\ucrt64', 'C:\\msys64\\mingw64', 'C:\\mingw64', 'C:\\MinGW']) {
        candidates.push(path.join(root, 'bin', file));
    }
    return candidates;
}

export function resolveCppCompiler(
    setting: string,
    platform: NodeJS.Platform = process.platform,
    env: NodeJS.ProcessEnv = process.env,
): ResolvedCompiler {
    if (setting.trim()) {
        return { command: setting.trim() };
    }
    const name = cppDefaultCompiler(platform);
    if (platform !== 'win32' || onPath(name, env, platform)) {
        return { command: name };
    }
    const found = windowsCandidates(env, name).find((p) => fs.existsSync(p));
    return found ? { command: found, extraPath: path.dirname(found) } : { command: name };
}
