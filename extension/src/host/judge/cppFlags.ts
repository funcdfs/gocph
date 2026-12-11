/**
 * C++ 的编译器与编译参数：各系统的默认值、sanitizer 预设、最终的命令行参数。
 * 纯函数，不依赖 vscode / fs，系统由参数传入，方便测试。
 *
 * 默认参数以 tourist 的参数为基础：标准改成 c++2b。dbg 由插件通过 -include 提供；另外固定加 -DLOCAL，兼容旧模板的 #ifdef LOCAL。
 */

export type Platform = 'win32' | 'linux' | 'darwin' | string;

/** g++ 通用：严格警告 + 标准库调试检查（越界等直接报错）+ 只显示第一个错误 */
const GCC_FLAGS: readonly string[] = [
    '-std=c++2b',
    '-O2',
    '-Wall',
    '-Wextra',
    '-pedantic',
    '-Wshadow',
    '-Wformat=2',
    '-Wfloat-equal',
    '-Wconversion',
    '-Wlogical-op',
    '-Wshift-overflow=2',
    '-Wduplicated-cond',
    '-Wcast-qual',
    '-Wcast-align',
    '-D_GLIBCXX_DEBUG',
    '-fmax-errors=1',
];

/** Mac 的 clang++ 用 libc++：没有 -Wlogical-op / -Wduplicated-cond，调试检查换成 libc++ 的 hardening */
const CLANG_FLAGS: readonly string[] = [
    '-std=c++2b',
    '-O2',
    '-Wall',
    '-Wextra',
    '-pedantic',
    '-Wshadow',
    '-Wformat=2',
    '-Wfloat-equal',
    '-Wconversion',
    // clang 的 -Wconversion 连带 -Wsign-conversion，vector<int> a(n) 这种写法都会报，和 g++ 对齐关掉它
    '-Wno-sign-conversion',
    '-Wshift-overflow',
    '-Wcast-qual',
    '-Wcast-align',
    '-D_LIBCPP_HARDENING_MODE=_LIBCPP_HARDENING_MODE_DEBUG',
    '-ferror-limit=1',
];

/** 512MB 栈，深递归不爆栈；Linux 没有链接参数，改为运行前 ulimit -s unlimited */
const WINDOWS_STACK = '-Wl,--stack=536870912';
const MAC_STACK = '-Wl,-stack_size,0x20000000';

export const SANITIZER_FLAGS: readonly string[] = ['-fsanitize=address,undefined', '-fno-sanitize-recover'];

export function cppDefaultCompiler(platform: Platform): string {
    return platform === 'darwin' ? 'clang++' : 'g++';
}

/**
 * 当前系统的默认编译参数。
 * Windows 额外加 -static：程序不依赖 MinGW 的 DLL，编译器不在 PATH 里时也能直接运行。
 */
export function cppDefaultFlags(platform: Platform): string[] {
    if (platform === 'win32') {
        return [...GCC_FLAGS, '-static', WINDOWS_STACK];
    }
    if (platform === 'darwin') {
        return [...CLANG_FLAGS, MAC_STACK];
    }
    return [...GCC_FLAGS];
}

/** sanitizer 只在 Linux / Mac 可用（MinGW 不支持） */
export function sanitizerSupported(platform: Platform): boolean {
    return platform !== 'win32';
}

export interface CppBuildOptions {
    platform: Platform;
    /** 用户填写的编译参数；为空表示用当前系统的默认值 */
    userFlags: readonly string[];
    sanitize: boolean;
    /** 通过 -include 自动包含的头文件：预编译头可用时是预编译头，否则是插件自带的 dbg.h */
    includeHeader: string;
    /** 插件自带的头文件目录（bits/stdc++.h），用 -idirafter 放在系统目录之后：g++ 自带的优先，clang++ 没有时才用它 */
    fallbackIncludeDir: string;
    srcPath: string;
    binPath: string;
}

/** g++ / clang++ 的完整参数：编译参数在前，插件自动添加的选项其次，最后是源文件和输出 */
export function cppBuildArgs(o: CppBuildOptions): string[] {
    let flags = o.userFlags.length > 0 ? [...o.userFlags] : cppDefaultFlags(o.platform);
    if (o.sanitize && sanitizerSupported(o.platform)) {
        // ASan 自己管理栈，Mac 上和自定义栈大小一起用不稳定
        flags = flags.filter((f) => f !== MAC_STACK);
        flags.push(...SANITIZER_FLAGS);
    }
    // -DLOCAL：兼容旧模板的 #ifdef LOCAL #include <algo/dbg.h>（插件目录里有同名文件转到 gocph-dbg.h）
    return [...flags, '-DLOCAL', '-idirafter', o.fallbackIncludeDir, '-include', o.includeHeader, o.srcPath, '-o', o.binPath];
}

/** 只在链接阶段起作用的参数，预编译头文件时不能带（否则会去链接） */
function isLinkOnlyFlag(flag: string): boolean {
    return (
        flag.startsWith('-Wl,') ||
        flag.startsWith('-static') ||
        /^-[lL]/.test(flag) ||
        flag === '-s' ||
        flag === '-pie' ||
        flag === '-no-pie'
    );
}

/**
 * 预编译头用的参数：取正式编译参数里 -include 之前的部分（宏、优化级别、标准、sanitizer 必须一致，
 * 否则预编译头不会被采用），去掉只在链接时用的参数。
 */
export function cppPchFlags(buildArgs: readonly string[]): string[] {
    const end = buildArgs.indexOf('-include');
    return buildArgs.slice(0, end < 0 ? buildArgs.length : end).filter((f) => !isLinkOnlyFlag(f));
}

/** 按空格切分用户填写的参数，忽略多余空格 */
export function splitFlags(text: string): string[] {
    return text.split(/\s+/).filter(Boolean);
}
