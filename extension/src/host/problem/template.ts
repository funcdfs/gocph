/**
 * 源文件与用例文件的唯一模板来源（Go 的 main_test.go 在这里，C++ 的 main_test.cpp 在 cppTestFile.ts）。
 * Companion 接题、void 空白题、Alt+1 补建用例文件、面板保存用例，都经过这里。
 */
import type { Language } from '../../shared/language';
import type { TestCase } from '../../shared/problem';
import { renderTestCpp } from './cppTestFile';
import { renderWhiteboard, withTrailingNewline } from './testFileShared';
import { formatLocalTime } from './time';

export { renderWhiteboard };

export const TESTUTIL_IMPORT = 'github.com/funcdfs/gocph/tool/testutil';

export type CaseSeed = Pick<TestCase, 'input' | 'output'>;

export interface ProblemSeed {
    name: string;
    group: string;
    url: string;
    tests: CaseSeed[];
}

/** 源文件头部两行注释，Go 与 C++ 通用；url 为空时只写时间行 */
export function renderMainSource(url: string | undefined, now: Date = new Date()): string {
    const link = url ? `// link: ${url}\n` : '';
    return `${link}// time: ${formatLocalTime(now)} https://github.com/funcdfs\n\n\n`;
}

/** Run(t, []Case{ 与 }, main) 之间的用例列表，缩进与 gofmt 一致 */
export function renderCases(tests: readonly CaseSeed[]): string {
    return tests
        .map(
            (t, i) =>
                `\t\t// case ${i + 1}\n` +
                `\t\tC(\`\n${withTrailingNewline(t.input)}\`, \`\n${withTrailingNewline(t.output)}\`),\n`,
        )
        .join('');
}

/** 头部注释格式为 "Contest: {group} - {name}"，解析时按最后一个 " - " 拆分 */
export function renderTestGo(seed: ProblemSeed, now: Date = new Date()): string {
    return `package main

import (
\t"testing"

\t. "${TESTUTIL_IMPORT}"
)

// Contest: ${seed.group} - ${seed.name}
// URL: ${seed.url}
// Time: ${formatLocalTime(now)}

func TestSolution(t *testing.T) {
\tRun(t, []Case{
${renderCases(seed.tests)}\t}, main)
}

${renderWhiteboard('')}`;
}

/** 按语言生成用例文件 */
export function renderTestFile(language: Language, seed: ProblemSeed, now: Date = new Date()): string {
    return language === 'cpp' ? renderTestCpp(seed, now) : renderTestGo(seed, now);
}
