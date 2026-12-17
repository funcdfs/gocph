import * as fs from 'fs';
import * as os from 'os';
import * as path from 'path';
import { afterAll, describe, expect, it } from 'vitest';
import { bundledStyleFile, resolveClangFormat, runClangFormat, windowsClangFormatCandidates } from './cppFormatCore';

const ROOT = path.join(__dirname, '../../..');
const tmp = fs.mkdtempSync(path.join(os.tmpdir(), 'gocph-fmt-'));
afterAll(() => fs.rmSync(tmp, { recursive: true, force: true }));

describe('C++ 格式化：找 clang-format 与内置配置', () => {
    it('设置里填了就直接用设置的', () => {
        expect(resolveClangFormat('  C:\\LLVM\\bin\\clang-format.exe  ', 'win32', {})).toBe('C:\\LLVM\\bin\\clang-format.exe');
    });

    it('PATH 里有 clang-format 时直接用', () => {
        const bin = path.join(tmp, 'bin');
        fs.mkdirSync(bin, { recursive: true });
        fs.writeFileSync(path.join(bin, 'clang-format'), '');
        expect(resolveClangFormat('', 'linux', { PATH: bin })).toBe('clang-format');
    });

    it('Linux / Mac 找不到时返回 undefined（由调用方提示安装）', () => {
        expect(resolveClangFormat('', 'linux', { PATH: path.join(tmp, 'missing') })).toBeUndefined();
    });

    it('Windows 候选位置包含 winget 的 WinLibs（mingw-w64）、LLVM、MSYS2、C/C++ 扩展自带的', () => {
        const home = path.join(tmp, 'home');
        fs.mkdirSync(path.join(home, '.vscode', 'extensions', 'ms-vscode.cpptools-1.0.0'), { recursive: true });
        const candidates = windowsClangFormatCandidates({
            LOCALAPPDATA: 'C:\\Users\\u\\AppData\\Local',
            USERPROFILE: home,
        });
        expect(candidates[0]).toBe('C:\\Users\\u\\AppData\\Local\\Microsoft\\WinGet\\Links\\clang-format.exe');
        expect(candidates).toContain('C:\\Program Files\\LLVM\\bin\\clang-format.exe');
        expect(candidates).toContain('C:\\msys64\\ucrt64\\bin\\clang-format.exe');
        if (process.platform === 'win32') {
            expect(candidates.some((p) => p.includes('ms-vscode.cpptools'))).toBe(true);
        }
    });

    it('内置的 clang-format 配置存在（来自 funcdfs/Algorithm 的 .clang-format）', () => {
        const file = bundledStyleFile(ROOT);
        expect(fs.existsSync(file)).toBe(true);
        expect(fs.readFileSync(file, 'utf-8')).toContain('IndentWidth: 3');
    });
});

describe('runClangFormat', () => {
    it('clang-format 命令不存在时 reject（由调用方提示失败）', async () => {
        await expect(
            runClangFormat(path.join(tmp, 'no-such-clang-format'), bundledStyleFile(ROOT), 'main.cpp', 'int main() {}'),
        ).rejects.toBeTruthy();
    });
});
