import type { ChangeEvent, RefObject } from 'react';
import TextareaAutosize from 'react-textarea-autosize';
import { splitAnsiLines, type AnsiSpan } from '../ansi';
import type { DiffLine } from '../diff';

/** 带行号的多行文本框，输入 / 期望输出 / 观察区共用 */
export function Editor({
    value,
    onChange,
    readOnly = false,
    autoFocus = false,
    inputRef,
}: {
    value: string;
    onChange?: (event: ChangeEvent<HTMLTextAreaElement>) => void;
    readOnly?: boolean;
    autoFocus?: boolean;
    inputRef?: RefObject<HTMLTextAreaElement>;
}) {
    const lineCount = Math.max(value.split('\n').length, 1);
    return (
        <div className="editor-box">
            <div className="line-numbers">
                {Array.from({ length: lineCount }, (_, i) => (
                    <span key={i} className="ln">
                        {i + 1}
                    </span>
                ))}
            </div>
            <TextareaAutosize
                className="selectable editor-content"
                onChange={onChange}
                value={value}
                readOnly={readOnly}
                autoFocus={autoFocus}
                ref={inputRef}
            />
        </div>
    );
}

/** 失败用例的逐行对比视图 */
export function DiffView({ lines, type }: { lines: DiffLine[]; type: 'expected' | 'received' }) {
    return (
        <div className={`diff-box ${type}`}>
            {lines.map((line, i) => (
                <div key={i} className={`diff-line ${line.isMatch ? 'match' : 'mismatch'}`}>
                    <span className="ln">{i + 1}</span>
                    <span className="content selectable">{line.text || ' '}</span>
                </div>
            ))}
        </div>
    );
}

/** 只读、带行号、按 ANSI 颜色码上色的视图，用于标准错误；颜色跟随 VS Code 终端主题色 */
export function AnsiView({ text }: { text: string }) {
    const lines = splitAnsiLines(text);
    return (
        <div className="diff-box ansi-box">
            {lines.map((spans, i) => (
                <div key={i} className="diff-line">
                    <span className="ln">{i + 1}</span>
                    <span className="content selectable">
                        {spans.length === 0
                            ? ' '
                            : spans.map((span, j) => (
                                  <span key={j} className={ansiClass(span)}>
                                      {span.text}
                                  </span>
                              ))}
                    </span>
                </div>
            ))}
        </div>
    );
}

function ansiClass(span: AnsiSpan): string | undefined {
    const classes = [
        span.fg === null ? '' : `ansi-fg-${span.fg}`,
        span.bold ? 'ansi-bold' : '',
        span.dim ? 'ansi-dim' : '',
    ].filter(Boolean);
    return classes.length ? classes.join(' ') : undefined;
}
