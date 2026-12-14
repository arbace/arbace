// Bun's system members (doc/js/SPEC.md §17.2, JS11.4): Bun.sleepSync, Bun.which, Bun.unsafe, Bun.allocUnsafe, Bun.mmap and
// Bun.isMainThread, with the argument conversions Bun's documentation and tests state (the order the arguments are converted
// in, the messages and codes of the errors). The clock, the PATH search and the mapping are the host's natives. Arbace's own,
// from the documentation.
import sys from "arbace:native/bunsys";
import io from "arbace:native/bunio";
import * as errors from "arbace:layer/internal/errors";
import { readFileSync } from "node:fs";

const objectProto = Object.prototype;

// option(o, name): o's property by that name, o's own or an inherited one but not Object.prototype's; its getter run with o
function option(o: any, name: string): any {
  for (let p = o; p !== null && p !== objectProto; p = Object.getPrototypeOf(p)) {
    if (Object.prototype.hasOwnProperty.call(p, name)) return Reflect.get(p, name, o);
  }
  return undefined;
}

// str: ToString with JavaScriptCore's words for a symbol
function str(v: any): string {
  if (typeof v === "symbol") throw new TypeError("Cannot convert a symbol to a string");
  return `${v}`;
}

const isObject = (v: any) => (typeof v === "object" && v !== null) || typeof v === "function";

// toPrimitive: ECMA-262's ToPrimitive with the hint number (a BigInt stays one)
function toPrimitive(v: any): any {
  if (!isObject(v)) return v;
  const ex = v[Symbol.toPrimitive];
  if (ex !== undefined && ex !== null) {
    const r = ex.call(v, "number");
    if (!isObject(r)) return r;
    throw new TypeError("Cannot convert object to primitive value");
  }
  for (const m of ["valueOf", "toString"]) {
    const f = v[m];
    if (typeof f === "function") {
      const r = f.call(v);
      if (!isObject(r)) return r;
    }
  }
  throw new TypeError("Cannot convert object to primitive value");
}

// ---- sleepSync

export function sleepSync(ms?: any): void {
  if (typeof ms !== "number") {
    throw errors.nodeError(TypeError, "ERR_INVALID_ARG_TYPE", "milliseconds must be a number");
  }
  // the count as a 32-bit integer, as Bun reads it: a fraction dropped, an infinity at the end of the range, NaN none
  let n = Number.isNaN(ms) ? 0 : Math.trunc(ms);
  if (n > 2147483647) n = 2147483647;
  if (n < -2147483648) n = -2147483648;
  if (n < 0) {
    throw errors.nodeError(TypeError, "ERR_INVALID_ARG_TYPE", "argument to sleepSync must not be negative, got " + n);
  }
  sys.advance(n);
}

// ---- which

// PATH_MAX: a command name this long cannot name a file
const maxBin = 4096;

export function which(bin?: any, options?: any): string | null {
  // the command, then PATH, then cwd are converted to strings, each once, whatever the command is
  const cmd = bin === undefined || bin === null ? "" : str(bin);
  let pathList: string | undefined;
  let cwd: string | undefined;
  if (isObject(options)) {
    const p = option(options, "PATH");
    if (p !== undefined) pathList = str(p);
    const c = option(options, "cwd");
    if (c !== undefined) cwd = str(c);
  }
  if (cmd.length >= maxBin) throw new Error("bin path is too long");
  if (cmd === "") return null;
  if (pathList === undefined) pathList = process.env.PATH === undefined ? "/arbace/bin" : String(process.env.PATH); // the sandbox's one executable is bun
  if (cwd === undefined) cwd = process.cwd();
  return sys.which(cmd, pathList, cwd);
}

// ---- allocUnsafe

export function allocUnsafe(size?: any): Uint8Array {
  errors.validateInteger(size, "size", 0, 4294967295);
  return new Uint8Array(size);
}

// ---- unsafe

let gcLevel = 0;

function gcAggressionLevel(level?: any): number {
  const old = gcLevel;
  if (level === undefined || level === null) return old;
  if (typeof level === "bigint") throw new TypeError("Conversion from 'BigInt' to 'number' is not allowed.");
  if (typeof level === "symbol") throw new TypeError("Cannot convert a symbol to a number");
  const n = +level;
  if (Number.isFinite(n)) {
    const t = Math.trunc(n);
    if (t >= 0 && t <= 2) gcLevel = t;
  }
  return old;
}

function arrayBufferToString(v?: any): string {
  let bytes: Uint8Array;
  let wide = false;
  if (v instanceof ArrayBuffer) {
    bytes = new Uint8Array(v);
  } else if (ArrayBuffer.isView(v)) {
    const detached = (v.buffer as any).detached === true;
    if (detached) return "";
    bytes = new Uint8Array(v.buffer, v.byteOffset, v.byteLength);
    wide = v instanceof Uint16Array || v instanceof Int16Array;
  } else {
    throw errors.nodeError(TypeError, "ERR_INVALID_ARG_TYPE", "Expected an ArrayBuffer");
  }
  let out = "";
  const step = 4096;
  if (wide) {
    const n = bytes.length >> 1;
    for (let i = 0; i < n; i += step) {
      const units: number[] = [];
      for (let j = i; j < Math.min(n, i + step); j++) units.push(bytes[2 * j] | (bytes[2 * j + 1] << 8));
      out += String.fromCharCode(...units);
    }
  } else {
    for (let i = 0; i < bytes.length; i += step) out += String.fromCharCode(...bytes.subarray(i, i + step));
  }
  return out;
}

// mimallocDump: the allocator's statistics, on standard error (Go's heap here, its objects the blocks)
function mimallocDump(): void {
  const [total, heapSys, heapAlloc, objects, mallocs, frees] = sys.memstats();
  io.write(
    2,
    new TextEncoder().encode("heap: " + heapAlloc + " bytes in use of " + heapSys + " reserved (" + total + " from the system)\n" +
      "blocks: " + objects + " live, " + mallocs + " allocated, " + frees + " freed\n"),
  );
}

// memoryFootprint: the proportional set size in bytes where the process's smaps_rollup can be read, else undefined
function memoryFootprint(): number | undefined {
  let text: string;
  try {
    text = readFileSync("/proc/self/smaps_rollup", "utf8");
  } catch {
    return undefined;
  }
  const m = /\nPss:\s+(\d+) kB/.exec(text);
  return m ? Number(m[1]) * 1024 : undefined;
}

function setJITPolicy(_policy?: any): void {}

function named(f: Function, name: string): any {
  Object.defineProperty(f, "name", { value: name });
  return f;
}

export const unsafe = {
  gcAggressionLevel: named(gcAggressionLevel, "gcAggressionLevel"),
  arrayBufferToString: named(arrayBufferToString, "arrayBufferToString"),
  mimallocDump: named(mimallocDump, "mimallocDump"),
  memoryFootprint: named(memoryFootprint, "memoryFootprint"),
  setJITPolicy: named(setJITPolicy, "setJITPolicy"),
};
Object.defineProperty(gcAggressionLevel, "length", { value: 0 });
Object.defineProperty(arrayBufferToString, "length", { value: 1 });
Object.defineProperty(setJITPolicy, "length", { value: 1 });

// ---- mmap

// count(v, member): the option as a count: undefined none (+Infinity for the size, 0 for the offset); a BigInt, a number or
// what converts to one, a fraction dropped; negative is a RangeError, NaN is 0
function count(v: any, member: string): number {
  const p = toPrimitive(v);
  let n: number;
  if (typeof p === "bigint") {
    if (p < 0n) throw new RangeError(member + " must be a non-negative integer");
    n = p > 2n ** 64n ? Infinity : Number(p);
  } else {
    if (typeof p === "symbol") throw new TypeError("Cannot convert a symbol to a number");
    n = Number(p);
  }
  if (Number.isNaN(n)) return member === "size" ? 0 : 0;
  n = Math.trunc(n);
  if (n < 0 || Object.is(n, -Infinity)) throw new RangeError(member + " must be a non-negative integer");
  return n === 0 ? 0 : n;
}

export function mmap(path?: any, options?: any): Uint8Array {
  if (typeof path !== "string") throw errors.nodeError(TypeError, "ERR_INVALID_ARG_TYPE", "path must be a string");
  if (path.includes("\0")) {
    throw errors.nodeError(
      TypeError,
      "ERR_INVALID_ARG_VALUE",
      "The argument 'path' must be a string, Uint8Array, or URL without null bytes. Received " + JSON.stringify(path),
    );
  }
  let shared = true;
  let size = Infinity;
  let offset = 0;
  if (options !== undefined && options !== null) {
    if (!isObject(options)) throw errors.nodeError(TypeError, "ERR_INVALID_ARG_TYPE", "MMapOptions must be an object");
    // the options are read in this order, each once
    const s = option(options, "shared");
    if (s !== undefined) shared = !!s;
    option(options, "sync");
    const z = option(options, "size");
    if (z !== undefined) size = count(z, "size");
    const o = option(options, "offset");
    if (o !== undefined) offset = count(o, "offset");
  }
  const abs = path.startsWith("/") ? path : process.cwd() + "/" + path;
  if (abs.length >= 4096) throw new Error("Path too long");
  return new Uint8Array(sys.mmap(path, offset, size, shared));
}

// indexOfLine(buffer, offset?): the index of the first line feed at or after offset, -1 for none. The buffer is looked at first,
// then the offset converted (its valueOf may transfer or resize the buffer), then the bytes read as they are then
export function indexOfLine(buffer?: any, offset?: any): number {
  const isShared = typeof SharedArrayBuffer !== "undefined" && buffer instanceof SharedArrayBuffer;
  if (!ArrayBuffer.isView(buffer) && !(buffer instanceof ArrayBuffer) && !isShared) {
    throw errors.nodeError(TypeError, "ERR_INVALID_ARG_TYPE", "buffer must be an ArrayBuffer or ArrayBufferView");
  }
  let from = 0;
  if (offset !== undefined) {
    let v = offset;
    if (typeof v === "object" && v !== null) {
      const tp = v[Symbol.toPrimitive];
      if (typeof tp === "function") v = tp.call(v, "number");
      else {
        v = typeof v.valueOf === "function" ? v.valueOf() : v;
        if (typeof v === "object" && v !== null) v = String(v);
      }
    }
    if (typeof v === "symbol") throw new TypeError("Cannot convert a symbol to a number");
    from = Number(v);
  }
  if (!(from > 0)) from = 0;
  from = Math.trunc(from);
  const bytes = ArrayBuffer.isView(buffer)
    ? (buffer.byteLength === 0 ? new Uint8Array(0) : new Uint8Array(buffer.buffer, buffer.byteOffset, buffer.byteLength))
    : new Uint8Array(buffer);
  if (from >= bytes.length) return -1;
  return bytes.indexOf(0x0a, from);
}

export const isMainThread = true;

export default { sleepSync, which, unsafe, allocUnsafe, mmap, indexOfLine, isMainThread };
