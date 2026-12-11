/**
 * Go 模板在 main 结束时往标准错误写一行 `gocph read=N`，表示一共读了多少个值。
 * 这里把这行从 stderr 里拿掉，并和输入的数据项个数比较，没读完时给出提醒。
 * 与 tool/testutil 的 checkInputConsumed 口径一致。纯函数，不依赖 vscode。
 */

const MARKER_LINE = /^gocph read=(\d+)\r?\n?/gm;

/** 预览里最多列出多少个没读到的数据项 */
const PREVIEW_ITEMS = 10;

export interface ReadMarker {
    /** 去掉标记行之后的 stderr */
    stderr: string;
    /** 程序读了多少个值；程序没写标记（例如中途退出）时为 null */
    read: number | null;
}

export function extractReadMarker(stderr: string): ReadMarker {
    let read: number | null = null;
    const rest = stderr.replace(MARKER_LINE, (_, n: string) => {
        read = Number(n);
        return '';
    });
    return { stderr: rest, read };
}

/** 输入没读完时返回提醒文字，读完了或不知道读了多少时返回 undefined */
export function unreadHint(input: string, read: number | null): string | undefined {
    if (read === null) {
        return undefined;
    }
    const fields = input.split(/\s+/).filter(Boolean);
    if (read >= fields.length) {
        return undefined;
    }
    const rest = fields.slice(read);
    const preview = rest.slice(0, PREVIEW_ITEMS).join(' ') + (rest.length > PREVIEW_ITEMS ? ' …' : '');
    return `输入没有读完：共 ${fields.length} 个数据项，读了 ${read} 个。没读到的：${preview}`;
}
