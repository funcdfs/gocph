/**
 * main_test.cpp：C++ 题目的用例与白板存放处。本身是合法的 C++（编辑器不报错），但不参与编译。
 *
 *   // Contest: {group} - {name}
 *   // URL: {url}
 *   ...
 *   std::vector<Case> cases = {
 *       // ---------- 用例 1 ----------
 *       {
 *           R"(
 *   输入
 *   )",
 *           R"(
 *   期望输出
 *   )",
 *       },
 *   };
 *   /* 白板 *\/
 *
 * 读取时按 `cases = {` 与其后第一个顶格的 `};` 定位用例区域，区域里的原始字符串两两一组（输入、期望输出）。
 * 纯函数，不依赖 vscode。
 */
import type { Problem, TestCase } from '../../shared/problem';
import type { CaseSeed, ProblemSeed } from './template';
import { formatLocalTime } from './time';
import { normalizeCase, parseHeader, parseWhiteboard, renderWhiteboard, replaceWhiteboard, withTrailingNewline } from './testFileShared';

const CASES_START = /std::vector<Case>\s+cases\s*=\s*\{/;
const CASES_END = /^\};/m;
/** R"分隔符(内容)分隔符"；分隔符最长 16 个字符，不含括号、反斜杠和空白 */
const RAW_STRING = /R"([^()\\\s]{0,16})\(([\s\S]*?)\)\1"/g;

/** 每个用例上下的空行，方便手动复制修改 */
const GAP = '\n\n\n';

export function isGocphCppTestFile(content: string): boolean {
    return CASES_START.test(content) && /struct\s+Case\b/.test(content);
}

/** 选一个内容里不会提前结束字符串的分隔符：优先不用分隔符，其次 gocph、gocph1、gocph2… */
export function rawDelimiter(...texts: string[]): string {
    const fits = (d: string): boolean => texts.every((t) => !t.includes(`)${d}"`));
    if (fits('')) {
        return '';
    }
    for (let i = 0; ; i++) {
        const d = i === 0 ? 'gocph' : `gocph${i}`;
        if (fits(d)) {
            return d;
        }
    }
}

function rawString(text: string, delimiter: string): string {
    return `R"${delimiter}(\n${withTrailingNewline(text)})${delimiter}"`;
}

/** cases = { 与 }; 之间的内容：每个用例上下各留空行，编号按顺序重新生成 */
export function renderCppCases(tests: readonly CaseSeed[]): string {
    const body = tests
        .map((t, i) => {
            const d = rawDelimiter(t.input, t.output);
            return (
                `    // ---------- 用例 ${i + 1} ----------\n` +
                `    {\n` +
                `        ${rawString(t.input, d)},\n` +
                `        ${rawString(t.output, d)},\n` +
                `    },\n`
            );
        })
        .join(GAP);
    return `\n${GAP}${body}${GAP}`;
}

export function renderTestCpp(seed: ProblemSeed, now: Date = new Date()): string {
    return `// Contest: ${seed.group} - ${seed.name}
// URL: ${seed.url}
// Time: ${formatLocalTime(now)}
//
// 本文件由 GoCPH 维护：只保存用例和白板，不参与编译。
// 用例可以在 GoCPH 面板里修改，也可以直接改下面的 cases：每个用例是一对原始字符串，先输入、后期望输出。

#include <string>
#include <vector>

struct Case {
    std::string in;   // 输入
    std::string out;  // 期望输出
};

std::vector<Case> cases = {${renderCppCases(seed.tests)}};

${renderWhiteboard('')}`;
}

/** 用例区域的起止下标：start 是 `{` 之后，end 是 `};` 所在位置 */
function casesRegion(content: string): { start: number; end: number } | undefined {
    const start = content.match(CASES_START);
    if (!start || start.index === undefined) {
        return undefined;
    }
    const bodyStart = start.index + start[0].length;
    const end = content.slice(bodyStart).search(CASES_END);
    return end < 0 ? undefined : { start: bodyStart, end: bodyStart + end };
}

function parseCppCases(content: string): TestCase[] {
    const region = casesRegion(content);
    if (!region) {
        return [];
    }
    const strings = [...content.slice(region.start, region.end).matchAll(RAW_STRING)].map((m) => m[2]);
    const tests: TestCase[] = [];
    for (let i = 0; i + 1 < strings.length; i += 2) {
        tests.push({ id: tests.length + 1, input: normalizeCase(strings[i]), output: normalizeCase(strings[i + 1]) });
    }
    return tests;
}

export function parseCppTestFile(content: string, srcPath: string): Problem {
    return {
        ...parseHeader(content),
        srcPath,
        tests: parseCppCases(content),
        whiteboard: parseWhiteboard(content),
    };
}

/** 只替换用例区域与白板，头部注释与其余内容原样保留 */
export function updateCppTestFile(content: string, tests: readonly CaseSeed[], whiteboard: string): string {
    const region = casesRegion(content);
    if (!region) {
        throw new Error('无法找到测试用例区域');
    }
    const withCases = content.slice(0, region.start) + renderCppCases(tests) + content.slice(region.end);
    return replaceWhiteboard(withCases, whiteboard);
}
