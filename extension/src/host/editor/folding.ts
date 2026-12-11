import * as vscode from 'vscode';
import type { Language } from '../../shared/language';
import { matchRegionPairs } from './regionMatcher';

/**
 * 为 Go / C++ 文件注册 region 标记的折叠区域（Go 的 `// #region`，C++ 的 `#pragma region`）。
 *
 * 背景：VS Code 的默认折叠策略（editor.foldingStrategy = "auto"）一旦发现有
 * FoldingRangeProvider（gopls、clangd、C/C++ 扩展都会注册），就会完全忽略语言配置里的
 * folding.markers —— 那些标记只在纯缩进策略下生效。而这些语言服务不一定识别 region 注释，
 * 导致骨架区域连折叠箭头都不出现，autoFold 也随之失效。
 *
 * VS Code 会合并多个 provider 的折叠结果，所以这里补一个只认 region
 * 标记的 provider，与语言服务的语法折叠共存。
 */
export function registerRegionFolding(): vscode.Disposable[] {
    return (['go', 'cpp'] as Language[]).map((language) =>
        vscode.languages.registerFoldingRangeProvider(
            { language },
            {
                provideFoldingRanges(document) {
                    const lines: string[] = [];
                    for (let i = 0; i < document.lineCount; i++) {
                        lines.push(document.lineAt(i).text);
                    }
                    return matchRegionPairs(lines, language).map(
                        (pair) => new vscode.FoldingRange(pair.start, pair.end, vscode.FoldingRangeKind.Region),
                    );
                },
            },
        ),
    );
}
