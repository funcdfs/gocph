/**
 * 插件支持的语言，以及只由语言决定、与运行环境无关的约定：文件后缀、源文件名、用例文件名。
 * 纯数据与纯函数，不依赖 vscode。
 */

export type Language = 'go' | 'cpp';

export interface LanguageSpec {
    id: Language;
    /** 显示给用户的名字 */
    label: string;
    /** 源文件后缀，含点 */
    ext: string;
    /** 题目目录里的源文件名，例如 main.go */
    srcName: string;
    /** 题目目录里的用例文件名，例如 main_test.go */
    testName: string;
}

export const LANGUAGES: Readonly<Record<Language, LanguageSpec>> = {
    go: { id: 'go', label: 'Go', ext: '.go', srcName: 'main.go', testName: 'main_test.go' },
    cpp: { id: 'cpp', label: 'C++', ext: '.cpp', srcName: 'main.cpp', testName: 'main_test.cpp' },
};

/** 按文件后缀判断语言；不是插件支持的语言返回 undefined */
export function languageOf(filePath: string): Language | undefined {
    const lower = filePath.toLowerCase();
    return (Object.values(LANGUAGES) as LanguageSpec[]).find((spec) => lower.endsWith(spec.ext))?.id;
}

/** VS Code 的 languageId → 插件语言 */
export function languageOfId(languageId: string): Language | undefined {
    return languageId === 'go' || languageId === 'cpp' ? languageId : undefined;
}
