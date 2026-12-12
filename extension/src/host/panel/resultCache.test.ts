import { describe, expect, it } from 'vitest';
import type { Problem, RunResult } from '../../shared/problem';
import type { HostMessage } from '../../shared/protocol';
import { ResultCache } from './resultCache';

const problem = (srcPath: string): Problem => ({ name: '', group: '', url: '', srcPath, tests: [], whiteboard: '' });
const result = (id: number, stderr = ''): RunResult => ({
    id,
    pass: true,
    stdout: '',
    stderr,
    code: 0,
    signal: null,
    time: 1,
    timeOut: false,
});
const newProblem = (srcPath: string): HostMessage => ({ command: 'new-problem', problem: problem(srcPath), fileStatus: 'valid' });
const runResult = (srcPath: string, r: RunResult): HostMessage => ({ command: 'run-single-result', srcPath, result: r });
const resultsOf = (message: HostMessage) => (message.command === 'new-problem' ? message.results : undefined);

describe('ResultCache', () => {
    it('面板重新拿题目时带上这道题已有的结果（含 dbg 输出）', () => {
        const cache = new ResultCache();
        cache.track(runResult('/a/main.cpp', result(1, 'L3: [n]=5')));
        cache.track(runResult('/a/main.cpp', result(2)));
        expect(resultsOf(cache.track(newProblem('/a/main.cpp')))).toEqual({ 1: result(1, 'L3: [n]=5'), 2: result(2) });
    });

    it('别的题、没跑过的题不带结果', () => {
        const cache = new ResultCache();
        cache.track(runResult('/a/main.cpp', result(1)));
        expect(resultsOf(cache.track(newProblem('/b/main.cpp')))).toBeUndefined();
        expect(resultsOf(cache.track({ command: 'new-problem', problem: undefined, fileStatus: 'no-file' }))).toBeUndefined();
    });

    it('该题重新编译时清掉旧结果，别的题不受影响', () => {
        const cache = new ResultCache();
        cache.track(runResult('/a/main.cpp', result(1)));
        cache.track(runResult('/b/main.go', result(1)));
        cache.track({ command: 'compiling-start', srcPath: '/a/main.cpp' });
        expect(resultsOf(cache.track(newProblem('/a/main.cpp')))).toBeUndefined();
        expect(resultsOf(cache.track(newProblem('/b/main.go')))).toEqual({ 1: result(1) });
    });

    it('超过上限时丢掉最久没更新的那道题', () => {
        const cache = new ResultCache(2);
        cache.track(runResult('/a', result(1)));
        cache.track(runResult('/b', result(1)));
        cache.track(runResult('/a', result(2)));
        cache.track(runResult('/c', result(1)));
        expect(resultsOf(cache.track(newProblem('/b')))).toBeUndefined();
        expect(resultsOf(cache.track(newProblem('/a')))).toEqual({ 1: result(1), 2: result(2) });
    });
});
