// the cursor functions below follow Node's lib/internal/readline/callbacks.js, the Readline class of node:readline/promises
// lib/internal/readline/promises.js, its question lib/readline/promises.js (nodejs/node), whose notice follows (LICENSE.md, "Node.js").
/*
 * Copyright Joyent, Inc. and other Node contributors.
 *
 * Permission is hereby granted, free of charge, to any person obtaining a
 * copy of this software and associated documentation files (the
 * "Software"), to deal in the Software without restriction, including
 * without limitation the rights to use, copy, modify, merge, publish,
 * distribute, sublicense, and/or sell copies of the Software, and to permit
 * persons to whom the Software is furnished to do so, subject to the
 * following conditions:
 *
 * The above copyright notice and this permission notice shall be included
 * in all copies or substantial portions of the Software.
 *
 * THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS
 * OR IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF
 * MERCHANTABILITY, FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN
 * NO EVENT SHALL THE AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM,
 * DAMAGES OR OTHER LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR
 * OTHERWISE, ARISING FROM, OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE
 * USE OR OTHER DEALINGS IN THE SOFTWARE.
 */
// node:readline (doc/js/SPEC.md §17.4's JS11.4; readline.md): an Interface over a readable input, line by line (the lines of
// the input split on \n, \r and \r\n, the last one unterminated), question, prompt, pause, resume, write, close, the async
// iterator, and the cursor functions (clearLine, clearScreenDown, cursorTo, moveCursor) as the ANSI sequences Node writes.
// The terminal's line editor (keys, history, completion) is not part of it: a terminal Interface reads lines as a plain one
// does. The Interface is Arbace's own, from the documentation.
import { EventEmitter } from "node:events";
import { StringDecoder } from "node:string_decoder";
import { argType, nodeError, validateFunction, validateString, AbortError } from "arbace:layer/internal/errors";

const kQuestion = Symbol("kQuestion");

function invalidThis(): any {
  return nodeError(TypeError, "ERR_USE_AFTER_CLOSE", "readline was closed");
}

// the sequences of Node's lib/internal/readline/callbacks (writes to a stream, the callback of write called back)
function emit(stream: any, data: string, callback?: any): boolean {
  if (callback !== undefined) validateFunction(callback, "callback");
  if (stream === null || stream === undefined) {
    if (typeof callback === "function") process.nextTick(callback, null);
    return true;
  }
  return stream.write(data, callback);
}

export function clearLine(stream: any, dir: number, callback?: any): boolean {
  return emit(stream, dir < 0 ? "\x1b[1K" : dir > 0 ? "\x1b[0K" : "\x1b[2K", callback);
}

export function clearScreenDown(stream: any, callback?: any): boolean {
  return emit(stream, "\x1b[0J", callback);
}

export function cursorTo(stream: any, x: any, y?: any, callback?: any): boolean {
  if (typeof y === "function") {
    callback = y;
    y = undefined;
  }
  if (Number.isNaN(x)) throw argType("x", "of type number", x);
  if (Number.isNaN(y)) throw argType("y", "of type number", y);
  if (stream === null || stream === undefined || (typeof x !== "number" && typeof y !== "number")) {
    if (typeof callback === "function") process.nextTick(callback, null);
    return true;
  }
  if (typeof x !== "number") throw nodeError(TypeError, "ERR_INVALID_CURSOR_POS", "Cannot set cursor row without setting its column");
  return emit(stream, typeof y !== "number" ? "\x1b[" + (x + 1) + "G" : "\x1b[" + (y + 1) + ";" + (x + 1) + "H", callback);
}

export function moveCursor(stream: any, dx: number, dy: number, callback?: any): boolean {
  if (stream === null || stream === undefined || !(dx || dy)) {
    if (typeof callback === "function") process.nextTick(callback, null);
    return true;
  }
  let data = "";
  if (dx < 0) data += "\x1b[" + -dx + "D";
  else if (dx > 0) data += "\x1b[" + dx + "C";
  if (dy < 0) data += "\x1b[" + -dy + "A";
  else if (dy > 0) data += "\x1b[" + dy + "B";
  return emit(stream, data, callback);
}

export function emitKeypressEvents(stream: any, iface?: any): void {
  if (stream[Symbol.for("nodejs.readline.keypress")]) return;
  Object.defineProperty(stream, Symbol.for("nodejs.readline.keypress"), { value: true });
  const decoder = new StringDecoder("utf8");
  stream.on("newListener", function onNewListener(event: string) {
    if (event !== "keypress") return;
    stream.on("data", (b: any) => {
      const s = typeof b === "string" ? b : decoder.write(b);
      for (const ch of s) stream.emit("keypress", ch, { sequence: ch, name: undefined, ctrl: false, meta: false, shift: false });
    });
    stream.removeListener("newListener", onNewListener);
  });
  void iface;
}

export class Interface extends EventEmitter {
  terminal: boolean;
  line = "";
  cursor = 0;
  history: string[] = [];
  input: any;
  output: any;
  closed = false;
  crlfDelay: number;
  #prompt = "> ";
  #decoder = new StringDecoder("utf8");
  #sawReturn = false;
  #partial = "";
  #questionCallback: any = null;
  #paused = false;
  #onData: any;
  #onEnd: any;
  #onError: any;
  #lineQueue: any = null;

  constructor(input: any, output?: any, completer?: any, terminal?: any) {
    super();
    let o: any;
    if (input !== null && typeof input === "object" && (input.input !== undefined || input.output !== undefined || (typeof input.on !== "function" && typeof input.read !== "function"))) {
      o = input;
    } else {
      o = { input, output, completer, terminal };
    }
    this.input = o.input;
    this.output = o.output;
    if (o.input === undefined || o.input === null || typeof o.input.on !== "function") throw argType("options.input", "of type Readable", o.input);
    this.terminal = o.terminal === undefined ? !!(this.output && this.output.isTTY) : !!o.terminal;
    this.crlfDelay = o.crlfDelay !== undefined ? Math.max(100, Number(o.crlfDelay)) : 100;
    if (typeof o.prompt === "string") this.#prompt = o.prompt;
    else if (o.prompt !== undefined) throw argType("options.prompt", "of type string", o.prompt);
    if (o.completer !== undefined && typeof o.completer !== "function") throw argType("options.completer", "of type function", o.completer);
    if (o.signal !== undefined) {
      const sig = o.signal;
      if (sig.aborted) this.close();
      else sig.addEventListener("abort", () => this.close(), { once: true });
    }
    this.#onData = (d: any) => this.#write(typeof d === "string" ? d : this.#decoder.write(d));
    this.#onEnd = () => {
      if (this.#partial.length > 0) {
        const l = this.#partial;
        this.#partial = "";
        this.#line(l);
      }
      this.close();
    };
    this.#onError = (e: any) => this.emit("error", e);
    this.input.on("data", this.#onData);
    this.input.on("end", this.#onEnd);
    this.input.on("error", this.#onError);
    if (typeof this.input.resume === "function") this.input.resume();
  }

  get columns(): number {
    return this.output && this.output.columns ? this.output.columns : Infinity;
  }

  getPrompt(): string {
    return this.#prompt;
  }

  setPrompt(p: any): void {
    validateString(p, "prompt");
    this.#prompt = p;
  }

  prompt(preserveCursor?: boolean): void {
    if (this.closed) throw invalidThis();
    if (this.#paused) this.resume();
    void preserveCursor;
    if (this.output !== undefined && this.output !== null) this.output.write(this.#prompt);
  }

  question(query: any, options?: any, cb?: any): void {
    if (typeof options === "function") {
      cb = options;
      options = {};
    }
    if (this.closed) throw invalidThis();
    validateFunction(cb, "cb");
    if (options?.signal?.aborted) return;
    if (this.#questionCallback) {
      this.prompt();
      return;
    }
    this.#questionCallback = cb;
    if (options?.signal) {
      options.signal.addEventListener("abort", () => {
        if (this.#questionCallback === cb) this.#questionCallback = null;
      }, { once: true });
    }
    if (this.#paused) this.resume();
    if (this.output !== undefined && this.output !== null) this.output.write(String(query));
  }

  [kQuestion](query: any, cb: any): void {
    this.question(query, cb);
  }

  pause(): this {
    if (this.#paused) return this;
    this.input.pause();
    this.#paused = true;
    this.emit("pause");
    return this;
  }

  resume(): this {
    if (!this.#paused) return this;
    this.input.resume();
    this.#paused = false;
    this.emit("resume");
    return this;
  }

  write(data: any, key?: any): void {
    if (this.closed) throw invalidThis();
    if (this.#paused) this.resume();
    void key;
    if (data !== undefined && data !== null) this.#write(String(data));
  }

  close(): void {
    if (this.closed) return;
    this.pause();
    this.closed = true;
    this.input.removeListener("data", this.#onData);
    this.input.removeListener("end", this.#onEnd);
    this.input.removeListener("error", this.#onError);
    this.emit("close");
  }

  getCursorPos(): { rows: number; cols: number } {
    return { rows: 0, cols: this.cursor };
  }

  // a chunk's lines: \n, \r and \r\n end a line, a \r at a chunk's end waits for its \n
  #write(s: string): void {
    if (s.length === 0) return;
    let i = 0;
    if (this.#sawReturn && s[0] === "\n") i = 1;
    this.#sawReturn = false;
    let start = i;
    for (; i < s.length; i++) {
      const c = s[i];
      if (c === "\n" || c === "\r") {
        const l = this.#partial + s.slice(start, i);
        this.#partial = "";
        if (c === "\r") {
          if (i + 1 < s.length) {
            if (s[i + 1] === "\n") i++;
          } else this.#sawReturn = true;
        }
        start = i + 1;
        this.#line(l);
        if (this.closed) return;
      }
    }
    this.#partial += s.slice(start);
    this.line = this.#partial;
    this.cursor = this.line.length;
  }

  #line(l: string): void {
    this.line = "";
    this.cursor = 0;
    if (this.#questionCallback) {
      const cb = this.#questionCallback;
      this.#questionCallback = null;
      cb(l);
    } else {
      this.emit("line", l);
    }
  }

  [Symbol.asyncIterator](): AsyncIterableIterator<string> {
    if (this.#lineQueue) return this.#lineQueue;
    const queue: string[] = [];
    let waiting: { resolve: (v: IteratorResult<string>) => void; reject: (e: any) => void } | null = null;
    let done = this.closed;
    let failure: any = null;
    const onLine = (l: string) => {
      if (waiting) {
        const w = waiting;
        waiting = null;
        w.resolve({ value: l, done: false });
      } else {
        queue.push(l);
      }
    };
    const onClose = () => {
      done = true;
      if (waiting) {
        const w = waiting;
        waiting = null;
        w.resolve({ value: undefined as any, done: true });
      }
    };
    const onError = (e: any) => {
      failure = e;
      done = true;
      if (waiting) {
        const w = waiting;
        waiting = null;
        w.reject(e);
      }
    };
    this.on("line", onLine);
    this.on("close", onClose);
    this.on("error", onError);
    const it: any = {
      next: (): Promise<IteratorResult<string>> => {
        if (queue.length > 0) return Promise.resolve({ value: queue.shift() as string, done: false });
        if (failure) return Promise.reject(failure);
        if (done) return Promise.resolve({ value: undefined as any, done: true });
        return new Promise((resolve, reject) => {
          waiting = { resolve, reject };
        });
      },
      return: (): Promise<IteratorResult<string>> => {
        this.removeListener("line", onLine);
        this.close();
        queue.length = 0;
        done = true;
        return Promise.resolve({ value: undefined as any, done: true });
      },
      [Symbol.asyncIterator]() {
        return it;
      },
    };
    this.#lineQueue = it;
    return it;
  }
}

export function createInterface(input: any, output?: any, completer?: any, terminal?: any): Interface {
  return new Interface(input, output, completer, terminal);
}

// readline/promises: question answers a promise, and a Readline batches cursor sequences for a stream
class PromisesInterface extends Interface {
  question(query: any, options?: any): any {
    return new Promise((resolve, reject) => {
      const signal = options?.signal;
      if (signal) {
        if (signal.aborted) return reject(new AbortError(undefined, { cause: signal.reason }));
        signal.addEventListener("abort", () => reject(new AbortError(undefined, { cause: signal.reason })), { once: true });
      }
      super.question(query, options, resolve);
    });
  }
}

class Readline {
  #stream: any;
  #todo: string[] = [];
  #autoCommit: boolean;
  constructor(stream: any, options?: any) {
    if (stream === null || typeof stream !== "object" || typeof stream.write !== "function") throw argType("stream", "of type Writable", stream);
    this.#stream = stream;
    this.#autoCommit = !!options?.autoCommit;
  }
  #push(s: string): this {
    if (this.#autoCommit) this.#stream.write(s);
    else this.#todo.push(s);
    return this;
  }
  clearLine(dir: number): this {
    return this.#push(dir < 0 ? "\x1b[1K" : dir > 0 ? "\x1b[0K" : "\x1b[2K");
  }
  clearScreenDown(): this {
    return this.#push("\x1b[0J");
  }
  cursorTo(x: number, y?: number): this {
    if (typeof x !== "number") throw argType("x", "of type number", x);
    return this.#push(typeof y !== "number" ? "\x1b[" + (x + 1) + "G" : "\x1b[" + (y + 1) + ";" + (x + 1) + "H");
  }
  moveCursor(dx: number, dy: number): this {
    let data = "";
    if (dx < 0) data += "\x1b[" + -dx + "D";
    else if (dx > 0) data += "\x1b[" + dx + "C";
    if (dy < 0) data += "\x1b[" + -dy + "A";
    else if (dy > 0) data += "\x1b[" + dy + "B";
    return data ? this.#push(data) : this;
  }
  commit(): Promise<void> {
    return new Promise((resolve) => {
      this.#stream.write(this.#todo.join(""), resolve);
      this.#todo = [];
    });
  }
  rollback(): this {
    this.#todo = [];
    return this;
  }
}

export const promises = {
  Interface: PromisesInterface,
  Readline,
  createInterface: (input: any, output?: any, completer?: any, terminal?: any) => new PromisesInterface(input, output, completer, terminal),
};

export default { Interface, createInterface, clearLine, clearScreenDown, cursorTo, moveCursor, emitKeypressEvents, promises };
