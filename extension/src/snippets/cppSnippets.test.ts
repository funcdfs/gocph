/**
 * C++ 片段库：
 * - 源文件格式、生成的 JSON 是最新的、package.json 已登记；
 * - 每个片段放进 cp 模板骨架里，用默认编译参数真实编译（不允许任何警告）并运行自带的 assert 测试。
 * 本机找不到 g++ / clang++ 时跳过编译部分。
 */
import { spawnSync } from 'child_process';
import * as fs from 'fs';
import * as os from 'os';
import * as path from 'path';
import { afterAll, beforeAll, describe, expect, it } from 'vitest';
import { compile } from '../host/judge/compile';
import { resolveCppCompiler } from '../host/judge/cppCompiler';
import { cppBuildArgs, cppPchFlags } from '../host/judge/cppFlags';
import { ensurePch } from '../host/judge/cppPch';
import {
    buildTestProgram,
    expandSnippetBody,
    loadCppSnippets,
    parseCppSnippet,
    registerCppSnippetFiles,
    renderCppSnippetFiles,
    type CppSnippet,
} from './cppSnippets';

const ROOT = path.join(__dirname, '../..');
const SRC_ROOT = path.join(ROOT, 'snippets/cpp-src');
const OUT_ROOT = path.join(ROOT, 'snippets/cpp');
const DBG_HEADER = path.join(ROOT, 'cpp', 'gocph-dbg.h');
const INCLUDE_DIR = path.join(ROOT, 'cpp', 'include');

const allSnippets = loadCppSnippets(SRC_ROOT);
/** 只测部分片段：GOCPH_SNIPPET_FILTER=data-structure（按源文件路径包含匹配），设置后跳过「JSON 是最新的」检查 */
const FILTER = process.env.GOCPH_SNIPPET_FILTER ?? '';
const snippets = allSnippets.filter((s) => s.source.includes(FILTER));
const compiledSnippets = (): CppSnippet[] => snippets.filter((s) => !(s.gccOnly && isClang));
const templates = JSON.parse(fs.readFileSync(path.join(OUT_ROOT, 'templates.json'), 'utf-8')) as Record<string, { body: string[] }>;
const cpBody = expandSnippetBody(templates.cp!.body);
const SKELETON = cpBody.slice(0, cpBody.findIndex((l) => l.startsWith('#pragma endregion')) + 1);

describe('C++ 片段源文件', () => {
    it('解析 prefix / description / scope / 正文 / 测试', () => {
        const s = parseCppSnippet(
            [
                '// prefix: demo',
                '// description: 示例',
                '// scope: local',
                '// ==== snippet ====',
                '',
                'sort(${1:a}.begin(), ${1:a}.end());$0',
                '',
                '// ==== test ====',
                'void solve() {',
                '   SNIPPET',
                '}',
            ].join('\r\n'),
            'basic/demo.cpp',
        );
        expect(s).toMatchObject({ prefix: 'demo', scope: 'local', output: 'basic.json', body: ['sort(${1:a}.begin(), ${1:a}.end());$0'] });
        expect(buildTestProgram(s, ['// skeleton'])).toBe('// skeleton\n\nvoid solve() {\n   sort(a.begin(), a.end());\n}\n');
    });

    it('格式不对时报出文件名', () => {
        expect(() => parseCppSnippet('// prefix: x\n', 'basic/x.cpp')).toThrow('basic/x.cpp');
        expect(() =>
            parseCppSnippet('// prefix: y\n// description: d\n// scope: global\n// ==== snippet ====\nint a;\n// ==== test ====\n', 'basic/x.cpp'),
        ).toThrow('文件名');
    });

    it('展开时还原 VS Code 的转义，变量用占位值', () => {
        expect(expandSnippetBody(['char c = \'\\\\\';$0', '${2:n} $1 ${3} $CURRENT_YEAR'])).toEqual(["char c = '\\';", 'n   0']);
    });

    it.skipIf(FILTER !== '')('生成的 JSON 是最新的，并且都登记在 package.json 里（不是的话运行 npm run gen:cpp）', () => {
        const files = renderCppSnippetFiles(allSnippets);
        for (const [output, text] of files) {
            const file = path.join(OUT_ROOT, output);
            expect(fs.existsSync(file), output).toBe(true);
            expect(fs.readFileSync(file, 'utf-8').replace(/\r\n/g, '\n'), output).toBe(text);
        }
        const manifest = JSON.parse(fs.readFileSync(path.join(ROOT, 'package.json'), 'utf-8'));
        expect(registerCppSnippetFiles(manifest, [...files.keys()]).contributes.snippets).toEqual(manifest.contributes.snippets);
    });

    it('prefix 不和模板重名，description 写清楚了', () => {
        for (const s of snippets) {
            expect(['cp', 'tt', 'ttna'], s.source).not.toContain(s.prefix);
            expect(s.description.length, s.source).toBeGreaterThan(8);
        }
    });
});

const compiler = resolveCppCompiler('');
const version = spawnSync(compiler.command, ['--version'], { encoding: 'utf-8' });
const hasCompiler = version.status === 0;
const isClang = /clang/i.test(version.stdout ?? '');

interface Built {
    output: string;
    ok: boolean;
    bin: string;
}

describe.skipIf(!hasCompiler || snippets.length === 0)('C++ 片段真实编译运行', () => {
    const dir = fs.mkdtempSync(path.join(os.tmpdir(), 'gocph-snip-'));
    const results = new Map<string, Built>();
    afterAll(() => fs.rmSync(dir, { recursive: true, force: true }));

    beforeAll(async () => {
        const options = (src: string, bin: string, includeHeader: string) => ({
            platform: process.platform,
            userFlags: [],
            sanitize: false,
            includeHeader,
            fallbackIncludeDir: INCLUDE_DIR,
            srcPath: src,
            binPath: bin,
        });
        const pch = await ensurePch({
            command: compiler.command,
            extraPath: compiler.extraPath,
            flags: cppPchFlags(cppBuildArgs(options('x.cpp', 'x', DBG_HEADER))),
            dbgHeader: DBG_HEADER,
            fallbackIncludeDir: INCLUDE_DIR,
            cacheRoot: path.join(os.tmpdir(), 'gocph-test-pch'),
        });
        if (!pch.ok) {
            console.warn('预编译头失败', pch.error);
        }
        const header = pch.ok ? pch.header : DBG_HEADER;

        const queue = compiledSnippets();
        const worker = async (): Promise<void> => {
            for (let s = queue.shift(); s; s = queue.shift()) {
                const name = s.source.replace(/[\\/]/g, '_').replace(/\.cpp$/, '');
                const src = path.join(dir, `${name}.cpp`);
                const bin = path.join(dir, `${name}${process.platform === 'win32' ? '.exe' : '.bin'}`);
                fs.writeFileSync(src, buildTestProgram(s, SKELETON));
                const r = await compile({ command: compiler.command, args: cppBuildArgs(options(src, bin, header)), extraPath: compiler.extraPath });
                results.set(s.source, { output: r.stderr, ok: r.ok, bin });
            }
        };
        await Promise.all(Array.from({ length: Math.max(2, Math.min(8, os.cpus().length - 1)) }, worker));
    }, 900_000);

    it.each(compiledSnippets().map((s): [string, CppSnippet] => [s.source, s]))('%s', (source) => {
        const built = results.get(source)!;
        expect(built.output, '编译输出（不允许有警告）').toBe('');
        expect(built.ok).toBe(true);
        const r = spawnSync(built.bin, [], { input: '', encoding: 'utf-8', timeout: 20_000 });
        expect(r.stderr, '运行时 stderr').toBe('');
        expect(r.status, '退出码').toBe(0);
    });
});
