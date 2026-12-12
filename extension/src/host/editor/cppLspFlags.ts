/**
 * 让 C++ 语言服务（clangd / 微软 C/C++ 扩展）也看到插件编译时自动带上的 dbg.h，
 * 代码里不写 #include 也不会被标成「未声明的标识符 dbg」。
 *
 * 纯函数：输入用户现有的设置值，输出合并后的新值。只增删插件自己加的条目（路径里带 gocph 的
 * dbg.h 与 cpp/include），用户自己写的参数原样保留；插件升级后旧版本的路径会被换成新的。
 */

export interface CppLspPaths {
    /** 插件自带的 gocph-dbg.h（绝对路径） */
    header: string;
    /** 插件自带的头文件目录（bits/stdc++.h、algo/dbg.h） */
    includeDir: string;
}

/** 本地编译固定带的宏，和 cppBuildArgs 保持一致 */
const LOCAL_DEFINE = 'LOCAL';
/** dbg.h 用到 concepts / format，语言服务默认的 C++17 不够 */
const STD_FLAG = '-std=c++2b';
const CPPTOOLS_STANDARD = 'c++23';
/** 微软 C/C++ 扩展的 includePath 没设置时等同于这一项，接管时要保留 */
const CPPTOOLS_DEFAULT_INCLUDE = '${workspaceFolder}/**';

/** 是不是插件（任意版本、任意安装位置）写进去的路径 */
export function isGocphPath(p: string): boolean {
    const normalized = p.replace(/\\/g, '/').toLowerCase();
    return (
        /\/gocph-dbg\.h$/.test(normalized) ||
        (normalized.includes('gocph') && /\/cpp\/include\/?$/.test(normalized))
    );
}

/** 去掉插件加过的 `-include <dbg.h>` / `-idirafter <cpp/include>` 两个一组的参数 */
function stripGocphFlags(flags: readonly string[]): string[] {
    const out: string[] = [];
    for (let i = 0; i < flags.length; i++) {
        const flag = flags[i];
        const next = flags[i + 1];
        if ((flag === '-include' || flag === '-idirafter') && next !== undefined && isGocphPath(next)) {
            i++;
            continue;
        }
        out.push(flag);
    }
    return out;
}

/**
 * clangd 的 fallbackFlags：没有 compile_commands.json / compile_flags.txt 的文件（刷题目录基本都是）用它。
 * enabled=false 时只做清理，把插件加过的条目拿掉。
 */
export function clangdFallbackFlags(existing: readonly string[], paths: CppLspPaths, enabled: boolean): string[] {
    const kept = stripGocphFlags(existing);
    if (!enabled) {
        return kept;
    }
    const extra: string[] = [];
    if (!kept.some((f) => f.startsWith('-std='))) {
        extra.push(STD_FLAG);
    }
    if (!kept.includes(`-D${LOCAL_DEFINE}`)) {
        extra.push(`-D${LOCAL_DEFINE}`);
    }
    return [...kept, ...extra, '-idirafter', paths.includeDir, '-include', paths.header];
}

export interface CppToolsSettings {
    forcedInclude?: readonly string[];
    includePath?: readonly string[];
    defines?: readonly string[];
    cppStandard?: string;
}

/** 微软 C/C++ 扩展的 C_Cpp.default.*：强制包含 dbg.h、加头文件目录和 LOCAL 宏，没设标准时补上 c++23 */
export function cppToolsSettings(existing: CppToolsSettings, paths: CppLspPaths, enabled: boolean): CppToolsSettings {
    const forcedInclude = (existing.forcedInclude ?? []).filter((p) => !isGocphPath(p));
    const includePath = existing.includePath?.filter((p) => !isGocphPath(p));
    if (!enabled) {
        return {
            ...existing,
            forcedInclude: forcedInclude.length > 0 ? forcedInclude : undefined,
            // 只剩默认那一项时等于插件接管前的「没设置」
            includePath:
                includePath && !(includePath.length === 1 && includePath[0] === CPPTOOLS_DEFAULT_INCLUDE)
                    ? includePath
                    : undefined,
        };
    }
    const defines = existing.defines ?? [];
    return {
        forcedInclude: [...forcedInclude, paths.header],
        includePath: [...(includePath ?? [CPPTOOLS_DEFAULT_INCLUDE]), paths.includeDir],
        defines: defines.includes(LOCAL_DEFINE) ? [...defines] : [...defines, LOCAL_DEFINE],
        cppStandard: existing.cppStandard ?? CPPTOOLS_STANDARD,
    };
}
