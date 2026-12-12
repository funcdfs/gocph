/**
 * 插件管的文件（cf / atcoder / void … 目录下的 .go / .cpp，判定与结果面板识别题目完全一致）
 * 统一用「gocph.缩进宽度」（默认 3）显示和缩进；其他文件不碰。
 *
 * 改的是每个编辑器自己的 tabSize / indentSize，不写任何设置，也不依赖绝对路径：
 * - 文件出现在编辑器里（打开、切换、分屏）时设置一次；
 * - 被 VS Code 的缩进检测、用户在状态栏手动改动等改回去时，再设回来；
 * - 设置改了立即对已打开的编辑器生效；设为 0 表示不接管。
 * 不动 insertSpaces：Go 仍然用 Tab（gofmt 的要求），C++ 沿用文件原有的空格 / Tab。
 */
import * as vscode from 'vscode';
import { fileStatusOf } from '../problem/layout';
import { settings } from '../settings';

/** 这个编辑器打开的是不是插件管的题目文件 */
export function isProblemEditor(editor: vscode.TextEditor): boolean {
    const { uri } = editor.document;
    return uri.scheme === 'file' && fileStatusOf(uri.fsPath) !== 'not-allowed';
}

function apply(editor: vscode.TextEditor): void {
    const size = settings.tabSize();
    if (size <= 0 || !isProblemEditor(editor)) {
        return;
    }
    const { tabSize, indentSize } = editor.options;
    if (tabSize === size && (indentSize === size || indentSize === 'tabSize')) {
        return;
    }
    editor.options = { ...editor.options, tabSize: size, indentSize: size };
}

const applyAll = (): void => vscode.window.visibleTextEditors.forEach(apply);

export function registerTabSize(): vscode.Disposable {
    applyAll();
    return vscode.Disposable.from(
        vscode.window.onDidChangeVisibleTextEditors(applyAll),
        vscode.window.onDidChangeActiveTextEditor((editor) => editor && apply(editor)),
        vscode.window.onDidChangeTextEditorOptions((event) => apply(event.textEditor)),
        vscode.workspace.onDidChangeConfiguration((event) => {
            if (event.affectsConfiguration('gocph.缩进宽度') || event.affectsConfiguration('editor')) {
                applyAll();
            }
        }),
    );
}
