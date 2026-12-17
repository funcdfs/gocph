/**
 * 命令面板 / 快捷键入口：runAllTests (Alt+1)、stopTests (Alt+2)、toggleDebug (Alt+3)
 */
import * as path from 'path';
import * as vscode from 'vscode';
import { applyDebugLines, debugLanguageOf, describeDebugChange } from './editor/debugEdit';
import type { ActiveFileTracker } from './editor/activeFile';
import type { JudgeSession } from './judge/session';
import { logger } from './logger';
import type { JudgePanel } from './panel/JudgePanel';
import { createTestFileFor } from './problem/create';
import { fileStatusOf, problemPathsOf } from './problem/layout';
import { readProblem } from './problem/testFile';

export interface CommandDeps {
    panel: JudgePanel;
    session: JudgeSession;
    activeFile: ActiveFileTracker;
}

export function registerCommands(deps: CommandDeps): vscode.Disposable[] {
    const { panel, session } = deps;
    return [
        vscode.commands.registerCommand('gocph.runAllTests', () => runActiveFile(deps)),

        vscode.commands.registerCommand('gocph.stopTests', () => {
            session.stop();
            panel.notify('已请求停止运行测试', 'info');
        }),

        vscode.commands.registerCommand('gocph.toggleDebug', () => toggleDebug()),
    ];
}

/** Alt+3：把当前文件的调试代码整体注释 / 取消注释，一次撤销即可还原 */
async function toggleDebug(): Promise<void> {
    const editor = vscode.window.activeTextEditor;
    if (!editor) {
        return;
    }
    if (!debugLanguageOf(editor.document)) {
        void vscode.window.setStatusBarMessage('GoCPH: 只支持 Go 和 C++ 文件', 3000);
        return;
    }
    const result = await applyDebugLines(editor.document, 'toggle');
    const text = result.action === 'none' ? '没有找到调试代码' : describeDebugChange(result);
    void vscode.window.setStatusBarMessage(`GoCPH: ${text}`, 3000);
}

/**
 * 运行当前文件的全部用例。在源文件或用例文件里按都可以；
 * 还没有用例文件时先按模板补一个空用例，交给面板编辑而不运行。
 */
async function runActiveFile({ panel, session, activeFile }: CommandDeps): Promise<void> {
    const editor = vscode.window.activeTextEditor;
    if (!editor) {
        return;
    }
    // 从侧边栏面板里触发（焦点在 webview）时也把焦点还给编辑器，方便接着打字
    void vscode.commands.executeCommand('workbench.action.focusActiveEditorGroup');
    const filePath = editor.document.fileName;
    if (fileStatusOf(filePath) === 'not-allowed') {
        panel.focus();
        panel.notify('只支持题目目录（cf / atcoder / void …）下的 .go / .cpp 文件', 'error');
        return;
    }

    const { srcPath, testPath } = problemPathsOf(filePath);
    const problem = readProblem(srcPath);
    if (!problem) {
        if (createTestFileFor(srcPath)) {
            logger.log('补建用例文件', testPath);
            panel.focus();
            activeFile.refresh();
        } else {
            panel.focus();
            panel.notify(`${path.basename(testPath)} 不是 GoCPH 生成的格式，无法读取用例`, 'error');
        }
        return;
    }

    panel.focus();
    panel.post({ command: 'new-problem', problem, fileStatus: 'valid', mainFilePath: srcPath, testFilePath: testPath });
    await session.runAll(problem);
}
