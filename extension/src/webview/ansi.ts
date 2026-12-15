/**
 * 解析标准错误里的 ANSI 颜色码（SGR），供面板按 VS Code 主题上色。
 * 只认 16 色前景、粗体、变暗；256 色 / 真彩色和背景色忽略，其他控制序列直接去掉。
 */

export interface AnsiSpan {
    text: string;
    /** 0–15 对应 VS Code 的 terminal.ansi* 主题色；null 表示默认文字色 */
    fg: number | null;
    bold: boolean;
    dim: boolean;
}

interface Style {
    fg: number | null;
    bold: boolean;
    dim: boolean;
}

const DEFAULT_STYLE: Style = { fg: null, bold: false, dim: false };

/** 所有 CSI 序列（ESC [ 参数 结尾字母），以及落单的 ESC */
// eslint-disable-next-line no-control-regex -- 匹配 ESC 控制字符正是这里的目的
const ESCAPE = /\x1b\[([0-9;]*)([A-Za-z])|\x1b/g;

function applySgr(style: Style, params: string): Style {
    const codes = params === '' ? [0] : params.split(';').map((p) => Number(p || 0));
    const next = { ...style };
    for (let i = 0; i < codes.length; i++) {
        const code = codes[i];
        if (code === 0) {
            Object.assign(next, DEFAULT_STYLE);
        } else if (code === 1) {
            next.bold = true;
        } else if (code === 2) {
            next.dim = true;
        } else if (code === 22) {
            next.bold = false;
            next.dim = false;
        } else if (code >= 30 && code <= 37) {
            next.fg = code - 30;
        } else if (code >= 90 && code <= 97) {
            next.fg = code - 90 + 8;
        } else if (code === 39) {
            next.fg = null;
        } else if (code === 38 || code === 48) {
            // 38;5;n / 38;2;r;g;b（48 为背景色）：16 色以内的 38;5;n 照常上色，其余跳过参数
            const kind = codes[i + 1];
            if (kind === 5) {
                const n = codes[i + 2];
                if (code === 38 && n < 16) {
                    next.fg = n;
                }
                i += 2;
            } else if (kind === 2) {
                i += 4;
            }
        }
    }
    return next;
}

export function parseAnsi(text: string): AnsiSpan[] {
    const spans: AnsiSpan[] = [];
    let style = DEFAULT_STYLE;
    let last = 0;

    const push = (chunk: string): void => {
        if (!chunk) {
            return;
        }
        const prev = spans[spans.length - 1];
        if (prev && prev.fg === style.fg && prev.bold === style.bold && prev.dim === style.dim) {
            prev.text += chunk;
        } else {
            spans.push({ text: chunk, ...style });
        }
    };

    for (const match of text.matchAll(ESCAPE)) {
        push(text.slice(last, match.index));
        last = match.index + match[0].length;
        if (match[2] === 'm') {
            style = applySgr(style, match[1]);
        }
    }
    push(text.slice(last));
    return spans;
}

export function stripAnsi(text: string): string {
    return text.replace(ESCAPE, '');
}

/** 按换行拆成多行，每行各自一组 span，供带行号的视图使用 */
export function splitAnsiLines(text: string): AnsiSpan[][] {
    const lines: AnsiSpan[][] = [[]];
    for (const span of parseAnsi(text.replace(/\r\n/g, '\n'))) {
        span.text.split('\n').forEach((part, i) => {
            if (i > 0) {
                lines.push([]);
            }
            if (part) {
                lines[lines.length - 1].push({ ...span, text: part });
            }
        });
    }
    if (lines.length > 1 && lines[lines.length - 1].length === 0) {
        lines.pop();
    }
    return lines;
}
