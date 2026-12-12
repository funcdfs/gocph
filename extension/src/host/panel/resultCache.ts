/**
 * 按题目缓存运行结果（含 stderr 里的 dbg 输出），让面板切走再切回、在题目之间来回切时结果不丢。
 * 纯逻辑，不依赖 vscode；JudgePanel 在发每条消息前过一遍 track。
 */
import type { RunResult } from '../../shared/problem';
import type { HostMessage } from '../../shared/protocol';

/** 最多缓存几道题的运行结果 */
const MAX_CACHED_PROBLEMS = 20;

export class ResultCache {
    /** srcPath → 用例 id → 结果；Map 的插入顺序就是最近更新顺序 */
    private readonly results = new Map<string, Record<number, RunResult>>();

    constructor(private readonly limit = MAX_CACHED_PROBLEMS) {}

    /** 记下运行结果、编译开始时清空该题旧结果；new-problem 补上该题已有的结果。返回要真正发出的消息 */
    track(message: HostMessage): HostMessage {
        switch (message.command) {
            case 'compiling-start':
                this.results.delete(message.srcPath);
                return message;
            case 'run-single-result': {
                const prev = this.results.get(message.srcPath) ?? {};
                this.results.delete(message.srcPath);
                this.results.set(message.srcPath, { ...prev, [message.result.id]: message.result });
                if (this.results.size > this.limit) {
                    this.results.delete(this.results.keys().next().value!);
                }
                return message;
            }
            case 'new-problem': {
                const cached = message.problem && this.results.get(message.problem.srcPath);
                return cached ? { ...message, results: cached } : message;
            }
            default:
                return message;
        }
    }
}
