import { describe, expect, it } from 'vitest';
import { isHttpUrl } from './problem';

describe('isHttpUrl', () => {
    it('接受 http / https 链接，大小写与首尾空格不敏感', () => {
        expect(isHttpUrl('https://codeforces.com/contest/1857/problem/C')).toBe(true);
        expect(isHttpUrl('http://example.com')).toBe(true);
        expect(isHttpUrl('  HTTPS://example.com  ')).toBe(true);
    });

    it('拒绝本地路径、其他协议与空串', () => {
        expect(isHttpUrl('')).toBe(false);
        expect(isHttpUrl('E:\\code\\cf\\1857\\main.go')).toBe(false);
        expect(isHttpUrl('/home/user/main.go')).toBe(false);
        expect(isHttpUrl('file:///tmp/main.go')).toBe(false);
        expect(isHttpUrl('javascript:alert(1)')).toBe(false);
    });
});
