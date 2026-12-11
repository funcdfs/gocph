/**
 * 在磁盘上创建题目文件。三个入口共用同一套模板：
 * Companion 接题（完整目录）、void 空白题（时间戳目录）、Alt+1 补建用例文件。
 */
import * as fs from 'fs';
import * as path from 'path';
import { languageOf, type Language } from '../../shared/language';
import { problemDirAt, testFileOf, type ProblemDir } from './layout';
import { renderMainSource, renderTestFile, type ProblemSeed } from './template';
import { formatDirTimestamp } from './time';

const EMPTY_CASE = { input: '', output: '' };

export function dirExists(dir: ProblemDir): boolean {
    return fs.existsSync(dir.dirPath) || fs.existsSync(dir.srcPath);
}

/** 在 basePath 后追加 _2、_3… 直到目录不存在 */
export function nextAvailableDir(basePath: string): string {
    let index = 2;
    while (fs.existsSync(`${basePath}_${index}`)) {
        index++;
    }
    return `${basePath}_${index}`;
}

/** 按 dir.language 写入源文件与用例文件；目录不存在则创建，已有文件会被覆盖 */
export function writeProblemFiles(dir: ProblemDir, seed: ProblemSeed, now: Date = new Date()): void {
    fs.mkdirSync(dir.dirPath, { recursive: true });
    fs.writeFileSync(dir.srcPath, renderMainSource(seed.url, now));
    fs.writeFileSync(dir.testPath, renderTestFile(dir.language, seed, now));
}

/** void/<时间戳>/ 下的空白题目，随手写代码用 */
export function createVoidProblem(workspaceRoot: string, language: Language, now: Date = new Date()): ProblemDir {
    const stamp = formatDirTimestamp(now);
    const dir = problemDirAt(path.join(workspaceRoot, 'void', stamp), language);
    fs.mkdirSync(dir.dirPath, { recursive: true });
    fs.writeFileSync(dir.srcPath, renderMainSource(undefined, now));
    fs.writeFileSync(
        dir.testPath,
        renderTestFile(language, { name: stamp, group: 'Void', url: 'https://github.com/funcdfs', tests: [EMPTY_CASE] }, now),
    );
    return dir;
}

/**
 * 给已有的源文件补一个带空用例的用例文件，格式按源文件的语言。
 * 用例文件已存在时不做任何事并返回 false，避免覆盖用户自己写的测试。
 */
export function createTestFileFor(srcPath: string, now: Date = new Date()): boolean {
    const testPath = testFileOf(srcPath);
    const language = languageOf(srcPath);
    if (!language || fs.existsSync(testPath)) {
        return false;
    }
    const name = path.basename(srcPath, path.extname(srcPath));
    fs.writeFileSync(testPath, renderTestFile(language, { name, group: 'Local', url: srcPath, tests: [EMPTY_CASE] }, now));
    return true;
}
