/**
 * 工作区布局：哪些目录归插件管、题目 URL 落到哪个目录、源文件与用例文件如何配对。
 * 源文件 main.go / main.cpp 与用例文件 main_test.go / main_test.cpp 一一对应。
 * 纯函数，不依赖 vscode。
 */
import * as path from 'path';
import { LANGUAGES, languageOf, type Language } from '../../shared/language';
import type { FileStatus } from '../../shared/problem';

/** 只有这些目录（任意层级）下的 Go / C++ 文件才会被识别为题目 */
export const ALLOWED_DIRECTORIES: readonly string[] = [
    'cf',
    'atcoder',
    'acwing',
    'luogu',
    'nowcoder',
    'others',
    'void',
];

export function isInAllowedDirectory(filePath: string): boolean {
    const dirs = filePath.split(/[\\/]/).slice(0, -1);
    return dirs.some((segment) => ALLOWED_DIRECTORIES.includes(segment));
}

const TEST_SUFFIX = /_test(\.(?:go|cpp))$/i;

export function isTestFile(filePath: string): boolean {
    return TEST_SUFFIX.test(filePath);
}

/** main.go → main_test.go；main.cpp → main_test.cpp */
export function testFileOf(srcPath: string): string {
    const { dir, name, ext } = path.parse(srcPath);
    return path.join(dir, `${name}_test${ext}`);
}

/** main_test.go → main.go；main_test.cpp → main.cpp */
export function sourceFileOf(testPath: string): string {
    return testPath.replace(TEST_SUFFIX, '$1');
}

export function fileStatusOf(filePath: string | undefined): FileStatus {
    if (!filePath) {
        return 'no-file';
    }
    if (!languageOf(filePath) || !isInAllowedDirectory(filePath)) {
        return 'not-allowed';
    }
    return isTestFile(filePath) ? 'is-test-file' : 'valid';
}

/** 无论传入源文件还是用例文件，都解析出配对的两个路径 */
export function problemPathsOf(filePath: string): { srcPath: string; testPath: string } {
    const srcPath = isTestFile(filePath) ? sourceFileOf(filePath) : filePath;
    return { srcPath, testPath: testFileOf(srcPath) };
}

// ---------------------------------------------------------------------------
// 题目 URL → 目录
// ---------------------------------------------------------------------------

export interface ProblemDir {
    dirPath: string;
    language: Language;
    srcPath: string;
    testPath: string;
}

export function problemDirAt(dirPath: string, language: Language): ProblemDir {
    const spec = LANGUAGES[language];
    return {
        dirPath,
        language,
        srcPath: path.join(dirPath, spec.srcName),
        testPath: path.join(dirPath, spec.testName),
    };
}

/**
 * 清理题目名用作目录名：
 * 去掉开头的题号前缀（"A - "、"B. "、"C1 - "），只保留中文、字母、数字，其余折叠成单个下划线。
 */
export function cleanName(raw: string): string {
    return raw
        .replace(/^[A-Za-z]\d*\s*[-.:]\s*/, '')
        .replace(/[^一-龥a-zA-Z0-9]+/g, '_')
        .replace(/_+/g, '_')
        .replace(/^_|_$/g, '');
}

/**
 * Codeforces: cf/{区间}/{contestId}/{problemId}_{name}
 * AtCoder:    atcoder/{contest}/{name}
 * AcWing:     acwing/{problemId}_{name}
 * Luogu:      luogu/{problemId}_{name}
 * NowCoder:   nowcoder/{name}
 * 其他:       others/{name}
 */
export function problemDirFor(workspaceRoot: string, url: string, problemName: string, language: Language): ProblemDir {
    const name = cleanName(problemName);
    return problemDirAt(path.join(workspaceRoot, ...relativeDirFor(url, name)), language);
}

export function relativeDirFor(url: string, name: string): string[] {
    if (url.includes('codeforces.com')) {
        return codeforcesDir(url, name);
    }
    if (url.includes('atcoder.jp')) {
        const contest = url.match(/\/contests\/([^/?#]+)/)?.[1]?.toLowerCase();
        return ['atcoder', contest ?? 'unknown', name];
    }
    if (url.includes('acwing.com')) {
        const id = url.match(/\/problem\/content\/(\d+)/)?.[1];
        return ['acwing', id ? `${id}_${name}` : name];
    }
    if (url.includes('luogu.com.cn')) {
        const id = url.match(/\/problem\/([^/?#]+)/)?.[1];
        return ['luogu', id ? `${id}_${name}` : name];
    }
    if (url.includes('nowcoder.com')) {
        return ['nowcoder', name];
    }
    return ['others', name];
}

/** 每 200 场一个区间目录，例如 1945 → 1800_2000 */
function codeforcesDir(url: string, name: string): string[] {
    const match =
        url.match(/\/contest\/(\d+)\/problem\/([^/?#]+)/) ??
        url.match(/\/problemset\/problem\/(\d+)\/([^/?#]+)/);
    if (!match) {
        return ['cf', 'unknown', name];
    }
    const contestId = match[1];
    const problemId = match[2].toUpperCase();
    const rangeStart = Math.floor(Number(contestId) / 200) * 200;
    return ['cf', `${rangeStart}_${rangeStart + 200}`, contestId, `${problemId}_${name}`];
}
