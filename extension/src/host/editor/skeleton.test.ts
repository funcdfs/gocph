import * as fs from 'fs';
import * as path from 'path';
import { describe, expect, it } from 'vitest';
import { matchRegionPairs } from './regionMatcher';
import { findSkeletonLine, MAX_REPLACED_LENGTH, SKELETON_START, SKELETON_STARTS, skeletonInsertionLine } from './skeleton';

/** 片段按类别放在 snippets/ 目录下（可以有子目录）。这里列出所有文件，路径统一用 / 分隔 */
const snippetsDir = path.join(__dirname, '../../../snippets');
const allSnippetFiles = (): string[] =>
    fs
        .readdirSync(snippetsDir, { recursive: true })
        .map((file) => String(file).split(path.sep).join('/'))
        .filter((file) => file.endsWith('.json'))
        .sort();
/** Go 片段：snippets/cpp/ 之外的全部文件；C++ 片段与 Go 同名是有意的（同一算法同一前缀） */
const snippetFiles = (): string[] => allSnippetFiles().filter((file) => !file.startsWith('cpp/'));
const cppSnippetFiles = (): string[] => allSnippetFiles().filter((file) => file.startsWith('cpp/'));
const readSnippets = (file: string): Record<string, { body: string[] }> =>
    JSON.parse(fs.readFileSync(path.join(snippetsDir, file), 'utf-8'));
/** 合并读取全部文件，保证测试的是用户实际会插入的文本 */
const snippets = Object.assign({}, ...snippetFiles().map(readSnippets)) as Record<string, { body: string[] }>;
const cppSnippets = Object.assign({}, ...cppSnippetFiles().map(readSnippets)) as Record<string, { body: string[] }>;
const TEMPLATES = ['cp', 'cpf', 'tt', 'ttf', 'ttna'] as const;
const CPP_TEMPLATES = ['cp', 'tt', 'ttna'] as const;
const bodyOf = (name: string): string => snippets[name].body.join('\n');

describe('C++ 模板与折叠标记的契约', () => {
    it('三个模板都在 cpp/templates.json 里，C++ 片段名不重复', () => {
        const templates = readSnippets('cpp/templates.json');
        expect(Object.keys(templates).sort()).toEqual([...CPP_TEMPLATES].sort());
        const seen = new Set<string>();
        for (const file of cppSnippetFiles()) {
            for (const name of Object.keys(readSnippets(file))) {
                expect(seen.has(name), `C++ 片段 ${name} 重复`).toBe(false);
                seen.add(name);
            }
        }
    });

    it.each(CPP_TEMPLATES)('%s 的第一行是 #pragma region，且与 #pragma endregion 配对，$0 在骨架之外', (name) => {
        const lines = cppSnippets[name].body;
        expect(SKELETON_STARTS.cpp.test(lines[0])).toBe(true);
        const pair = matchRegionPairs(lines, 'cpp').find((p) => p.start === 0);
        expect(pair).toBeDefined();
        expect(lines[pair!.end]).toMatch(/^#pragma endregion headers_and_definitions\b/);
        expect(lines.findIndex((l) => l.includes('$0'))).toBeGreaterThan(pair!.end);
        expect(skeletonInsertionLine({ text: lines.join('\n'), rangeLength: 2, startLine: 4, endLine: 4 }, 'cpp')).toBe(4);
    });

    it('也认旧版模板的 #pragma region github_funcdfs', () => {
        expect(SKELETON_STARTS.cpp.test('#pragma region github_funcdfs // clang-format off')).toBe(true);
        expect(SKELETON_STARTS.cpp.test('#pragma region other')).toBe(false);
    });
});

describe('模板 snippet 与折叠标记的契约', () => {
    it('五个模板都在 templates.json 里，且每个片段名在所有文件中只出现一次', () => {
        const templates = JSON.parse(fs.readFileSync(path.join(snippetsDir, 'templates.json'), 'utf-8')) as Record<string, unknown>;
        expect(Object.keys(templates).sort()).toEqual([...TEMPLATES].sort());
        const seen = new Map<string, string>();
        for (const file of snippetFiles()) {
            for (const name of Object.keys(readSnippets(file))) {
                expect(seen.has(name), `片段 ${name} 同时出现在 ${seen.get(name)} 和 ${file}`).toBe(false);
                seen.set(name, file);
            }
        }
        expect(seen.size).toBeGreaterThan(150);
    });

    it('package.json 里登记的片段文件都存在，目录里的文件也都已登记', () => {
        const manifest = JSON.parse(fs.readFileSync(path.join(__dirname, '../../../package.json'), 'utf-8')) as {
            contributes: { snippets: { path: string }[] };
        };
        const registered = manifest.contributes.snippets.map((s) => s.path.replace(/^\.\//, '').replace(/^snippets\//, '')).sort();
        expect(registered).toEqual(allSnippetFiles());
    });

    it('Tab 跳转位置：每个片段最多一个 $0，模板之外不含 region 标记', () => {
        for (const [name, { body }] of Object.entries(snippets)) {
            const text = body.join('\n');
            expect(text.split('$0').length - 1, `${name} 里有多个 $0`).toBeLessThanOrEqual(1);
        }
    });
    it.each(TEMPLATES)('%s 的第一行是 // #region main，且与 // #endregion main 配对', (name) => {
        const lines = snippets[name].body;
        expect(SKELETON_START.test(lines[0])).toBe(true);
        const pairs = matchRegionPairs(lines);
        expect(pairs.some((p) => p.start === 0)).toBe(true);
        const end = pairs.find((p) => p.start === 0)!.end;
        expect(lines[end]).toMatch(/^\/\/ #endregion main$/);
        // $0 落在骨架之外，折叠后光标仍然可见
        expect(lines.findIndex((l) => l.includes('$0'))).toBeGreaterThan(end);
    });

    it('其他 snippet 都不含 region 标记，不会误触发自动折叠', () => {
        for (const [name, { body }] of Object.entries(snippets)) {
            if (!(TEMPLATES as readonly string[]).includes(name)) {
                expect(findSkeletonLine(body.join('\n'), 0), name).toBe(-1);
            }
        }
    });
});

describe('skeletonInsertionLine', () => {
    it.each(TEMPLATES)('识别 %s 的 snippet 展开：前缀被替换成整段模板', (name) => {
        // 用户在第 2 行输入前缀后接受补全：range 覆盖前缀（2~4 个字符），text 是完整模板
        const change = { text: bodyOf(name), rangeLength: name.length, startLine: 2, endLine: 2 };
        expect(skeletonInsertionLine(change)).toBe(2);
    });

    it('通过命令面板插入（没有前缀）与在缩进后插入也能识别', () => {
        expect(skeletonInsertionLine({ text: bodyOf('cp'), rangeLength: 0, startLine: 5, endLine: 5 })).toBe(5);
        const indented = '\t' + bodyOf('cp').split('\n').join('\n\t');
        expect(skeletonInsertionLine({ text: indented, rangeLength: 2, startLine: 0, endLine: 0 })).toBe(0);
    });

    it('标记不在插入文本首行时返回它的实际行号', () => {
        const text = '\n\n' + bodyOf('cp');
        expect(skeletonInsertionLine({ text, rangeLength: 0, startLine: 3, endLine: 3 })).toBe(5);
    });

    it('整文件重载 / 格式化替换（替换范围很大或跨行）不触发', () => {
        const text = bodyOf('cp');
        expect(skeletonInsertionLine({ text, rangeLength: text.length, startLine: 0, endLine: 40 })).toBe(-1);
        expect(skeletonInsertionLine({ text, rangeLength: MAX_REPLACED_LENGTH + 1, startLine: 0, endLine: 0 })).toBe(-1);
        expect(skeletonInsertionLine({ text, rangeLength: 0, startLine: 0, endLine: 1 })).toBe(-1);
    });

    it('普通输入、删除、不含标记的粘贴不触发', () => {
        expect(skeletonInsertionLine({ text: 'x', rangeLength: 0, startLine: 0, endLine: 0 })).toBe(-1);
        expect(skeletonInsertionLine({ text: '', rangeLength: 200, startLine: 0, endLine: 10 })).toBe(-1);
        const plain = 'package main\n\nimport "fmt"\n\nfunc main() {\n\tfmt.Println("hi")\n}\n';
        expect(skeletonInsertionLine({ text: plain, rangeLength: 0, startLine: 0, endLine: 0 })).toBe(-1);
        // 只提到 region 的注释不算
        expect(findSkeletonLine('// regionalSettings main\n// this is not a #region main marker'.padEnd(60), 0)).toBe(-1);
    });
});
