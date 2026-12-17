import * as fs from 'fs';
import * as os from 'os';
import * as path from 'path';
import { afterAll, describe, expect, it } from 'vitest';
import { buildSignature, type CompileCommand } from './compile';

const tmp = fs.mkdtempSync(path.join(os.tmpdir(), 'gocph-sig-'));
afterAll(() => fs.rmSync(tmp, { recursive: true, force: true }));

const src = path.join(tmp, 'main.cpp');
fs.writeFileSync(src, 'int main() {}\n');
const cmd: CompileCommand = { command: 'g++', args: ['-std=c++2b', src, '-o', 'main.exe'] };

describe('buildSignature - 编译缓存键', () => {
    it('命令和源码都没变时签名相同', () => {
        expect(buildSignature(cmd, src)).toBe(buildSignature({ ...cmd, args: [...cmd.args] }, src));
    });

    it('源码内容变了签名就变', () => {
        const before = buildSignature(cmd, src);
        fs.writeFileSync(src, 'int main() { return 1; }\n');
        const after = buildSignature(cmd, src);
        fs.writeFileSync(src, 'int main() {}\n');
        expect(after).not.toBe(before);
    });

    it('编译参数、编译器、额外 PATH 变了签名就变', () => {
        const base = buildSignature(cmd, src);
        expect(buildSignature({ ...cmd, args: ['-O2', ...cmd.args] }, src)).not.toBe(base);
        expect(buildSignature({ ...cmd, command: 'clang++' }, src)).not.toBe(base);
        expect(buildSignature({ ...cmd, extraPath: '/opt/bin' }, src)).not.toBe(base);
    });
});
