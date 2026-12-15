/**
 * 用例文件是题目数据的唯一存储：元数据在头部注释，用例在中间，白板在文件末尾的块注释。
 * Go 用 main_test.go（用例在 Run(t, []Case{ ... }, main) 里），C++ 用 main_test.cpp（见 cppTestFile.ts）。
 * 本模块只做字符串 ↔ Problem 的转换与读写，不依赖 vscode。
 */
import * as fs from 'fs';
import { languageOf } from '../../shared/language';
import type { Problem, TestCase } from '../../shared/problem';
import { logger } from '../logger';
import { isGocphCppTestFile, parseCppTestFile, updateCppTestFile } from './cppTestFile';
import { testFileOf } from './layout';
import { renderCases, TESTUTIL_IMPORT, type CaseSeed } from './template';
import { normalizeCase, parseHeader, parseWhiteboard, replaceWhiteboard } from './testFileShared';

const CASES_START = /Run\(t,\s*\[\]Case\{/;
const CASES_END = /\},\s*main\)/;
const CASE = /C\(\s*`([\s\S]*?)`\s*,\s*`([\s\S]*?)`\s*\)/g;

/** 是否是 gocph 生成的 Go 格式：必须用 testutil 且有 Run(t, []Case{ 结构 */
export function isGocphTestFile(content: string): boolean {
    return CASES_START.test(content) && content.includes(TESTUTIL_IMPORT);
}

export function parseTestFile(content: string, srcPath: string): Problem {
    return {
        ...parseHeader(content),
        srcPath,
        tests: parseCases(content),
        whiteboard: parseWhiteboard(content),
    };
}

/** 用例 id 就是序号（从 1 起），同一文件多次解析得到的 id 稳定 */
function parseCases(content: string): TestCase[] {
    const tests: TestCase[] = [];
    for (const match of content.matchAll(CASE)) {
        tests.push({
            id: tests.length + 1,
            input: normalizeCase(match[1]),
            output: normalizeCase(match[2]),
        });
    }
    return tests;
}

/** 只替换用例列表与白板，头部注释与其余代码原样保留 */
export function updateTestFile(content: string, tests: readonly CaseSeed[], whiteboard: string): string {
    const start = content.match(CASES_START);
    if (!start || start.index === undefined) {
        throw new Error('无法找到测试用例区域');
    }
    const bodyStart = start.index + start[0].length;
    const endOffset = content.slice(bodyStart).search(CASES_END);
    if (endOffset < 0) {
        throw new Error('无法找到测试用例区域');
    }
    const withCases =
        content.slice(0, bodyStart) + '\n' + renderCases(tests) + '\t' + content.slice(bodyStart + endOffset);
    return replaceWhiteboard(withCases, whiteboard);
}

/** 按源文件的语言选择用例文件的格式 */
function codecFor(srcPath: string) {
    return languageOf(srcPath) === 'cpp'
        ? { is: isGocphCppTestFile, parse: parseCppTestFile, update: updateCppTestFile }
        : { is: isGocphTestFile, parse: parseTestFile, update: updateTestFile };
}

/** 读取源文件对应的题目；没有用例文件或不是 gocph 格式时返回 undefined */
export function readProblem(srcPath: string): Problem | undefined {
    const testPath = testFileOf(srcPath);
    if (!fs.existsSync(testPath)) {
        return undefined;
    }
    try {
        const content = fs.readFileSync(testPath, 'utf-8');
        const codec = codecFor(srcPath);
        return codec.is(content) ? codec.parse(content, srcPath) : undefined;
    } catch (err) {
        logger.error('读取用例文件失败', testPath, err);
        return undefined;
    }
}

/** 把面板里的用例与白板写回用例文件 */
export function writeProblem(problem: Problem): void {
    const testPath = testFileOf(problem.srcPath);
    const content = fs.readFileSync(testPath, 'utf-8');
    fs.writeFileSync(testPath, codecFor(problem.srcPath).update(content, problem.tests, problem.whiteboard));
}
