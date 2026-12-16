/**
 * 把插件注册成 C++ 的默认格式化程序：格式化统一走插件内置的 clang-format 配置，
 * clang-format 可执行文件自动查找（见 cppFormatCore）。
 */
import * as vscode from 'vscode';
import { logger } from '../logger';
import { settings } from '../settings';
import { bundledStyleFile, resolveClangFormat, runClangFormat } from './cppFormatCore';

export function registerCppFormat(extensionPath: string): vscode.Disposable {
    const styleFile = bundledStyleFile(extensionPath);
    return vscode.languages.registerDocumentFormattingEditProvider(
        { language: 'cpp' },
        {
            async provideDocumentFormattingEdits(document) {
                const command = resolveClangFormat(settings.clangFormatCommand());
                if (!command) {
                    void vscode.window.showErrorMessage(
                        '找不到 clang-format：装一个 mingw-w64 的 clang-format 或执行 winget install LLVM.LLVM，' +
                            '也可以在设置「C++格式化命令」里填完整路径。',
                    );
                    return [];
                }
                const text = document.getText();
                try {
                    const formatted = await runClangFormat(command, styleFile, document.uri.fsPath, text);
                    if (formatted === text) {
                        return [];
                    }
                    const fullRange = new vscode.Range(document.positionAt(0), document.positionAt(text.length));
                    return [vscode.TextEdit.replace(fullRange, formatted)];
                } catch (err) {
                    logger.error('C++ 格式化失败', err);
                    const message = err instanceof Error ? err.message : String(err);
                    void vscode.window.showErrorMessage(`C++ 格式化失败：${message}`);
                    return [];
                }
            },
        },
    );
}
