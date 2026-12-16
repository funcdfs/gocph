import * as vscode from 'vscode';
import type { Language } from '../shared/language';

/** 键名与 package.json 的 contributes.configuration 保持一致 */
type SettingKey =
    | '接题语言'
    | 'C++编译器'
    | 'C++编译参数'
    | 'C++预设'
    | '配置C++语言服务'
    | 'C++格式化命令'
    | 'Go运行方式'
    | 'Go编译参数'
    | 'Go命令'
    | '超时时间'
    | '忽略标准错误'
    | '编译成功时隐藏警告'
    | '全部通过后注释dbg'
    | '开启自动保存'
    | '缩进宽度'
    | '自动显示结果面板'
    | '自动折叠骨架'
    | 'Companion端口';

function read<T>(key: SettingKey, fallback: T): T {
    const value = vscode.workspace.getConfiguration('gocph').get<T>(key);
    return value === undefined || value === null ? fallback : value;
}

/** 「Go运行方式」下拉框的每个选项对应的 go build 参数；「自定义」读 Go编译参数 */
export const GO_BUILD_MODES: Readonly<Record<string, readonly string[]>> = {
    标准编译: [],
    关闭优化和内联: ['-gcflags', 'all=-N -l'],
    开启竞态检测: ['-race'],
    去掉调试信息: ['-ldflags', '-s -w'],
};

/** 用户设置的类型化读取；每次调用都读最新值，不做缓存 */
export const settings = {
    timeoutMs: (): number => {
        const value = read<number>('超时时间', 10000);
        return value > 0 ? value : 10000;
    },
    hideStderrWhenCompiledOk: (): boolean => read('编译成功时隐藏警告', true),
    ignoreStderr: (): boolean => read('忽略标准错误', true),
    goArgs: (): string[] => {
        const mode = read('Go运行方式', '标准编译');
        const preset = GO_BUILD_MODES[mode];
        return preset ? [...preset] : read('Go编译参数', '').split(' ').filter(Boolean);
    },
    goCommand: (): string => read('Go命令', 'go').trim() || 'go',
    /** 浏览器接题、新建 void 时生成哪种语言的文件 */
    newProblemLanguage: (): Language => (read<string>('接题语言', 'Go') === 'C++' ? 'cpp' : 'go'),
    /** 空字符串表示按系统自动选择 */
    cppCompiler: (): string => read('C++编译器', ''),
    /** 空字符串表示用当前系统的默认参数 */
    cppFlags: (): string => read('C++编译参数', ''),
    cppSanitize: (): boolean => read<string>('C++预设', '标准') === '加 sanitizer',
    /** 把 dbg.h 告诉 clangd / C/C++ 扩展，免得 dbg 被标红 */
    configureCppLsp: (): boolean => read('配置C++语言服务', true),
    /** 空字符串表示自动查找 clang-format */
    clangFormatCommand: (): string => read('C++格式化命令', ''),
    /** 全部运行且都通过后，自动把 dbg 调用注释掉 */
    commentDbgWhenAllPass: (): boolean => read('全部通过后注释dbg', true),
    /** 把 VS Code 的 files.autoSave 保持在打开状态 */
    forceAutoSave: (): boolean => read('开启自动保存', true),
    /** 题目文件的 tabSize / indentSize；0 表示不接管 */
    tabSize: (): number => {
        const value = read<number>('缩进宽度', 3);
        return Number.isInteger(value) && value >= 0 ? value : 3;
    },
    autoShowPanel: (): boolean => read('自动显示结果面板', true),
    companionPort: (): number => read('Companion端口', 27121),
    autoFold: (): boolean => read('自动折叠骨架', true),
};
