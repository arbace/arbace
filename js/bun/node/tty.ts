// the color depth rules below (getColorDepth, hasColors) follow Node's lib/internal/tty.js, _refreshSize lib/tty.js and the cursor functions
// lib/internal/readline/callbacks.js (nodejs/node), whose notice follows (LICENSE.md, "Node.js").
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
// node:tty (doc/js/SPEC.md §17.2's JS10.4; JS11.4) as Node's documentation states it (tty.md) and as Bun gives it: isatty(fd),
// and the streams ReadStream and WriteStream over a descriptor (Bun's shape: the file streams' constructors, callable with or
// without new, an invalid descriptor ERR_INVALID_FD), the write stream's columns, rows, getWindowSize, getColorDepth,
// hasColors and the cursor and screen control sequences (Node's readline's CSI codes, written here). The sandbox has no
// terminal of its own: a descriptor is a terminal only when its fstat says a terminal device (a character device of the
// kernel's tty, pts or console majors), so a pipe, a file and /dev/null answer false and a stream over them is not isTTY, its
// size undefined. getColorDepth reads the environment as Node's lib/internal/tty.js does (its documented variables, the
// terminal names' table of colour depths: derived from Node's file); the rest is Arbace's own, from the documentation and Node's observable behaviour.
import * as fs from "node:fs";
import { argType, argValue, nodeError, validateInteger } from "arbace:layer/internal/errors";

// ttyMajors: the Linux character devices that are terminals: 4 (tty, ttyS), 5 (the controlling tty, console, ptmx), 136-143 (pts)
function terminalDevice(rdev: number): boolean {
  const major = ((rdev >> 8) & 0xfff) | ((rdev / 2 ** 32) * 0x1000 & 0xfffff000);
  return major === 4 || major === 5 || (major >= 136 && major <= 143);
}

export function isatty(fd: any): boolean {
  if (typeof fd !== "number" || !Number.isInteger(fd) || fd < 0 || fd > 2147483647) return false;
  try {
    const st: any = fs.fstatSync(fd);
    return st.isCharacterDevice() && terminalDevice(Number(st.rdev));
  } catch {
    return false;
  }
}

function invalidFd(fd: any): any {
  let s: string;
  try { s = typeof fd === "symbol" ? fd.toString() : String(fd); } catch { s = "[object]"; }
  return nodeError(RangeError, "ERR_INVALID_FD", '"fd" must be a positive integer: ' + s);
}

function checkFd(fd: any): void {
  if (typeof fd === "symbol" || typeof fd === "bigint" || fd >> 0 !== fd || fd < 0) throw invalidFd(fd);
}

// the colour depths, in bits (Node's COLORS_2 ... COLORS_16m)
const TERM_DEPTHS: Record<string, number> = {
  eterm: 4, cons25: 4, console: 4, cygwin: 4, dtterm: 4, gnome: 4, hurd: 4, jfbterm: 4, konsole: 4, kterm: 4, mlterm: 4,
  mosh: 24, putty: 4, st: 4, "rxvt-unicode-24bit": 24, terminator: 24, "xterm-kitty": 24,
};
const TERM_PATTERNS = [/^screen/, /^tmux/, /^vt100/, /^vt102/, /^xterm/, /^rxvt/, /color/, /ansi/, /linux/];

function colorDepth(env: any): number {
  if (env.FORCE_COLOR !== undefined) {
    switch (env.FORCE_COLOR) {
      case "": case "1": case "true": return 4;
      case "2": return 8;
      case "3": return 24;
      default: return 1;
    }
  }
  if (
    (env.NODE_DISABLE_COLORS !== undefined && env.NODE_DISABLE_COLORS !== "") ||
    (env.NO_COLOR !== undefined && env.NO_COLOR !== "") ||
    env.TERM === "dumb"
  ) return 1;
  if (env.TMUX) return 24;
  if (env.CI) {
    if (["APPVEYOR", "BUILDKITE", "CIRCLECI", "DRONE", "GITHUB_ACTIONS", "GITLAB_CI", "TRAVIS"].some(k => k in env) || env.CI_NAME === "codeship") return 8;
    return 1;
  }
  if ("TEAMCITY_VERSION" in env) return /^(9\.(0*[1-9]\d*)\.|\d{2,}\.)/.test(env.TEAMCITY_VERSION) ? 4 : 1;
  switch (env.TERM_PROGRAM) {
    case "iTerm.app":
      if (!env.TERM_PROGRAM_VERSION || /^[0-2]\./.test(env.TERM_PROGRAM_VERSION)) return 8;
      return 24;
    case "HyperTerm":
    case "MacTerm":
      return 24;
    case "Apple_Terminal":
      return 8;
  }
  if (env.COLORTERM === "truecolor" || env.COLORTERM === "24bit") return 24;
  if (env.TERM) {
    if (/^xterm-256/.test(env.TERM)) return 8;
    const t = String(env.TERM).toLowerCase();
    if (Object.prototype.hasOwnProperty.call(TERM_DEPTHS, t)) return TERM_DEPTHS[t];
    for (const re of TERM_PATTERNS) if (re.test(t)) return 4;
  }
  if (env.COLORTERM) return 4;
  return 1;
}

function envOf(): any {
  return (globalThis as any).process?.env ?? {};
}

function csi(strings: TemplateStringsArray, ...values: any[]): string {
  let s = "\x1b[";
  for (let i = 0; i < strings.length; i++) s += strings[i] + (i < values.length ? values[i] : "");
  return s;
}

// ReadStream(fd): a file read stream over fd, isRaw false, isTTY as the descriptor is a terminal
export function ReadStream(this: any, fd: any): any {
  if (!(this instanceof ReadStream)) return new (ReadStream as any)(fd);
  checkFd(fd);
  (fs.ReadStream as any).call(this, "", { fd });
  this.isRaw = false;
  this.isTTY = isatty(fd);
  return this;
}
Object.setPrototypeOf(ReadStream.prototype, (fs.ReadStream as any).prototype);
Object.setPrototypeOf(ReadStream, fs.ReadStream);
Object.defineProperty(ReadStream.prototype, "constructor", { value: ReadStream, writable: true, configurable: true });
ReadStream.prototype.setRawMode = function (this: any, flag: any): any {
  this.isRaw = !!flag;
  return this;
};

// WriteStream(fd): a file write stream over fd; columns and rows the window's size when fd is a terminal (the sandbox's
// terminal reports 80 by 24 unless COLUMNS and LINES say), undefined otherwise
export function WriteStream(this: any, fd: any): any {
  if (!(this instanceof WriteStream)) return new (WriteStream as any)(fd);
  checkFd(fd);
  (fs.WriteStream as any).call(this, "", { fd });
  this.columns = undefined;
  this.rows = undefined;
  this.isTTY = isatty(fd);
  if (this.isTTY) this._refreshSize();
  return this;
}
Object.setPrototypeOf(WriteStream.prototype, (fs.WriteStream as any).prototype);
Object.setPrototypeOf(WriteStream, fs.WriteStream);
Object.defineProperty(WriteStream.prototype, "constructor", { value: WriteStream, writable: true, configurable: true });

function windowSize(): [number, number] {
  const env = envOf();
  const c = parseInt(env.COLUMNS, 10);
  const l = parseInt(env.LINES, 10);
  return [c > 0 ? c : 80, l > 0 ? l : 24];
}

WriteStream.prototype._refreshSize = function (this: any): void {
  const [c, r] = windowSize();
  const oldCols = this.columns;
  const oldRows = this.rows;
  this.columns = c;
  this.rows = r;
  if (oldCols !== c || oldRows !== r) this.emit("resize");
};
WriteStream.prototype.getWindowSize = function (this: any): [number, number] {
  return [this.columns, this.rows];
};
WriteStream.prototype.getColorDepth = function (this: any, env: any = envOf()): number {
  return colorDepth(env);
};
WriteStream.prototype.hasColors = function (this: any, count?: any, env?: any): boolean {
  if (env === undefined && (count === undefined || (typeof count === "object" && count !== null))) {
    env = count;
    count = 16;
  } else {
    validateInteger(count, "count", 2);
  }
  return count <= 2 ** this.getColorDepth(env);
};
WriteStream.prototype.cursorTo = function (this: any, x: any, y?: any, callback?: any): boolean {
  if (typeof y === "function") { callback = y; y = undefined; }
  if (Number.isNaN(x)) throw argValue("x", x);
  if (Number.isNaN(y)) throw argValue("y", y);
  if (typeof x !== "number") {
    if (typeof callback === "function") process.nextTick(callback, null);
    return true;
  }
  return this.write(typeof y !== "number" ? csi`${x + 1}G` : csi`${y + 1};${x + 1}H`, callback);
};
WriteStream.prototype.moveCursor = function (this: any, dx: any, dy: any, callback?: any): boolean {
  if (dx === 0 && dy === 0) {
    if (typeof callback === "function") process.nextTick(callback, null);
    return true;
  }
  let data = "";
  if (dx < 0) data += csi`${-dx}D`;
  else if (dx > 0) data += csi`${dx}C`;
  if (dy < 0) data += csi`${-dy}A`;
  else if (dy > 0) data += csi`${dy}B`;
  return this.write(data, callback);
};
WriteStream.prototype.clearLine = function (this: any, dir: any, callback?: any): boolean {
  validateInteger(dir, "dir", -1, 1);
  const type = dir < 0 ? csi`1K` : dir > 0 ? csi`0K` : csi`2K`;
  return this.write(type, callback);
};
WriteStream.prototype.clearScreenDown = function (this: any, callback?: any): boolean {
  return this.write(csi`0J`, callback);
};

export default { isatty, ReadStream, WriteStream };
