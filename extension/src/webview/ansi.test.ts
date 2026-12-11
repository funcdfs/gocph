import { describe, expect, it } from 'vitest';
import { parseAnsi, splitAnsiLines, stripAnsi } from './ansi';

describe('parseAnsi', () => {
    it('没有颜色码时整段是默认样式', () => {
        expect(parseAnsi('hello')).toEqual([{ text: 'hello', fg: null, bold: false, dim: false }]);
    });

    it('识别 dbg 的输出', () => {
        const spans = parseAnsi('\x1b[90mL3:\x1b[0m \x1b[36m[n]\x1b[0m=\x1b[33m{5}\x1b[0m');
        expect(spans.map((s) => [s.text, s.fg])).toEqual([
            ['L3:', 8],
            [' ', null],
            ['[n]', 6],
            ['=', null],
            ['{5}', 3],
        ]);
    });

    it('粗体、变暗和 22 复位', () => {
        const spans = parseAnsi('\x1b[1;31ma\x1b[22mb\x1b[2mc');
        expect(spans).toEqual([
            { text: 'a', fg: 1, bold: true, dim: false },
            { text: 'b', fg: 1, bold: false, dim: false },
            { text: 'c', fg: 1, bold: false, dim: true },
        ]);
    });

    it('256 色里 16 色以内的照常上色，真彩色和背景色忽略', () => {
        expect(parseAnsi('\x1b[38;5;12ma')[0].fg).toBe(12);
        expect(parseAnsi('\x1b[38;5;200ma')[0].fg).toBeNull();
        expect(parseAnsi('\x1b[38;2;180;150;200;32ma')[0].fg).toBe(2);
        expect(parseAnsi('\x1b[48;5;1;34ma')[0].fg).toBe(4);
    });

    it('其他控制序列和落单的 ESC 直接去掉', () => {
        expect(parseAnsi('a\x1b[2Kb\x1bc').map((s) => s.text).join('')).toBe('abc');
    });

    it('ESC[m 等同于复位', () => {
        expect(parseAnsi('\x1b[31ma\x1b[mb')[1].fg).toBeNull();
    });
});

describe('stripAnsi', () => {
    it('去掉所有控制序列', () => {
        expect(stripAnsi('\x1b[31mred\x1b[0m plain')).toBe('red plain');
    });
});

describe('splitAnsiLines', () => {
    it('颜色可以跨行延续，末尾换行不产生空行', () => {
        const lines = splitAnsiLines('\x1b[31ma\nb\x1b[0m\nc\n');
        expect(lines.map((l) => l.map((s) => [s.text, s.fg]))).toEqual([[['a', 1]], [['b', 1]], [['c', null]]]);
    });

    it('中间的空行保留', () => {
        expect(splitAnsiLines('a\n\nb')).toHaveLength(3);
    });
});
