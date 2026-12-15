/**
 * Go / C++ 用例文件共用的部分：头部注释（Contest / URL）与文件末尾的白板块注释。
 * 纯函数，不依赖 vscode。
 */

export interface TestFileHeader {
    name: string;
    group: string;
    url: string;
}

/** 头部注释格式为 "Contest: {group} - {name}"，按最后一个 " - " 拆分 */
export function parseHeader(content: string): TestFileHeader {
    const header = content.match(/\/\/ Contest: (.+)/)?.[1]?.trim() ?? '';
    const url = content.match(/\/\/ URL: (.+)/)?.[1]?.trim() ?? '';
    const sep = header.lastIndexOf(' - ');
    return {
        name: sep >= 0 ? header.slice(sep + 3).trim() : header,
        group: sep >= 0 ? header.slice(0, sep).trim() : header,
        url,
    };
}

/** 文件末尾块注释 /* ... *\/ 的起止下标；末尾没有块注释时返回 undefined */
export function trailingBlockComment(content: string): { start: number; end: number } | undefined {
    const end = content.lastIndexOf('*/');
    if (end < 0 || content.slice(end + 2).trim() !== '') {
        return undefined;
    }
    const start = content.lastIndexOf('/*', end);
    return start < 0 ? undefined : { start, end };
}

export function parseWhiteboard(content: string): string {
    const block = trailingBlockComment(content);
    return block ? content.slice(block.start + 2, block.end).trim() : '';
}

/** 文件末尾的白板块注释；内容为空时保留一个空块，方便之后直接写 */
export function renderWhiteboard(text: string): string {
    const body = text.trim();
    return body ? `/*\n\n${body}\n\n*/\n` : '/*\n\n*/\n';
}

/** 去掉白板之后的正文（去掉末尾空白），再接上新的白板 */
export function replaceWhiteboard(content: string, whiteboard: string): string {
    const block = trailingBlockComment(content);
    const head = (block ? content.slice(0, block.start) : content).trimEnd();
    return `${head}\n\n${renderWhiteboard(whiteboard)}`;
}

/** 去掉开头的首个换行，保证以换行结尾 */
export function normalizeCase(raw: string): string {
    const body = raw.replace(/^\r?\n/, '');
    return body.endsWith('\n') ? body : `${body}\n`;
}

export const withTrailingNewline = (s: string): string => (s.endsWith('\n') ? s : `${s}\n`);
