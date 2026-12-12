/**
 * 把 debugLines 的结果落到文档上：Alt+3 和「全部通过后自动注释」共用。
 * 用 WorkspaceEdit 改文档，文件不在前台也能改，改完立即保存，在编辑器里一次撤销即可还原。
 */
import * as vscode from 'vscode';
import { commentDebugLines, toggleDebugLines, type DebugLanguage, type ToggleResult } from './debugLines';

/** 文档的语言是否支持调试代码切换；其他语言返回 undefined */
export function debugLanguageOf(document: vscode.TextDocument): DebugLanguage | undefined {
    if (document.languageId === 'go') {
        return 'go';
    }
    if (document.languageId === 'cpp') {
        return 'cpp';
    }
    return undefined;
}

/**
 * toggle：Alt+3 的切换；comment：只注释，已经注释过就不动。
 * 不支持的语言、没有可改的调试代码时返回 action 为 none，文档不变。
 */
export async function applyDebugLines(document: vscode.TextDocument, mode: 'toggle' | 'comment'): Promise<ToggleResult> {
    const before = Array.from({ length: document.lineCount }, (_, i) => document.lineAt(i).text);
    const language = debugLanguageOf(document);
    if (!language) {
        return { lines: before, action: 'none', calls: 0, block: false };
    }
    const result = (mode === 'toggle' ? toggleDebugLines : commentDebugLines)(before, language);
    if (result.action === 'none') {
        return result;
    }

    const edit = new vscode.WorkspaceEdit();
    result.lines.forEach((line, i) => {
        if (line !== before[i]) {
            edit.replace(document.uri, document.lineAt(i).range, line);
        }
    });
    await vscode.workspace.applyEdit(edit);
    // 改完直接存盘，不用再手动 Ctrl+S；撤销不受影响
    await document.save();
    return result;
}

/** 状态栏 / 面板提示用的说明文字，例如「已注释 3 行调试代码和 dbg 函数」 */
export function describeDebugChange(result: ToggleResult): string {
    const verb = result.action === 'commented' ? '已注释' : '已取消注释';
    const block = result.block ? '和 dbg 函数' : '';
    return `${verb} ${result.calls} 行调试代码${block}`;
}
