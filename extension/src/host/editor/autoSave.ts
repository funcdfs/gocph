/**
 * 打开 VS Code 的自动保存：刷题时改完就跑，不用再按 Ctrl+S。
 *
 * 插件激活时（以及打开「gocph.开启自动保存」时）检查 files.autoSave 的实际生效值：
 * 只要是 off，就改成 afterDelay——用户设置里是 off 改用户设置，工作区里写了 off 也一起改掉。
 * 已经是 afterDelay / onFocusChange / onWindowChange 的不动。关掉开关不会把自动保存再关上。
 */
import * as vscode from 'vscode';
import { logger } from '../logger';
import { settings } from '../settings';

const OFF = 'off';
const ON = 'afterDelay';

async function enableAutoSave(): Promise<void> {
    if (!settings.forceAutoSave()) {
        return;
    }
    const config = (): vscode.WorkspaceConfiguration => vscode.workspace.getConfiguration('files');
    if (config().get<string>('autoSave') !== OFF) {
        return;
    }
    try {
        const inspected = config().inspect<string>('autoSave');
        // 从低到高逐层改：哪一层写着 off 就改哪一层；都没写（默认值就是 off）时改用户设置
        if (inspected?.globalValue === OFF || inspected?.globalValue === undefined) {
            await config().update('autoSave', ON, vscode.ConfigurationTarget.Global);
        }
        if (inspected?.workspaceValue === OFF) {
            await config().update('autoSave', ON, vscode.ConfigurationTarget.Workspace);
        }
        if (inspected?.workspaceFolderValue === OFF) {
            for (const folder of vscode.workspace.workspaceFolders ?? []) {
                const folderConfig = vscode.workspace.getConfiguration('files', folder.uri);
                if (folderConfig.inspect<string>('autoSave')?.workspaceFolderValue === OFF) {
                    await folderConfig.update('autoSave', ON, vscode.ConfigurationTarget.WorkspaceFolder);
                }
            }
        }
        logger.log('[autoSave] 已打开 files.autoSave = afterDelay');
    } catch (err) {
        logger.error('[autoSave] 打开自动保存失败', err);
    }
}

export function registerAutoSave(): vscode.Disposable {
    void enableAutoSave();
    return vscode.workspace.onDidChangeConfiguration((event) => {
        // 用户（或别的扩展）又把自动保存关了，开关开着就再打开
        if (event.affectsConfiguration('gocph.开启自动保存') || event.affectsConfiguration('files.autoSave')) {
            void enableAutoSave();
        }
    });
}
