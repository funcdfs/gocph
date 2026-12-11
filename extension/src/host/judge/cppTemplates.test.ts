/**
 * C++ 模板 + gocph-dbg.h 的真实编译测试（本机找不到 g++ / clang++ 时跳过）：
 * - 每个模板在默认编译参数下编译通过且没有警告；
 * - dbg 的输出格式正确，读取失败时给出中文提示并以退出码 1 结束；
 * - Alt+3 注释掉调试行后，不带 dbg.h 也能编译（等同于评测机）。
 */
import { spawnSync } from 'child_process';
import * as fs from 'fs';
import * as os from 'os';
import * as path from 'path';
import { afterAll, describe, expect, it } from 'vitest';
import { toggleDebugLines } from '../editor/debugLines';
import { resolveCppCompiler } from './cppCompiler';
import { cppBuildArgs, cppDefaultFlags, cppPchFlags } from './cppFlags';
import { ensurePch } from './cppPch';

const ROOT = path.join(__dirname, '../../..');
const DBG_HEADER = path.join(ROOT, 'cpp', 'gocph-dbg.h');
const INCLUDE_DIR = path.join(ROOT, 'cpp', 'include');
const templates = JSON.parse(fs.readFileSync(path.join(ROOT, 'snippets/cpp/templates.json'), 'utf-8')) as Record<
    string,
    { body: string[] }
>;

const compiler = resolveCppCompiler('');
const hasCompiler = spawnSync(compiler.command, ['--version']).status === 0;
const dir = fs.mkdtempSync(path.join(os.tmpdir(), 'gocph-cpp-'));
afterAll(() => fs.rmSync(dir, { recursive: true, force: true }));

const ESC = /\x1b\[[0-9;]*m/g; // eslint-disable-line no-control-regex

function build(name: string, code: string, withDbg = true, includeHeader = DBG_HEADER): { ok: boolean; output: string; bin: string } {
    const src = path.join(dir, `${name}.cpp`);
    const bin = path.join(dir, `${name}${process.platform === 'win32' ? '.exe' : '.bin'}`);
    fs.writeFileSync(src, code);
    let args = cppBuildArgs({
        platform: process.platform,
        userFlags: [],
        sanitize: false,
        includeHeader,
        fallbackIncludeDir: INCLUDE_DIR,
        srcPath: src,
        binPath: bin,
    });
    if (!withDbg) {
        const i = args.indexOf('-include');
        args = [...args.slice(0, i), ...args.slice(i + 2)];
    }
    const r = spawnSync(compiler.command, args, { encoding: 'utf-8' });
    return { ok: r.status === 0, output: `${r.stdout}${r.stderr}`, bin };
}

function run(bin: string, input: string): { code: number | null; stdout: string; stderr: string } {
    const r = spawnSync(bin, [], { input, encoding: 'utf-8' });
    return { code: r.status, stdout: r.stdout, stderr: r.stderr.replace(ESC, '').replace(/\r\n/g, '\n') };
}

const expand = (body: string[], cursor: string): string => body.join('\n').replace('$0', cursor);

describe.skipIf(!hasCompiler)('C++ 模板与 dbg.h', () => {
    for (const [name, { body }] of Object.entries(templates)) {
        it(`${name}: 默认参数下编译通过且没有警告`, () => {
            const r = build(name, expand(body, 'cout << 1 << endl;'));
            expect(r.output).toBe('');
            expect(r.ok).toBe(true);
        }, 120_000);

        it(`${name}: Alt+3 注释掉调试行后，不带 dbg.h 也能编译`, () => {
            const code = expand(body, 'dbg(1);\n   eprintln("{}", 2);');
            const toggled = toggleDebugLines(code.split('\n'), 'cpp');
            expect(toggled.action).toBe('commented');
            const r = build(`${name}_submit`, toggled.lines.join('\n'), false);
            // 注释掉 dbg(_case) 后 _case 没被用到，只有 unused parameter 警告，不影响提交
            expect(r.output).not.toContain('error');
            expect(r.ok).toBe(true);
        }, 120_000);
    }

    it('dbg 打印行号、参数原文和值，并返回最后一个参数', () => {
        const code = expand(
            templates.cp.body,
            [
                'int n = 5;',
                '   vector<vector<int>> g = {{1, 2}, {3}};',
                '   map<int, string> m = {{1, "a"}};',
                '   dbg(n, g[0], m, pair<int, int>{1, 2}, string("x,y"));',
                '   dbg(g);',
                '   int x = dbg(n + 1) * 2;',
                '   __int128 big = (__int128)1 << 100;',
                '   dbg(big, 0.1 + 0.2, true, optional<int>{}, \'c\');',
                '   println("{}", x);',
            ].join('\n'),
        );
        const b = build('dbg_format', code);
        // 测试代码里的 __int128 会触发 -pedantic 警告；dbg.h 自己不能有任何警告
        expect(b.output).not.toContain('gocph-dbg.h');
        expect(b.ok).toBe(true);
        const r = run(b.bin, '');
        expect(r.code).toBe(0);
        expect(r.stdout.trim()).toBe('12');
        const lines = r.stderr.split('\n');
        expect(lines[0]).toMatch(/^L\d+: \[n\]=\{5\} \[g\[0\]\]=\{1, 2\} \[m\]=\{1: "a"\} \[pair<int, int>\{1, 2\}\]=\{\(1, 2\)\} \[string\("x,y"\)\]=\{"x,y"\}$/);
        expect(lines.slice(1, 5)).toEqual([expect.stringMatching(/^L\d+: \[g\]=\{$/), '  {1, 2},', '  {3}', '}']);
        expect(lines[5]).toMatch(/^L\d+: \[n \+ 1\]=\{6\}$/);
        expect(lines[6]).toMatch(/\[big\]=\{1267650600228229401496703205376\} \[0\.1 \+ 0\.2\]=\{0\.30000000000000004\} \[true\]=\{true\} \[optional<int>\{\}\]=\{nullopt\} \['c'\]=\{'c'\}$/);
    }, 120_000);

    it('读取失败时先输出已有内容，再给出中文提示，退出码 1', () => {
        const b = build('read_fail', expand(templates.cp.body, 'cout << 7 << endl;\n   int a = 0, c = 0;\n   cin >> a >> c;'));
        const r = run(b.bin, '1\n');
        expect(r.code).toBe(1);
        expect(r.stdout.trim()).toBe('7');
        expect(r.stderr).toContain('[gocph] 读取失败');
    }, 120_000);

    it('ttna 跑通一组样例', () => {
        const b = build('ttna_run', expand(templates.ttna.body, 'cout << accumulate(a.begin(), a.end(), 0LL) << endl;'));
        const r = run(b.bin, '2\n3\n1 2 3\n1\n9\n');
        expect(r.code).toBe(0);
        expect(r.stdout.split(/\r?\n/).filter(Boolean)).toEqual(['6', '9']);
    }, 120_000);

    it('预编译头：只建一次，用它编译的结果和不用时一样', async () => {
        const plain = cppBuildArgs({
            platform: process.platform,
            userFlags: [],
            sanitize: false,
            includeHeader: DBG_HEADER,
            fallbackIncludeDir: INCLUDE_DIR,
            srcPath: 'x.cpp',
            binPath: 'x',
        });
        let starts = 0;
        const request = {
            command: compiler.command,
            extraPath: compiler.extraPath,
            flags: cppPchFlags(plain),
            dbgHeader: DBG_HEADER,
            fallbackIncludeDir: INCLUDE_DIR,
            cacheRoot: path.join(dir, 'pch'),
            onBuildStart: () => starts++,
        };
        const first = await ensurePch(request);
        if (!first.ok) {
            throw new Error(first.error);
        }
        const second = await ensurePch(request);
        expect(second).toEqual(first);
        expect(starts).toBe(1);

        const b = build('pch_run', expand(templates.cp.body, 'vector<int> v = {3, 1, 2};\n   ranges::sort(v);\n   dbg(v);\n   println("{}", v[0]);'), true, first.header);
        expect(b.output).toBe('');
        expect(b.ok).toBe(true);
        const r = run(b.bin, '');
        expect(r.stdout.trim()).toBe('1');
        expect(r.stderr).toMatch(/\[v\]=\{1, 2, 3\}/);
    }, 300_000);

    it.each([
        ['2025+ 写法', '#include <algo/dbg.h>', ['#define dbg(...)      ;', '#define eprint(...)   ;', '#define eprintln(...) ;']],
        ['2024 写法', '#include "algo/dbg.h"', ['#define dbg(...) 1']],
    ])('旧模板（%s）的 #ifdef LOCAL 照常用插件的 dbg，没有警告', (_name, include, fallback) => {
        const code = [
            '#include <bits/stdc++.h>',
            'using namespace std;',
            '#ifdef LOCAL',
            include,
            '#else',
            ...fallback,
            '#endif',
            'int main() {',
            '   int n = 3;',
            '   dbg(n);',
            '   cout << n << endl;',
            '   return 0;',
            '}',
            '',
        ].join('\n');
        const b = build(`old_${include.length}`, code);
        expect(b.output).toBe('');
        expect(b.ok).toBe(true);
        const r = run(b.bin, '');
        expect(r.stdout.trim()).toBe('3');
        expect(r.stderr).toMatch(/\[n\]=\{3\}/);
    }, 120_000);

    it('源文件没写 #include <bits/stdc++.h> 也能编译（预编译头 / 插件自带头文件兜底）', () => {
        const b = build('no_include', 'int main() { std::vector<int> v(3); dbg(v.size()); return 0; }\n');
        expect(b.ok).toBe(true);
    }, 120_000);
});

describe('cppDefaultFlags', () => {
    it('Windows 带 512MB 栈和 -static，Linux 不带链接参数，Mac 用 clang 的写法', () => {
        expect(cppDefaultFlags('win32')).toEqual(expect.arrayContaining(['-static', '-Wl,--stack=536870912', '-D_GLIBCXX_DEBUG']));
        expect(cppDefaultFlags('linux').some((f) => f.startsWith('-Wl,'))).toBe(false);
        expect(cppDefaultFlags('darwin')).toEqual(expect.arrayContaining(['-ferror-limit=1', '-Wl,-stack_size,0x20000000']));
        expect(cppDefaultFlags('darwin')).not.toContain('-Wlogical-op');
    });
});

describe('cppBuildArgs', () => {
    const base = { userFlags: [], sanitize: false, includeHeader: 'd.h', fallbackIncludeDir: 'inc', srcPath: 'main.cpp', binPath: 'main.exe' };

    it('编译参数在前，插件的头文件目录和 -include 其次，最后是源文件和输出', () => {
        const args = cppBuildArgs({ ...base, platform: 'linux' });
        expect(args.slice(-8)).toEqual(['-DLOCAL', '-idirafter', 'inc', '-include', 'd.h', 'main.cpp', '-o', 'main.exe']);
    });

    it('预编译头参数：去掉链接参数和 -include 之后的部分', () => {
        const args = cppBuildArgs({ ...base, platform: 'win32' });
        const pch = cppPchFlags(args);
        expect(pch).toContain('-D_GLIBCXX_DEBUG');
        expect(pch).toEqual(expect.arrayContaining(['-idirafter', 'inc']));
        expect(pch.some((f) => f === '-static' || f.startsWith('-Wl,') || f === '-include' || f === 'main.cpp')).toBe(false);
    });

    it('填了编译参数就完全按填的来', () => {
        expect(cppBuildArgs({ ...base, platform: 'win32', userFlags: ['-O0'] })).toEqual(['-O0', '-DLOCAL', '-idirafter', 'inc', '-include', 'd.h', 'main.cpp', '-o', 'main.exe']);
    });

    it('sanitizer 只在 Linux / Mac 生效，Mac 上同时去掉自定义栈大小', () => {
        expect(cppBuildArgs({ ...base, platform: 'win32', sanitize: true }).join(' ')).not.toContain('sanitize');
        expect(cppBuildArgs({ ...base, platform: 'linux', sanitize: true })).toContain('-fsanitize=address,undefined');
        const mac = cppBuildArgs({ ...base, platform: 'darwin', sanitize: true });
        expect(mac).toContain('-fsanitize=address,undefined');
        expect(mac).not.toContain('-Wl,-stack_size,0x20000000');
    });
});
