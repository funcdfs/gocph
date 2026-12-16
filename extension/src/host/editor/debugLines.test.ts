import { spawnSync } from 'child_process';
import * as fs from 'fs';
import * as os from 'os';
import * as path from 'path';
import { describe, expect, it } from 'vitest';
import { commentDebugLines, commentDebugText, findDbgBlock, toggleDebugLines } from './debugLines';

const GO = [
    'var _readCnt int',
    '',
    '// 打印调试信息到标准错误：dbg(a) 输出 L12: [a]={3}',
    'func dbg(args ...any) {',
    '\tfor _, v := range args {',
    '',
    '\t\t_ = v',
    '\t}',
    '}',
    '',
    'func solve() {',
    '\tdbg(n)',
    '\t\tdbg(a[i], f(x, y))',
    '\tx := 1; dbg(x)',
    '\tdbgx(1)',
    '}',
];

describe('toggleDebugLines - Go', () => {
    it('有未注释的调试代码时，调用行和 dbg 函数一起注释', () => {
        const r = toggleDebugLines(GO, 'go');
        expect(r.action).toBe('commented');
        expect(r.calls).toBe(2);
        expect(r.block).toBe(true);
        expect(r.lines.slice(3, 9)).toEqual([
            '// func dbg(args ...any) {',
            '// \tfor _, v := range args {',
            '//',
            '// \t\t_ = v',
            '// \t}',
            '// }',
        ]);
        expect(r.lines[11]).toBe('\t// dbg(n)');
        expect(r.lines[12]).toBe('\t\t// dbg(a[i], f(x, y))');
    });

    it('同一行里混着其他代码的、名字只是以 dbg 开头的，都不碰', () => {
        const r = toggleDebugLines(GO, 'go');
        expect(r.lines[13]).toBe(GO[13]);
        expect(r.lines[14]).toBe(GO[14]);
    });

    it('函数上方以「// 」开头的说明注释不会被当成调用', () => {
        const r = toggleDebugLines(GO, 'go');
        expect(r.lines[2]).toBe(GO[2]);
        const back = toggleDebugLines(r.lines, 'go');
        expect(back.lines[2]).toBe(GO[2]);
    });

    it('注释两次回到原样', () => {
        const once = toggleDebugLines(GO, 'go');
        const twice = toggleDebugLines(once.lines, 'go');
        expect(twice.action).toBe('uncommented');
        expect(twice.lines).toEqual(GO);
    });

    it('只要还有一处没注释就全部注释，不会把已注释的再打开', () => {
        const mixed = [...GO];
        mixed[11] = '\t// dbg(n)';
        const r = toggleDebugLines(mixed, 'go');
        expect(r.action).toBe('commented');
        expect(r.lines[11]).toBe('\t// dbg(n)');
        expect(r.lines[12]).toBe('\t\t// dbg(a[i], f(x, y))');
    });

    it('只有 dbg 函数、没有调用时，也能切换函数本身', () => {
        const onlyBlock = GO.slice(0, 10);
        const r = toggleDebugLines(onlyBlock, 'go');
        expect(r.action).toBe('commented');
        expect(r.calls).toBe(0);
        expect(toggleDebugLines(r.lines, 'go').lines).toEqual(onlyBlock);
    });

    it('没有任何调试代码时什么都不做', () => {
        const r = toggleDebugLines(['func solve() {', '}'], 'go');
        expect(r.action).toBe('none');
    });

    it('Go 不认 eprint', () => {
        const r = toggleDebugLines(['\teprint(x)'], 'go');
        expect(r.action).toBe('none');
    });
});

describe('toggleDebugLines - C++', () => {
    const CPP = ['void solve() {', '  dbg(n);', '  eprint("x");', '  eprintln(a, b);', '  // dbg(old);', '}'];

    it('dbg / eprint / eprintln 都算调试行', () => {
        const r = toggleDebugLines(CPP, 'cpp');
        expect(r.action).toBe('commented');
        expect(r.calls).toBe(3);
        expect(r.lines.slice(1, 5)).toEqual(['  // dbg(n);', '  // eprint("x");', '  // eprintln(a, b);', '  // dbg(old);']);
    });

    it('全部注释后再切换，全部取消注释', () => {
        const r = toggleDebugLines(toggleDebugLines(CPP, 'cpp').lines, 'cpp');
        expect(r.action).toBe('uncommented');
        expect(r.lines[4]).toBe('  dbg(old);');
    });

    it('C++ 没有 dbg 函数块的概念', () => {
        const r = toggleDebugLines(['func dbg(args ...any) {', '}'], 'cpp');
        expect(r.block).toBe(false);
    });
});

describe('commentDebugLines', () => {
    it('有未注释的调试代码时与 toggle 一样注释', () => {
        expect(commentDebugLines(GO, 'go')).toEqual(toggleDebugLines(GO, 'go'));
    });
    it('已经全部注释时不会再打开', () => {
        const commented = toggleDebugLines(GO, 'go').lines;
        const r = commentDebugLines(commented, 'go');
        expect(r.action).toBe('none');
        expect(r.lines).toEqual(commented);
    });
});

describe('findDbgBlock', () => {
    it('没有闭合的 } 时不算函数块', () => {
        expect(findDbgBlock(['func dbg(args ...any) {', '\tx()'])).toBeUndefined();
    });
});

/** 真实模板：注释掉 dbg 之后仍然要能编译（导入不能变成「未使用」） */
describe('Go 模板', () => {
    const templates = JSON.parse(
        fs.readFileSync(path.join(__dirname, '../../../snippets/templates.json'), 'utf-8'),
    ) as Record<string, { body: string[] }>;
    const hasGo = spawnSync('go', ['version']).status === 0;

    /** 和 test/snippets 一样展开占位符；光标处放一条 dbg 调用 */
    const expand = (body: string[]): string[] =>
        body
            .join('\n')
            .replace(/\$0/g, 'dbg(1)')
            .replace(/\$\{\d+:([^}]*)\}/g, '$1')
            .split('\n');

    for (const [name, { body }] of Object.entries(templates)) {
        it(`${name}: 能找到 dbg 函数，注释后再取消回到原样`, () => {
            const src = expand(body);
            expect(findDbgBlock(src)?.commented).toBe(false);
            const commented = toggleDebugLines(src, 'go');
            expect(commented.block).toBe(true);
            expect(commented.calls).toBeGreaterThan(0);
            expect(toggleDebugLines(commented.lines, 'go').lines).toEqual(src);
        });

        it.skipIf(!hasGo)(`${name}: 注释掉 dbg 后仍能编译`, () => {
            const dir = fs.mkdtempSync(path.join(os.tmpdir(), 'gocph-dbg-'));
            try {
                let code = toggleDebugLines(expand(body), 'go').lines.join('\n');
                if (name === 'ttna') {
                    code = code.replace('// dbg(1)', '_, _ = n, a');
                }
                fs.writeFileSync(path.join(dir, 'main.go'), code);
                const r = spawnSync('go', ['build', '-o', path.join(dir, 'prog.exe'), 'main.go'], { cwd: dir, encoding: 'utf-8' });
                expect(r.stderr).toBe('');
                expect(r.status).toBe(0);
            } finally {
                fs.rmSync(dir, { recursive: true, force: true });
            }
        }, 60_000);
    }
});

describe('commentDebugText - 复制给评测机的文本', () => {
    it('未注释的 dbg / eprint / eprintln 行复制时都注释掉，其他代码不动', () => {
        const text = ['int main() {', '   dbg(n);', '   eprintln("{}", x);', '   cout << 1 << endl;', '}'].join('\n');
        expect(commentDebugText(text, 'cpp')).toBe(
            ['int main() {', '   // dbg(n);', '   // eprintln("{}", x);', '   cout << 1 << endl;', '}'].join('\n'),
        );
    });

    it('已经注释过的调试行不会重复加注释', () => {
        const text = ['   // dbg(n);', '   dbg(x);'].join('\n');
        expect(commentDebugText(text, 'cpp')).toBe(['   // dbg(n);', '   // dbg(x);'].join('\n'));
    });

    it('保留原文的 CRLF 换行', () => {
        const text = 'int main() {\r\n   dbg(n);\r\n}';
        expect(commentDebugText(text, 'cpp')).toBe('int main() {\r\n   // dbg(n);\r\n}');
    });

    it('Go 的 dbg 函数也一起注释', () => {
        const text = ['func dbg(args ...any) {', '\t_ = args', '}', '', 'func solve() {', '\tdbg(1)', '}'].join('\n');
        const copied = commentDebugText(text, 'go');
        expect(copied).toContain('// func dbg(args ...any) {');
        expect(copied).toContain('\t// dbg(1)');
        expect(copied).not.toContain('\nfunc dbg(');
    });
});
