/**
 * 在真实 VS Code 里跑的集成测试（由 test/vscode/run.mjs 启动，扩展以开发模式加载）。
 * 只验证一件事：插入模板 snippet 后，`// #region main` 骨架会被自动折叠，且不打断 snippet 会话。
 * 不用 mocha，自己记失败清单，最后统一抛错让 runTests 返回非零。
 */
import * as assert from 'assert';
import * as fs from 'fs';
import * as path from 'path';
import * as vscode from 'vscode';

const sleep = (ms: number): Promise<void> => new Promise((resolve) => setTimeout(resolve, ms));

async function waitFor(what: string, check: () => boolean | Promise<boolean>, timeoutMs: number): Promise<number> {
    const begin = Date.now();
    while (Date.now() - begin < timeoutMs) {
        if (await check()) {
            return Date.now() - begin;
        }
        await sleep(100);
    }
    throw new Error(`等待超时（${timeoutMs}ms）: ${what}`);
}

/** 与 autoFold.ts 中的判定一致：折叠后某个可见区间恰好在 line 结束 */
function isFolded(editor: vscode.TextEditor, line: number): boolean {
    return line < editor.document.lineCount - 1 && editor.visibleRanges.some((r) => r.end.line === line);
}

async function openGoFile(workspace: string, rel: string, content: string): Promise<vscode.TextEditor> {
    const file = path.join(workspace, rel);
    fs.mkdirSync(path.dirname(file), { recursive: true });
    fs.writeFileSync(file, content);
    const document = await vscode.workspace.openTextDocument(file);
    return vscode.window.showTextDocument(document, { preview: false });
}

export async function run(): Promise<void> {
    const failures: string[] = [];
    const test = async (name: string, fn: () => Promise<void>): Promise<void> => {
        try {
            await fn();
            console.log(`  ✔ ${name}`);
        } catch (err) {
            failures.push(name);
            console.error(`  ✘ ${name}\n    ${err instanceof Error ? err.stack : String(err)}`);
        }
    };

    const workspace = vscode.workspace.workspaceFolders![0].uri.fsPath;
    const extensionRoot = path.resolve(__dirname, '..');
    const snippets = JSON.parse(fs.readFileSync(path.join(extensionRoot, 'snippets', 'templates.json'), 'utf-8')) as Record<
        string,
        { body: string[] }
    >;
    const cpBody = snippets.cp.body.join('\n');
    const cpEndregion = snippets.cp.body.findIndex((l) => l.includes('#endregion'));

    const goExt = vscode.extensions.getExtension('golang.go');
    console.log(`\n[suite] VS Code ${vscode.version}, golang.go ${goExt ? '已安装' : '未安装'}`);

    // 打开一个 Go 文件触发 onLanguage:go 激活
    const warmup = await openGoFile(workspace, 'warmup/main.go', 'package main\n\nfunc main() {\n}\n');
    const gocph = vscode.extensions.getExtension('funcdfs.gocph');
    assert.ok(gocph, '扩展 funcdfs.gocph 未加载');
    await gocph.activate();
    console.log(`[suite] gocph 已激活`);

    if (goExt) {
        // 等 gopls 起来：它给函数体提供的折叠范围出现即视为就绪
        const ms = await waitFor(
            'gopls 提供折叠范围',
            async () => {
                const ranges =
                    (await vscode.commands.executeCommand<vscode.FoldingRange[]>(
                        'vscode.executeFoldingRangeProvider',
                        warmup.document.uri,
                    )) ?? [];
                return ranges.some((r) => r.start === 2);
            },
            90_000,
        );
        console.log(`[suite] gopls 就绪，用时 ${ms}ms`);
    }

    await test('region provider 与 gopls 的折叠范围合并，// #region main 处有 Region 类型的范围', async () => {
        const editor = await openGoFile(workspace, 'void/provider/main.go', '// time: x\n\n' + cpBody.replace('$0', '') + '\n');
        const ranges = await waitFor2Ranges(editor.document.uri, (rs) => rs.some((r) => r.start === 2));
        const region = ranges.find((r) => r.start === 2)!;
        assert.strictEqual(region.end, 2 + cpEndregion, '折叠范围应到 // #endregion main 那一行');
        assert.strictEqual(region.kind, vscode.FoldingRangeKind.Region);
        if (goExt) {
            assert.ok(ranges.some((r) => r.start !== 2), 'gopls 的语法折叠范围也应存在（两个 provider 共存）');
        }
    });

    await test('打开一个已经含骨架的文件不会被自动折叠', async () => {
        const editor = await openGoFile(workspace, 'void/existing/main.go', '// time: x\n\n' + cpBody.replace('$0', '') + '\n');
        await sleep(3000);
        assert.strictEqual(isFolded(editor, 2), false);
    });

    await test('插入 cp snippet 后骨架自动折叠，snippet 会话继续有效', async () => {
        const editor = await openGoFile(workspace, 'void/snippet/main.go', '// time: x\n\n\n');
        editor.selection = new vscode.Selection(2, 0, 2, 0);
        // 真实模板正文，把 $0 换成带占位符的形式以验证会话没被折叠打断
        const body = cpBody.replace('$0', '${1:todo}$0');
        await editor.insertSnippet(new vscode.SnippetString(body));
        assert.strictEqual(editor.document.getText(editor.selection), 'todo', '插入后选区应停在 $1 占位符上');

        const ms = await waitFor('第 2 行被折叠', () => isFolded(editor, 2), 15_000);
        console.log(`    折叠用时 ${ms}ms`);
        assert.strictEqual(editor.document.lineAt(2).text, '// #region main');
        assert.strictEqual(editor.document.getText(editor.selection), 'todo', '折叠不应改变选区');

        // 会话仍在：跳到 $0 后选区应变成空且离开占位符
        await vscode.commands.executeCommand('jumpToNextSnippetPlaceholder');
        await sleep(200);
        assert.ok(editor.selection.isEmpty, 'jumpToNextSnippetPlaceholder 后选区应为空（到达 $0）');
        assert.notStrictEqual(editor.document.getText(editor.selection), 'todo');
        // 骨架保持折叠
        assert.strictEqual(isFolded(editor, 2), true, '跳转 tabstop 后骨架应仍处于折叠状态');
    });

    await test('通过扩展贡献的 snippet（editor.action.insertSnippet name=tt）插入也会折叠', async () => {
        const editor = await openGoFile(workspace, 'void/contributed/main.go', '// time: x\n\n\n');
        editor.selection = new vscode.Selection(2, 0, 2, 0);
        await vscode.commands.executeCommand('editor.action.insertSnippet', { langId: 'go', name: 'tt' });
        await waitFor('文档包含 #region main', () => editor.document.getText().includes('// #region main'), 5_000);
        assert.strictEqual(editor.document.lineAt(2).text, '// #region main');
        const ms = await waitFor('第 2 行被折叠', () => isFolded(editor, 2), 15_000);
        console.log(`    折叠用时 ${ms}ms`);
        const endregion = snippets.tt.body.findIndex((l) => l.includes('#endregion'));
        // 折叠后可见区间应从 // #endregion main 的下一行继续
        assert.ok(
            editor.visibleRanges.some((r) => r.start.line === 2 + endregion + 1),
            `可见区间应从第 ${2 + endregion + 1} 行继续: ${JSON.stringify(editor.visibleRanges.map((r) => [r.start.line, r.end.line]))}`,
        );
    });

    await test('同一文件里第二次插入模板仍会折叠', async () => {
        const editor = await openGoFile(workspace, 'void/twice/main.go', '// time: x\n\n\n');
        editor.selection = new vscode.Selection(2, 0, 2, 0);
        await editor.insertSnippet(new vscode.SnippetString(cpBody));
        await waitFor('第一次折叠', () => isFolded(editor, 2), 15_000);

        // 清空后再插一次
        await editor.edit((b) => b.delete(new vscode.Range(0, 0, editor.document.lineCount, 0)));
        await editor.edit((b) => b.insert(new vscode.Position(0, 0), '// time: y\n\n\n'));
        await sleep(300);
        editor.selection = new vscode.Selection(2, 0, 2, 0);
        await editor.insertSnippet(new vscode.SnippetString(cpBody));
        const ms = await waitFor('第二次折叠', () => isFolded(editor, 2), 15_000);
        console.log(`    第二次折叠用时 ${ms}ms`);
    });

    await test('用户手动展开后不会被折回去', async () => {
        const editor = await openGoFile(workspace, 'void/unfold/main.go', '// time: x\n\n\n');
        editor.selection = new vscode.Selection(2, 0, 2, 0);
        await editor.insertSnippet(new vscode.SnippetString(cpBody));
        await waitFor('折叠', () => isFolded(editor, 2), 15_000);
        await vscode.commands.executeCommand('editor.unfold', { levels: 1, selectionLines: [2] });
        await waitFor('展开生效', () => !isFolded(editor, 2), 3_000);
        await sleep(5_000); // 覆盖 autoFold 剩余的重试窗口
        assert.strictEqual(isFolded(editor, 2), false, '手动展开后 5 秒内不应被再次折叠');
    });

    await test('关闭「自动折叠骨架」设置后不再折叠', async () => {
        const config = vscode.workspace.getConfiguration('gocph');
        await config.update('自动折叠骨架', false, vscode.ConfigurationTarget.Global);
        try {
            const editor = await openGoFile(workspace, 'void/disabled/main.go', '// time: x\n\n\n');
            editor.selection = new vscode.Selection(2, 0, 2, 0);
            await editor.insertSnippet(new vscode.SnippetString(cpBody));
            await sleep(3000);
            assert.strictEqual(isFolded(editor, 2), false);
        } finally {
            await config.update('自动折叠骨架', undefined, vscode.ConfigurationTarget.Global);
        }
    });

    await test('Alt+3（gocph.toggleDebug）注释 / 取消注释 dbg，一次撤销即可还原', async () => {
        const original = '// time: x\n\n' + cpBody.replace('$0', 'n := 1\n\tdbg(n)') + '\n';
        const editor = await openGoFile(workspace, 'void/toggle/main.go', original);
        const doc = editor.document;

        await vscode.commands.executeCommand('gocph.toggleDebug');
        const commented = doc.getText();
        assert.ok(commented.includes('\t// dbg(n)'), '调用行应被注释');
        assert.ok(commented.includes('// func dbg(args ...any) {'), 'dbg 函数应被注释');

        await vscode.commands.executeCommand('gocph.toggleDebug');
        assert.strictEqual(doc.getText(), original, '再切换一次应回到原样');

        await vscode.commands.executeCommand('gocph.toggleDebug');
        await vscode.commands.executeCommand('undo');
        assert.strictEqual(doc.getText(), original, '一次撤销应还原整次切换');
    });

    await test('C++：插入 tt 模板后 #pragma region 骨架自动折叠，Alt+3 切换 dbg', async () => {
        const cppTemplates = JSON.parse(
            fs.readFileSync(path.join(extensionRoot, 'snippets', 'cpp', 'templates.json'), 'utf-8'),
        ) as Record<string, { body: string[] }>;
        const file = path.join(workspace, 'void', 'cpp', 'main.cpp');
        fs.mkdirSync(path.dirname(file), { recursive: true });
        fs.writeFileSync(file, '// time: x\n\n\n');
        const document = await vscode.workspace.openTextDocument(file);
        const editor = await vscode.window.showTextDocument(document, { preview: false });
        assert.strictEqual(document.languageId, 'cpp');

        editor.selection = new vscode.Selection(2, 0, 2, 0);
        await editor.insertSnippet(new vscode.SnippetString(cppTemplates.tt.body.join('\n')));
        const ms = await waitFor('C++ 骨架被折叠', () => isFolded(editor, 2), 15_000);
        console.log(`    折叠用时 ${ms}ms`);
        assert.ok(document.lineAt(2).text.startsWith('#pragma region headers_and_definitions'));

        await vscode.commands.executeCommand('gocph.toggleDebug');
        assert.ok(document.getText().includes('   // dbg(_case);'), 'dbg(_case) 应被注释');
        await vscode.commands.executeCommand('gocph.toggleDebug');
        assert.ok(document.getText().includes('\n   dbg(_case);'), '再切换一次应取消注释');
    });

    await test('Alt+1 全部通过后自动注释 dbg，已注释的不会被再次打开', async () => {
        const original = [
            'package main',
            '',
            'import (',
            '\t"fmt"',
            '\t"os"',
            ')',
            '',
            'func dbg(args ...any) {',
            '\tfmt.Fprintln(os.Stderr, args...)',
            '}',
            '',
            'func main() {',
            '\tn := 1',
            '\tdbg(n)',
            '\t_ = n',
            '\tfmt.Fprint(os.Stdout)',
            '}',
            '',
        ].join('\n');
        const editor = await openGoFile(workspace, 'void/autodbg/main.go', original);
        const doc = editor.document;
        // 第一次按 Alt+1 只补建空用例（输入、期望都为空），不运行
        await vscode.commands.executeCommand('gocph.runAllTests');
        assert.ok(fs.existsSync(path.join(workspace, 'void/autodbg/main_test.go')), '应补建用例文件');
        assert.strictEqual(doc.getText(), original, '只补建用例时不改源码');

        await vscode.commands.executeCommand('gocph.runAllTests');
        await waitFor('dbg 被自动注释', () => doc.getText().includes('\t// dbg(n)'), 60_000);
        assert.ok(doc.getText().includes('// func dbg(args ...any) {'), 'dbg 函数应一起注释');
        assert.strictEqual(doc.isDirty, false, '自动注释后应已存盘');

        const commented = doc.getText();
        await vscode.commands.executeCommand('gocph.runAllTests');
        assert.strictEqual(doc.getText(), commented, '已注释时再跑一遍不应打开');
    });

    await test('自动保存：files.autoSave 是 off 时被改成 afterDelay，手动关掉会再打开', async () => {
        const files = (): vscode.WorkspaceConfiguration => vscode.workspace.getConfiguration('files');
        await waitFor('激活后自动保存已打开', () => files().get('autoSave') === 'afterDelay', 10_000);
        await files().update('autoSave', 'off', vscode.ConfigurationTarget.Global);
        await waitFor('关掉后又被打开', () => files().get('autoSave') === 'afterDelay', 10_000);
        await files().update('autoSave', 'onFocusChange', vscode.ConfigurationTarget.Global);
        await sleep(500);
        assert.strictEqual(files().get('autoSave'), 'onFocusChange', '其他自动保存方式不动');
        await files().update('autoSave', undefined, vscode.ConfigurationTarget.Global);
    });

    await test('缩进宽度：题目文件（含用例文件、C++）是 3，其他文件不动', async () => {
        const go = await openGoFile(workspace, 'void/tab/main.go', 'package main\n\nfunc main() {\n\tprintln(1)\n}\n');
        await waitFor('main.go 的 tabSize 变成 3', () => go.options.tabSize === 3, 5_000);
        assert.strictEqual(go.options.indentSize, 3);
        assert.strictEqual(go.options.insertSpaces, false, 'Go 仍然用 Tab');

        const goTest = await openGoFile(workspace, 'void/tab/main_test.go', 'package main\n');
        await waitFor('main_test.go 的 tabSize 变成 3', () => goTest.options.tabSize === 3, 5_000);

        const outside = await openGoFile(workspace, 'notproblem/main.go', 'package main\n\nfunc main() {\n\tprintln(1)\n}\n');
        await sleep(500);
        assert.notStrictEqual(outside.options.tabSize, 3, '题目目录以外的文件不动');

        const cppFile = path.join(workspace, 'cf', '2000', 'A', 'main.cpp');
        fs.mkdirSync(path.dirname(cppFile), { recursive: true });
        fs.writeFileSync(cppFile, 'int main() {\n   return 0;\n}\n');
        const cpp = await vscode.window.showTextDocument(await vscode.workspace.openTextDocument(cppFile), { preview: false });
        await waitFor('main.cpp 的 tabSize 变成 3', () => cpp.options.tabSize === 3, 5_000);
        assert.strictEqual(cpp.options.insertSpaces, true, '3 空格缩进的 C++ 仍用空格');
    });

    await test('缩进宽度：分屏、手动改动后仍是 3；改设置立即生效；设为 0 不接管', async () => {
        const editor = await openGoFile(workspace, 'void/tab2/main.go', 'package main\n\nfunc main() {\n\tprintln(1)\n}\n');
        await waitFor('tabSize 3', () => editor.options.tabSize === 3, 5_000);

        const split = await vscode.window.showTextDocument(editor.document, { viewColumn: vscode.ViewColumn.Beside, preview: false });
        await waitFor('分屏后的编辑器也是 3', () => split.options.tabSize === 3, 5_000);
        await vscode.commands.executeCommand('workbench.action.closeActiveEditor');

        const again = await vscode.window.showTextDocument(editor.document, { viewColumn: vscode.ViewColumn.One, preview: false });
        again.options = { tabSize: 8 };
        await waitFor('手动改成 8 后被设回 3', () => again.options.tabSize === 3, 5_000);

        const config = vscode.workspace.getConfiguration('gocph');
        try {
            await config.update('缩进宽度', 2, vscode.ConfigurationTarget.Global);
            await waitFor('改设置为 2 立即生效', () => again.options.tabSize === 2, 5_000);

            await config.update('缩进宽度', 0, vscode.ConfigurationTarget.Global);
            const free = await openGoFile(workspace, 'void/tab3/main.go', 'package main\n');
            await sleep(500);
            free.options = { tabSize: 8 };
            await sleep(500);
            assert.strictEqual(free.options.tabSize, 8, '设为 0 时不接管');
        } finally {
            await config.update('缩进宽度', undefined, vscode.ConfigurationTarget.Global);
        }
    });

    await test('缩进宽度：C++ 题目里插入 tt 模板，按 Tab 缩进是 3 个空格', async () => {
        const cppTemplates = JSON.parse(
            fs.readFileSync(path.join(extensionRoot, 'snippets', 'cpp', 'templates.json'), 'utf-8'),
        ) as Record<string, { body: string[] }>;
        const file = path.join(workspace, 'void', 'tabcpp', 'main.cpp');
        fs.mkdirSync(path.dirname(file), { recursive: true });
        fs.writeFileSync(file, '\n');
        const editor = await vscode.window.showTextDocument(await vscode.workspace.openTextDocument(file), { preview: false });
        await waitFor('tabSize 3', () => editor.options.tabSize === 3, 5_000);
        await editor.insertSnippet(new vscode.SnippetString(cppTemplates.tt.body.join('\n')), new vscode.Position(0, 0));
        assert.ok(editor.document.getText().includes('\n   dbg(_case);'), '模板里的缩进保持 3 空格');

        await vscode.commands.executeCommand('leaveSnippet');
        const line = editor.document.lineCount - 1;
        editor.selection = new vscode.Selection(line, 0, line, 0);
        await vscode.commands.executeCommand('tab');
        assert.strictEqual(editor.document.lineAt(line).text, '   ', '按 Tab 插入 3 个空格');
    });

    await test('插入 cp 模板后（仍在 snippet 会话里）输入 pln 能弹出片段并回车展开成 println', async () => {
        const cppTemplates = JSON.parse(
            fs.readFileSync(path.join(extensionRoot, 'snippets', 'cpp', 'templates.json'), 'utf-8'),
        ) as Record<string, { body: string[] }>;
        const file = path.join(workspace, 'void', 'snippetmode', 'main.cpp');
        fs.mkdirSync(path.dirname(file), { recursive: true });
        fs.writeFileSync(file, '// time: x\n\n\n');
        const document = await vscode.workspace.openTextDocument(file);
        const editor = await vscode.window.showTextDocument(document, { preview: false });
        const initial = '// time: x\n\n\n';

        // 第一次对 cpp 触发补全时 VS Code 要先加载片段文件，可能比平时慢；这里轮询等待并允许重试
        const tryOnce = async (): Promise<boolean> => {
            await vscode.commands.executeCommand('leaveSnippet');
            await editor.edit((b) => b.replace(new vscode.Range(0, 0, document.lineCount, 0), initial));
            editor.selection = new vscode.Selection(2, 0, 2, 0);
            await editor.insertSnippet(new vscode.SnippetString(cppTemplates.cp.body.join('\n')));
            await sleep(400);
            await vscode.commands.executeCommand('type', { text: 'pln' });
            for (let i = 0; i < 12; i++) {
                await sleep(300);
                await vscode.commands.executeCommand('acceptSelectedSuggestion');
                await sleep(150);
                if (document.getText().includes('println("{}", ans);')) {
                    return true;
                }
            }
            return false;
        };

        let ok = await tryOnce();
        for (let i = 0; i < 2 && !ok; i++) {
            ok = await tryOnce();
        }
        assert.ok(ok, '应展开成 println("{}", ans);');
    });

    /** 编译失败后仍能直接在编辑器里打字：type 命令只会送到真正有焦点的控件 */
    const compileFailureKeepsEditorFocus = async (rel: string): Promise<void> => {
        const file = path.join(workspace, rel, 'main.cpp');
        fs.mkdirSync(path.dirname(file), { recursive: true });
        fs.writeFileSync(file, '// time: x\n\nsyntax error here;\n');
        const document = await vscode.workspace.openTextDocument(file);
        const editor = await vscode.window.showTextDocument(document, { preview: false });
        editor.selection = new vscode.Selection(0, 0, 0, 0);
        await vscode.commands.executeCommand('type', { text: 'A' });
        await sleep(200);
        assert.ok(document.getText().includes('A'), '运行前焦点应在编辑器');
        // 第一次 Alt+1 只补建 main_test.cpp，第二次才真的编译（语法错误）
        await vscode.commands.executeCommand('gocph.runAllTests');
        await vscode.commands.executeCommand('gocph.runAllTests');
        editor.selection = new vscode.Selection(0, 0, 0, 0);
        await vscode.commands.executeCommand('type', { text: 'Z' });
        await sleep(200);
        assert.ok(document.getText().includes('Z'), '编译失败后焦点应仍在编辑器，能直接打字');
    };

    await test('编译失败不抢焦点：GoCPH 侧边栏从未打开过时也能直接在编辑器里打字', async () => {
        await compileFailureKeepsEditorFocus('void/focus-unresolved');
    });

    await test('编译失败不抢焦点：GoCPH 侧边栏已打开过时也能直接在编辑器里打字', async () => {
        await vscode.commands.executeCommand('gocph.judgeView.focus');
        await sleep(500);
        await compileFailureKeepsEditorFocus('void/focus-resolved');
    });

    if (failures.length > 0) {
        throw new Error(`${failures.length} 个集成测试失败: ${failures.join('; ')}`);
    }
    console.log('\n[suite] 全部通过');
}

async function waitFor2Ranges(
    uri: vscode.Uri,
    ready: (ranges: vscode.FoldingRange[]) => boolean,
): Promise<vscode.FoldingRange[]> {
    let ranges: vscode.FoldingRange[] = [];
    await waitFor(
        '折叠范围就绪',
        async () => {
            ranges = (await vscode.commands.executeCommand<vscode.FoldingRange[]>('vscode.executeFoldingRangeProvider', uri)) ?? [];
            return ready(ranges);
        },
        15_000,
    );
    return ranges;
}
