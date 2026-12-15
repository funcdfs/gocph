import { describe, expect, it } from 'vitest';
import { isGocphCppTestFile, parseCppTestFile, rawDelimiter, renderTestCpp, updateCppTestFile } from './cppTestFile';

const NOW = new Date(2026, 0, 20, 22, 50, 47);
const seed = {
    name: 'B. Fireworks',
    group: 'Codeforces - Codeforces Round 935 (Div. 3)',
    url: 'https://codeforces.com/contest/1945/problem/B',
    tests: [
        { input: '2\n1 2\n', output: '3\n' },
        { input: '1 1', output: '2' },
    ],
};

describe('main_test.cpp', () => {
    const content = renderTestCpp(seed, NOW);

    it('生成的文件能被识别，头部和 Go 的格式一致', () => {
        expect(isGocphCppTestFile(content)).toBe(true);
        expect(content).toContain('// Contest: Codeforces - Codeforces Round 935 (Div. 3) - B. Fireworks');
        expect(content).toContain('// URL: https://codeforces.com/contest/1945/problem/B');
        expect(content).toContain('// ---------- 用例 2 ----------');
        expect(content.endsWith('};\n\n/*\n\n*/\n')).toBe(true);
    });

    it('每个用例上下都留空行', () => {
        expect(content).toContain('cases = {\n\n\n\n    // ---------- 用例 1 ----------');
        expect(content).toContain('    },\n\n\n\n    // ---------- 用例 2 ----------');
        expect(content).toContain('    },\n\n\n\n};');
    });

    it('解析出题名、URL 和规范化后的用例', () => {
        const problem = parseCppTestFile(content, '/repo/main.cpp');
        expect(problem.name).toBe('B. Fireworks');
        expect(problem.group).toBe('Codeforces - Codeforces Round 935 (Div. 3)');
        expect(problem.url).toBe(seed.url);
        expect(problem.tests).toEqual([
            { id: 1, input: '2\n1 2\n', output: '3\n' },
            { id: 2, input: '1 1\n', output: '2\n' },
        ]);
        expect(problem.whiteboard).toBe('');
    });

    it('写回用例和白板后再解析，内容一致，头部不变', () => {
        const tests = [{ input: 'a\n', output: 'b\n' }];
        const updated = updateCppTestFile(content, tests, '思路：贪心');
        const reparsed = parseCppTestFile(updated, '/repo/main.cpp');
        expect(reparsed.tests).toEqual([{ id: 1, input: 'a\n', output: 'b\n' }]);
        expect(reparsed.whiteboard).toBe('思路：贪心');
        expect(updated.startsWith(content.slice(0, content.indexOf('std::vector<Case>')))).toBe(true);
        expect(updateCppTestFile(updated, tests, '思路：贪心')).toBe(updated);
    });

    it('用例里有 )" 时换用带分隔符的原始字符串，仍能正确读回', () => {
        const tricky = [{ input: 'say )"hi"\n', output: ')gocph"\n' }];
        const updated = updateCppTestFile(content, tricky, '');
        expect(updated).toContain('R"gocph1(');
        expect(parseCppTestFile(updated, '/repo/main.cpp').tests[0]).toMatchObject(tricky[0]);
    });

    it('手动改过的文件也能读：分隔符、缩进、空行随意', () => {
        const manual = `// Contest: X - Y
struct Case { std::string in, out; };
std::vector<Case> cases = {
{R"(1
)", R"(2
)"},
  { R"abc(
3
)abc",
    R"abc(
4
)abc" },
};
`;
        expect(isGocphCppTestFile(manual)).toBe(true);
        expect(parseCppTestFile(manual, '/repo/main.cpp').tests).toEqual([
            { id: 1, input: '1\n', output: '2\n' },
            { id: 2, input: '3\n', output: '4\n' },
        ]);
    });

    it('不是 GoCPH 格式时不识别', () => {
        expect(isGocphCppTestFile('int main() {}')).toBe(false);
    });
});

describe('rawDelimiter', () => {
    it('优先不用分隔符', () => {
        expect(rawDelimiter('1 2', '3')).toBe('');
    });

    it('冲突时依次换 gocph、gocph1…', () => {
        expect(rawDelimiter(')"')).toBe('gocph');
        expect(rawDelimiter(')"', ')gocph"')).toBe('gocph1');
    });
});
