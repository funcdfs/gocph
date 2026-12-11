/**
 * C++ 片段库的源文件 → VS Code snippet JSON。
 *
 * 每个片段是 snippets/cpp-src/<分组路径>/<prefix>.cpp 里的一个文件，同一目录下的片段生成一个 JSON：
 *   snippets/cpp-src/data-structure/range/fenwick.cpp → snippets/cpp/data-structure/range.json
 *
 * 源文件格式：
 *   // prefix: fenwick
 *   // description: 一句话说清做什么 + 怎么用
 *   // scope: global            （global：放在函数外；local：放在函数里，测试里用 SNIPPET 标出位置）
 *   // requires: gcc            （可选：只有 g++ 能编译，例如 pb_ds；clang++ 上跳过测试）
 *   // ==== snippet ====
 *   ...片段正文，就是 VS Code snippet 语法（${1:a}、$0）...
 *   // ==== test ====
 *   ...测试：定义 void solve()，用 assert 检查结果；放在 cp 模板骨架后面编译运行...
 *
 * 用法：node src/snippets/cppSnippets.ts        重新生成 JSON 并登记到 package.json
 *       node src/snippets/cppSnippets.ts --check 只检查是否最新（不改文件）
 * 只用 Node 能直接运行的 TS 写法（没有 enum / 参数属性），不依赖 vscode。
 */
import * as fs from 'node:fs';
import * as path from 'node:path';

export interface CppSnippet {
    prefix: string;
    description: string;
    scope: 'global' | 'local';
    /** 只有 g++ 能编译（例如 pb_ds） */
    gccOnly: boolean;
    /** 片段正文（VS Code snippet 语法），按行 */
    body: string[];
    /** 测试代码，按行 */
    test: string[];
    /** 源文件，相对 cpp-src */
    source: string;
    /** 生成到哪个 JSON，相对 snippets/cpp，例如 data-structure/range.json */
    output: string;
}

export const SNIPPET_MARK = '// ==== snippet ====';
export const TEST_MARK = '// ==== test ====';
/** 测试里放局部片段的位置 */
export const SNIPPET_SLOT = /^(\s*)SNIPPET\s*$/;

/** 解析一个源文件；格式不对时抛出带文件名的错误 */
export function parseCppSnippet(text: string, source: string): CppSnippet {
    const lines = text.replace(/\r\n/g, '\n').replace(/\n+$/, '').split('\n');
    const fail = (msg: string): never => {
        throw new Error(`${source}: ${msg}`);
    };
    const header = (key: string): string => {
        const re = new RegExp(`^// ${key}:\\s*(.*)$`);
        const line = lines.find((l) => re.test(l));
        return line ? re.exec(line)![1]!.trim() : fail(`缺少 // ${key}:`);
    };
    const snippetAt = lines.indexOf(SNIPPET_MARK);
    const testAt = lines.indexOf(TEST_MARK);
    if (snippetAt < 0 || testAt < snippetAt) {
        fail(`需要依次写 ${SNIPPET_MARK} 和 ${TEST_MARK}`);
    }
    const scope = header('scope');
    if (scope !== 'global' && scope !== 'local') {
        fail('scope 只能是 global 或 local');
    }
    const trim = (part: string[]): string[] => {
        let a = 0;
        let b = part.length;
        while (a < b && part[a]!.trim() === '') a++;
        while (b > a && part[b - 1]!.trim() === '') b--;
        return part.slice(a, b);
    };
    const body = trim(lines.slice(snippetAt + 1, testAt));
    const test = trim(lines.slice(testAt + 1));
    if (body.length === 0) {
        fail('片段正文是空的');
    }
    if (scope === 'local' && !test.some((l) => SNIPPET_SLOT.test(l))) {
        fail('local 片段的测试里要有一行 SNIPPET，标出片段插入的位置');
    }
    const prefix = header('prefix');
    // Windows 文件名不分大小写：yes / YES 这种只差大小写的，写成 YES.upper.cpp
    const base = path.basename(source, '.cpp');
    if (base !== prefix && base !== `${prefix}.upper`) {
        fail(`文件名要和 prefix 一致（${prefix}.cpp，只差大小写时用 ${prefix}.upper.cpp）`);
    }
    const dir = path.dirname(source).replace(/\\/g, '/');
    return {
        prefix,
        description: header('description'),
        scope: scope as 'global' | 'local',
        gccOnly: lines.some((l) => /^\/\/ requires:\s*gcc\s*$/.test(l)),
        body,
        test,
        source: source.replace(/\\/g, '/'),
        output: `${dir}.json`,
    };
}

/** 读取 cpp-src 下的全部片段，按输出文件、prefix 排序 */
export function loadCppSnippets(srcRoot: string): CppSnippet[] {
    const result: CppSnippet[] = [];
    const walk = (dir: string): void => {
        for (const entry of fs.readdirSync(dir, { withFileTypes: true })) {
            const full = path.join(dir, entry.name);
            if (entry.isDirectory()) {
                walk(full);
            } else if (entry.name.endsWith('.cpp')) {
                const source = path.relative(srcRoot, full);
                if (path.dirname(source) === '.') {
                    throw new Error(`${source}: 片段要放在分组目录里`);
                }
                result.push(parseCppSnippet(fs.readFileSync(full, 'utf-8'), source));
            }
        }
    };
    walk(srcRoot);
    return result.sort((a, b) => a.output.localeCompare(b.output) || a.prefix.localeCompare(b.prefix));
}

/** 按输出文件分组，生成 JSON 文本（tab 缩进，与 Go 片段一致） */
export function renderCppSnippetFiles(snippets: readonly CppSnippet[]): Map<string, string> {
    const groups = new Map<string, Record<string, { prefix: string; body: string[]; description: string }>>();
    for (const s of snippets) {
        const group = groups.get(s.output) ?? {};
        if (group[s.prefix]) {
            throw new Error(`${s.source}: prefix ${s.prefix} 重复`);
        }
        group[s.prefix] = { prefix: s.prefix, body: s.body, description: s.description };
        groups.set(s.output, group);
    }
    const files = new Map<string, string>();
    for (const [output, group] of groups) {
        files.set(output, `${JSON.stringify(group, null, '\t')}\n`);
    }
    return files;
}

/**
 * 模拟 VS Code 插入片段：${1:默认值} 取默认值，$0 / $1 去掉，\\ \$ \} 转义还原。
 * 测试用它得到用户实际拿到的代码。
 */
export function expandSnippetBody(body: readonly string[]): string[] {
    return body.map((line) =>
        line
            .replace(/\$\{\d+:([^}]*)\}/g, '$1')
            .replace(/\$\{\d+\}|\$\d+/g, '')
            .replace(/(?<!\\)\$[A-Z_]+/g, '0')
            .replace(/\\([\\$}])/g, '$1'),
    );
}

/** 拼出测试程序：骨架 + （global 片段）+ 测试代码（local 片段替换掉 SNIPPET 那行） */
export function buildTestProgram(snippet: CppSnippet, skeleton: readonly string[]): string {
    const body = expandSnippetBody(snippet.body);
    const test =
        snippet.scope === 'global'
            ? snippet.test
            : snippet.test.flatMap((line) => {
                  const m = SNIPPET_SLOT.exec(line);
                  return m ? body.map((b) => (b ? m[1] + b : b)) : [line];
              });
    const global = snippet.scope === 'global' ? ['', ...body, ''] : [''];
    return [...skeleton, ...global, ...test, ''].join('\n');
}

interface Manifest {
    contributes: { snippets: { language: string; path: string }[] };
}

/** package.json 里 C++ 片段文件的登记：templates.json 在前，其余按文件名 */
export function registerCppSnippetFiles(manifest: Manifest, outputs: readonly string[]): Manifest {
    const others = manifest.contributes.snippets.filter(
        (s) => !(s.language === 'cpp' && s.path !== './snippets/cpp/templates.json'),
    );
    const cpp = [...outputs].sort().map((o) => ({ language: 'cpp', path: `./snippets/cpp/${o}` }));
    return { ...manifest, contributes: { ...manifest.contributes, snippets: [...others, ...cpp] } };
}

/** 命令行：生成或检查 */
function main(): void {
    const root = path.resolve(path.dirname(new URL(import.meta.url).pathname.replace(/^\/([A-Za-z]:)/, '$1')), '../..');
    const srcRoot = path.join(root, 'snippets/cpp-src');
    const outRoot = path.join(root, 'snippets/cpp');
    const check = process.argv.includes('--check');
    const files = renderCppSnippetFiles(loadCppSnippets(srcRoot));
    const stale: string[] = [];
    for (const [output, text] of files) {
        const file = path.join(outRoot, output);
        const old = fs.existsSync(file) ? fs.readFileSync(file, 'utf-8').replace(/\r\n/g, '\n') : '';
        if (old !== text) {
            stale.push(output);
            if (!check) {
                fs.mkdirSync(path.dirname(file), { recursive: true });
                fs.writeFileSync(file, text);
            }
        }
    }
    const manifestPath = path.join(root, 'package.json');
    const manifestText = fs.readFileSync(manifestPath, 'utf-8');
    const manifest = JSON.parse(manifestText) as Manifest;
    const next = registerCppSnippetFiles(manifest, [...files.keys()]);
    if (JSON.stringify(next.contributes.snippets) !== JSON.stringify(manifest.contributes.snippets)) {
        stale.push('package.json');
        if (!check) {
            fs.writeFileSync(manifestPath, `${JSON.stringify(next, null, 4)}\n`);
        }
    }
    if (check && stale.length > 0) {
        console.error(`C++ 片段 JSON 不是最新的：${stale.join(', ')}。请运行 npm run gen:cpp`);
        process.exit(1);
    }
    console.log(stale.length > 0 ? `已更新：${stale.join(', ')}` : 'C++ 片段已是最新');
}

if (process.argv[1] && path.resolve(process.argv[1]).endsWith(path.join('snippets', 'cppSnippets.ts'))) {
    main();
}
