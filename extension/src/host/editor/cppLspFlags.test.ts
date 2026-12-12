import { describe, expect, it } from 'vitest';
import { clangdFallbackFlags, cppToolsSettings, isGocphPath } from './cppLspFlags';

const OLD = {
    header: 'C:\\Users\\u\\.vscode\\extensions\\funcdfs.gocph-3.5.2\\cpp\\gocph-dbg.h',
    includeDir: 'C:\\Users\\u\\.vscode\\extensions\\funcdfs.gocph-3.5.2\\cpp\\include',
};
const NEW = {
    header: 'C:\\Users\\u\\.vscode\\extensions\\funcdfs.gocph-3.6.0\\cpp\\gocph-dbg.h',
    includeDir: 'C:\\Users\\u\\.vscode\\extensions\\funcdfs.gocph-3.6.0\\cpp\\include',
};

describe('isGocphPath', () => {
    it('认出各版本、开发目录下的 dbg.h 与 include 目录', () => {
        expect(isGocphPath(NEW.header)).toBe(true);
        expect(isGocphPath(NEW.includeDir)).toBe(true);
        expect(isGocphPath('/Users/u/code/gocph/extension/cpp/include')).toBe(true);
    });
    it('不碰用户自己的路径', () => {
        expect(isGocphPath('/usr/include')).toBe(false);
        expect(isGocphPath('/home/u/project/cpp/include')).toBe(false);
        expect(isGocphPath('/home/u/algo/dbg.h')).toBe(false);
    });
});

describe('clangdFallbackFlags', () => {
    it('空设置：补上标准、LOCAL、头文件目录和 dbg.h', () => {
        expect(clangdFallbackFlags([], NEW, true)).toEqual([
            '-std=c++2b',
            '-DLOCAL',
            '-idirafter',
            NEW.includeDir,
            '-include',
            NEW.header,
        ]);
    });
    it('保留用户的参数，用户写了 -std 就不再加', () => {
        expect(clangdFallbackFlags(['-std=c++20', '-Wall'], NEW, true)).toEqual([
            '-std=c++20',
            '-Wall',
            '-DLOCAL',
            '-idirafter',
            NEW.includeDir,
            '-include',
            NEW.header,
        ]);
    });
    it('升级后把旧版本路径换成新的，结果与重新生成一致', () => {
        const old = clangdFallbackFlags([], OLD, true);
        expect(clangdFallbackFlags(old, NEW, true)).toEqual(clangdFallbackFlags([], NEW, true));
    });
    it('重复执行结果不变', () => {
        const once = clangdFallbackFlags(['-Wall'], NEW, true);
        expect(clangdFallbackFlags(once, NEW, true)).toEqual(once);
    });
    it('关掉时只去掉路径参数，用户的参数原样保留', () => {
        const on = clangdFallbackFlags(['-Wall'], NEW, true);
        expect(clangdFallbackFlags(on, NEW, false)).toEqual(['-Wall', '-std=c++2b', '-DLOCAL']);
    });
});

describe('cppToolsSettings', () => {
    it('空设置：强制包含 dbg.h，includePath 保留默认的工作区目录', () => {
        expect(cppToolsSettings({}, NEW, true)).toEqual({
            forcedInclude: [NEW.header],
            includePath: ['${workspaceFolder}/**', NEW.includeDir],
            defines: ['LOCAL'],
            cppStandard: 'c++23',
        });
    });
    it('保留用户的值，升级后替换旧路径', () => {
        const old = cppToolsSettings({ includePath: ['/opt/x'], cppStandard: 'c++20', defines: ['FOO'] }, OLD, true);
        expect(cppToolsSettings(old, NEW, true)).toEqual({
            forcedInclude: [NEW.header],
            includePath: ['/opt/x', NEW.includeDir],
            defines: ['FOO', 'LOCAL'],
            cppStandard: 'c++20',
        });
    });
    it('关掉时 forcedInclude / includePath 回到没设置的状态', () => {
        const on = cppToolsSettings({}, NEW, true);
        const off = cppToolsSettings(on, NEW, false);
        expect(off.forcedInclude).toBeUndefined();
        expect(off.includePath).toBeUndefined();
    });
});
