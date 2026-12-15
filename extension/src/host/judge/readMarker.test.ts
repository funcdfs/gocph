import { describe, expect, it } from 'vitest';
import { extractReadMarker, unreadHint } from './readMarker';

describe('extractReadMarker', () => {
    it('拿掉标记行，保留其他 stderr', () => {
        const r = extractReadMarker('L3: [n]={5}\ngocph read=3\n');
        expect(r).toEqual({ stderr: 'L3: [n]={5}\n', read: 3 });
    });

    it('Windows 换行也能识别', () => {
        expect(extractReadMarker('gocph read=12\r\n')).toEqual({ stderr: '', read: 12 });
    });

    it('没有标记时 read 为 null', () => {
        expect(extractReadMarker('panic: boom\n')).toEqual({ stderr: 'panic: boom\n', read: null });
    });

    it('行中间出现的同样文字不算标记', () => {
        expect(extractReadMarker('x gocph read=3\n').read).toBeNull();
    });
});

describe('unreadHint', () => {
    it('读完了不提醒', () => {
        expect(unreadHint('2\n1 2\n', 3)).toBeUndefined();
    });

    it('不知道读了多少时不提醒', () => {
        expect(unreadHint('1 2 3', null)).toBeUndefined();
    });

    it('没读完时列出剩下的数据项', () => {
        expect(unreadHint('3\n1 2 3\n', 2)).toBe('输入没有读完：共 4 个数据项，读了 2 个。没读到的：2 3');
    });

    it('剩下的太多时只列前 10 个', () => {
        const input = Array.from({ length: 20 }, (_, i) => i).join(' ');
        expect(unreadHint(input, 0)).toMatch(/没读到的：0 1 2 3 4 5 6 7 8 9 …$/);
    });
});
