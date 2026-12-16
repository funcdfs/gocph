/**
 * Alt+3：把调试代码整体注释 / 取消注释。纯函数，不依赖 vscode，供 commands.ts 和单元测试使用。
 *
 * 调试代码包括：
 * - 调用行：去掉缩进后以 `dbg(` 开头的整行；C++ 另外包括 `eprint(`、`eprintln(`。
 *   和其他代码写在同一行的、跨多行的调用不处理。
 * - Go 的 dbg 函数本身：从 `func dbg(` 到其后第一个只有 `}` 的行，整段一起切换。
 *
 * 规则：只要还有一处没注释，就全部注释；已经全部注释，就全部取消注释。
 * 注释统一写成 `// `，取消时只认这种写法。
 */

export type DebugLanguage = 'go' | 'cpp';

export type ToggleAction = 'commented' | 'uncommented' | 'none';

export interface ToggleResult {
    /** 切换后的全部行；action 为 none 时与输入相同 */
    lines: string[];
    action: ToggleAction;
    /** 被切换的调用行数，不含 dbg 函数本身 */
    calls: number;
    /** 是否连带切换了 Go 的 dbg 函数 */
    block: boolean;
}

const CALL_NAMES: Record<DebugLanguage, readonly string[]> = {
    go: ['dbg'],
    cpp: ['dbg', 'eprint', 'eprintln'],
};

const BLOCK_START = /^func dbg\(/;
const BLOCK_END = /^}\s*$/;
const COMMENTED_BLOCK_START = /^\/\/ func dbg\(/;
const COMMENTED_BLOCK_END = /^\/\/ }\s*$/;

interface Block {
    start: number;
    end: number;
    commented: boolean;
}

/** Go 的 dbg 函数所在的行范围（含首尾）；找不到返回 undefined */
export function findDbgBlock(lines: readonly string[]): Block | undefined {
    for (let i = 0; i < lines.length; i++) {
        const commented = COMMENTED_BLOCK_START.test(lines[i]);
        if (!commented && !BLOCK_START.test(lines[i])) {
            continue;
        }
        const endPattern = commented ? COMMENTED_BLOCK_END : BLOCK_END;
        for (let j = i + 1; j < lines.length; j++) {
            if (endPattern.test(lines[j])) {
                return { start: i, end: j, commented };
            }
        }
        return undefined;
    }
    return undefined;
}

function callPatterns(language: DebugLanguage): { live: RegExp; commented: RegExp } {
    const names = CALL_NAMES[language].join('|');
    return {
        live: new RegExp(`^(\\s*)((?:${names})\\()`),
        commented: new RegExp(`^(\\s*)// ((?:${names})\\()`),
    };
}

const commentBlockLine = (line: string): string => (line === '' ? '//' : `// ${line}`);
const uncommentBlockLine = (line: string): string => (line === '//' ? '' : line.replace(/^\/\/ ?/, ''));

export function toggleDebugLines(input: readonly string[], language: DebugLanguage): ToggleResult {
    const lines = [...input];
    const block = language === 'go' ? findDbgBlock(lines) : undefined;
    const inBlock = (i: number): boolean => block !== undefined && i >= block.start && i <= block.end;

    const { live, commented } = callPatterns(language);
    const liveCalls: number[] = [];
    const commentedCalls: number[] = [];
    lines.forEach((line, i) => {
        if (inBlock(i)) {
            return;
        }
        if (live.test(line)) {
            liveCalls.push(i);
        } else if (commented.test(line)) {
            commentedCalls.push(i);
        }
    });

    const anyLive = liveCalls.length > 0 || (block !== undefined && !block.commented);
    const anyCommented = commentedCalls.length > 0 || (block !== undefined && block.commented);

    if (anyLive) {
        for (const i of liveCalls) {
            lines[i] = lines[i].replace(live, '$1// $2');
        }
        const toggleBlock = block !== undefined && !block.commented;
        if (toggleBlock) {
            for (let i = block.start; i <= block.end; i++) {
                lines[i] = commentBlockLine(lines[i]);
            }
        }
        return { lines, action: 'commented', calls: liveCalls.length, block: toggleBlock };
    }

    if (anyCommented) {
        for (const i of commentedCalls) {
            lines[i] = lines[i].replace(commented, '$1$2');
        }
        const toggleBlock = block !== undefined && block.commented;
        if (toggleBlock) {
            for (let i = block.start; i <= block.end; i++) {
                lines[i] = uncommentBlockLine(lines[i]);
            }
        }
        return { lines, action: 'uncommented', calls: commentedCalls.length, block: toggleBlock };
    }

    return { lines, action: 'none', calls: 0, block: false };
}

/**
 * 只注释、不取消注释：全部用例通过后自动收尾用。
 * 已经全部注释（或没有调试代码）时返回 action 为 none，原样不动。
 */
export function commentDebugLines(input: readonly string[], language: DebugLanguage): ToggleResult {
    const result = toggleDebugLines(input, language);
    return result.action === 'commented' ? result : { lines: [...input], action: 'none', calls: 0, block: false };
}

/**
 * 复制给评测机用的文本：把调试代码注释掉（已经注释的不动），不改源文件，
 * 并保留原文的换行风格（\r\n 或 \n）。
 */
export function commentDebugText(text: string, language: DebugLanguage): string {
    const eol = text.includes('\r\n') ? '\r\n' : '\n';
    const lines = text.split(/\r?\n/);
    return commentDebugLines(lines, language).lines.join(eol);
}
