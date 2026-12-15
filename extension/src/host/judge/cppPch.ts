/**
 * C++ 预编译头：把 <bits/stdc++.h> + gocph-dbg.h 预先编译一次，之后每次编译直接加载，
 * g++ 上单次编译从约 4 秒降到约 1.5 秒。
 *
 * - 缓存键 = 编译器路径 + 编译器版本 + 编译参数 + 头文件内容，任何一项变了就换一份新的；
 * - 缓存放在插件的 globalStorage 里，只保留最近用过的几份；
 * - 预编译失败不影响评测：调用方退回到直接 -include dbg.h。
 *
 * 不依赖 vscode，方便单独测试。
 */
import { createHash } from 'crypto';
import * as fs from 'fs';
import * as path from 'path';
import { compile } from './compile';

export const PCH_HEADER = 'gocph-pch.h';
/** 最多保留几份预编译头（切换 sanitizer / 改参数时不用每次重建） */
const KEEP = 3;

export interface PchRequest {
    command: string;
    extraPath?: string;
    /** 预编译用的参数，见 cppFlags.cppPchFlags */
    flags: readonly string[];
    dbgHeader: string;
    fallbackIncludeDir: string;
    /** 缓存根目录 */
    cacheRoot: string;
    /** 真的要开始预编译时回调（用于在面板上提示） */
    onBuildStart?: () => void;
}

export type PchResult = { ok: true; header: string } | { ok: false; error: string };

const versions = new Map<string, Promise<string>>();
const building = new Map<string, Promise<PchResult>>();
const failed = new Map<string, string>();

/** 编译器版本只查一次 */
function compilerVersion(command: string, extraPath?: string): Promise<string> {
    let version = versions.get(command);
    if (!version) {
        version = compile({ command, args: ['--version'], extraPath }).then((r) => (r.ok ? r.stderr : ''));
        versions.set(command, version);
    }
    return version;
}

function readOrEmpty(file: string): string {
    try {
        return fs.readFileSync(file, 'utf-8');
    } catch {
        return '';
    }
}

/** 预编译头文件的内容：标准库全家桶 + dbg.h（绝对路径） */
export function pchHeaderText(dbgHeader: string): string {
    return [
        '// GoCPH 自动生成的预编译头，可以随时删除，下次编译会重新生成。',
        '#include <bits/stdc++.h>',
        `#include "${dbgHeader.replace(/\\/g, '/')}"`,
        '',
    ].join('\n');
}

/** 删除较旧的缓存，只留最近用过的几份 */
function prune(cacheRoot: string, keep: string): void {
    try {
        const dirs = fs
            .readdirSync(cacheRoot, { withFileTypes: true })
            .filter((d) => d.isDirectory() && d.name !== keep)
            .map((d) => ({ dir: path.join(cacheRoot, d.name), time: fs.statSync(path.join(cacheRoot, d.name)).mtimeMs }))
            .sort((a, b) => b.time - a.time);
        for (const { dir } of dirs.slice(KEEP - 1)) {
            fs.rmSync(dir, { recursive: true, force: true });
        }
    } catch {
        // 清理失败无所谓
    }
}

async function build(req: PchRequest, key: string, isClang: boolean): Promise<PchResult> {
    const dir = path.join(req.cacheRoot, key);
    const header = path.join(dir, PCH_HEADER);
    const output = `${header}${isClang ? '.pch' : '.gch'}`;
    if (fs.existsSync(output)) {
        fs.utimesSync(dir, new Date(), new Date());
        return { ok: true, header };
    }

    req.onBuildStart?.();
    fs.mkdirSync(dir, { recursive: true });
    fs.writeFileSync(header, pchHeaderText(req.dbgHeader));
    const temp = `${output}.${process.pid}.tmp`;
    const result = await compile({
        command: req.command,
        args: [...req.flags, '-x', 'c++-header', header, '-o', temp],
        extraPath: req.extraPath,
    });
    if (!result.ok) {
        fs.rmSync(temp, { force: true });
        return { ok: false, error: result.spawnError?.message ?? result.stderr };
    }
    fs.renameSync(temp, output);
    prune(req.cacheRoot, key);
    return { ok: true, header };
}

/**
 * 确保预编译头存在，返回要 -include 的头文件路径（编译器会自动找同名的 .gch / .pch）。
 * 同一份参数失败过就不再重试，直到插件重新加载。
 */
export async function ensurePch(req: PchRequest): Promise<PchResult> {
    const version = await compilerVersion(req.command, req.extraPath);
    const isClang = /clang/i.test(version);
    const key = createHash('sha256')
        .update([
            req.command,
            version,
            req.flags.join('\0'),
            pchHeaderText(req.dbgHeader),
            readOrEmpty(req.dbgHeader),
            readOrEmpty(path.join(req.fallbackIncludeDir, 'bits', 'stdc++.h')),
        ].join('\n\0\n'))
        .digest('hex')
        .slice(0, 16);

    const error = failed.get(key);
    if (error !== undefined) {
        return { ok: false, error };
    }
    let pending = building.get(key);
    if (!pending) {
        pending = build(req, key, isClang)
            .catch((err: unknown): PchResult => ({ ok: false, error: String(err) }))
            .then((r) => {
                building.delete(key);
                if (!r.ok) {
                    failed.set(key, r.error);
                }
                return r;
            });
        building.set(key, pending);
    }
    return pending;
}
