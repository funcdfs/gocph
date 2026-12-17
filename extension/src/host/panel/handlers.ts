/**
 * webview → 主进程的消息分发。每个分支只做接线，具体工作交给对应模块。
 */
import * as path from 'path';
import * as vscode from 'vscode';
import type { WebviewMessage } from '../../shared/protocol';
import { languageOf } from '../../shared/language';
import { isHttpUrl } from '../../shared/problem';
import type { ActiveFileTracker } from '../editor/activeFile';
import { commentDebugText } from '../editor/debugLines';
import type { JudgeSession } from '../judge/session';
import { logger } from '../logger';
import { createVoidProblem } from '../problem/create';
import { writeProblem } from '../problem/testFile';
import { settings } from '../settings';
import { readDocumentText, showDocument, workspaceRoot } from '../workspace';
import type { JudgePanel, WebviewMessageHandler } from './JudgePanel';

export interface HandlerDeps {
    panel: JudgePanel;
    session: JudgeSession;
    activeFile: ActiveFileTracker;
}

/** 从面板点「运行」后把焦点还给编辑器，用户可以接着打字或按 Alt+1 */
function focusEditor(): void {
    void vscode.commands.executeCommand('workbench.action.focusActiveEditorGroup');
}

export function createMessageHandler({ panel, session, activeFile }: HandlerDeps): WebviewMessageHandler {
    return async (message: WebviewMessage): Promise<void> => {
        switch (message.command) {
            case 'get-initial-problem':
                activeFile.refresh();
                panel.flush();
                return;

            case 'run-all-and-save':
                focusEditor();
                await session.runAll(message.problem);
                return;

            case 'run-single-and-save':
                focusEditor();
                await session.runSingle(message.problem, message.id);
                return;

            case 'kill-running':
                session.stop();
                return;

            case 'save':
                writeProblem(message.problem);
                return;

            case 'open-file':
                await showDocument(message.filePath);
                return;

            case 'open-url':
                if (isHttpUrl(message.url)) {
                    await vscode.env.openExternal(vscode.Uri.parse(message.url));
                }
                return;

            case 'copy-main-go': {
                // 复制的是给评测机的代码：无论源文件里 dbg 是否被注释，复制出来都注释掉（不改源文件）
                const text = await readDocumentText(message.srcPath);
                const language = languageOf(message.srcPath);
                await vscode.env.clipboard.writeText(language ? commentDebugText(text, language) : text);
                panel.notify('代码已复制到剪贴板（调试代码已注释）', 'success');
                return;
            }

            case 'create-void': {
                const root = workspaceRoot();
                if (!root) {
                    panel.notify('请先打开一个工作区文件夹', 'error');
                    return;
                }
                const dir = createVoidProblem(root, settings.newProblemLanguage());
                logger.log('创建 void 题目', dir.dirPath);
                await showDocument(dir.srcPath);
                activeFile.refresh();
                panel.notify(`已创建 void/${path.basename(dir.dirPath)}`, 'success');
                return;
            }
        }
    };
}
