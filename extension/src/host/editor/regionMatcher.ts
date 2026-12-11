/**
 * 纯函数版 region 配对逻辑，供 folding.ts 和单元测试使用。
 * 不允许 import 'vscode'，保证可以在 vitest 中直接运行。
 */
import type { Language } from '../../shared/language';

/**
 * 每种语言的折叠标记。Go 与 language-configuration.json 中声明的一致；
 * C++ 是 `#pragma region` / `#pragma endregion`（用户模板用 `#pragma region github_funcdfs` 包住骨架）。
 */
const MARKERS: Record<Language, { start: RegExp; end: RegExp }> = {
    go: { start: /^[ \t]*\/\/[ \t]*#?region\b/, end: /^[ \t]*\/\/[ \t]*#?endregion\b/ },
    cpp: { start: /^[ \t]*#[ \t]*pragma[ \t]+region\b/, end: /^[ \t]*#[ \t]*pragma[ \t]+endregion\b/ },
};

export interface RegionPair {
    /** `// #region` 所在行（0-based） */
    start: number;
    /** `// #endregion` 所在行（0-based），折叠时连同此行一起隐藏 */
    end: number;
}

/**
 * 用栈配对 `// #region` / `// #endregion` 标记，支持嵌套。
 * 未闭合的 start 与多余的 end 都会被忽略，不产生折叠区域。
 */
export function matchRegionPairs(lines: readonly string[], language: Language = 'go'): RegionPair[] {
    const { start: REGION_START, end: REGION_END } = MARKERS[language];
    const stack: number[] = [];
    const pairs: RegionPair[] = [];

    for (let i = 0; i < lines.length; i++) {
        if (REGION_START.test(lines[i])) {
            stack.push(i);
        } else if (REGION_END.test(lines[i])) {
            const start = stack.pop();
            if (start !== undefined && i > start) {
                pairs.push({ start, end: i });
            }
        }
    }

    return pairs;
}
