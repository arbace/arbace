// Bun's utilities of doc/js/SPEC.md §17.2's JS10.5, as Bun's documentation states them (docs/runtime/utils.mdx, semver.mdx,
// toml.mdx): Bun.randomUUIDv7 (RFC 9562's version 7, its counter monotonic), Bun.gzipSync, gunzipSync, deflateSync (raw
// DEFLATE) and inflateSync (node:zlib's natives, JS10.4: Go's compress/flate), Bun.semver (satisfies and order, node-semver's
// ranges), Bun.TOML.parse (the host's TOML 1.0.0 reader, JS10.1's), Bun.escapeHTML and Bun.stringWidth (string-width's
// rules: ANSI escapes ignored, wide and fullwidth characters and emoji two columns, marks and format characters none).
// Arbace's own, from the documentation.
import { Buffer } from "node:buffer";
import zn from "arbace:native/zlib";
import io from "arbace:native/bunio";
import web from "arbace:native/web";
import { parse as tomlParse, stringify as tomlStringify } from "arbace:layer/bun/toml";
import { stringWidth } from "arbace:layer/bun/ansi";
import * as zstd from "arbace:layer/internal/zstd";
import cc from "arbace:native/ccomp";
import * as errors from "arbace:layer/internal/errors";
import { argType, nodeError, outOfRange } from "arbace:layer/internal/errors";

const $blob = web.get("$blob");
const blobRecord = (v: any) => $blob.record(v);

// randomUUIDv7

const maxMs = 2 ** 48 - 1;

function random12(): number {
  const b = new Uint8Array(2);
  crypto.getRandomValues(b);
  return ((b[0] << 8) | b[1]) & 0x7ff;
}

// the counters' states: Date.now()'s (RFC 9562 §6.2's clamp: an earlier or the same millisecond counts on from the last) and
// a given timestamp's (the same timestamp again counts on; another starts afresh)
type Clock = { base: number; ms: number; c: number };
const nowClock: Clock = { base: -1, ms: -1, c: 0 };
const givenClock: Clock = { base: -1, ms: -1, c: 0 };

// next: the millisecond and counter of the next UUID at the time t on clock k: a fresh counter (its top bit clear, room to
// grow), else the last one plus one; a counter past 12 bits moves to the next millisecond, never past 2^48-1
function next(k: Clock, t: number, given: boolean): [number, number] {
  if (given ? t !== k.base : t > k.ms) {
    k.base = t;
    k.ms = t;
    k.c = random12();
  } else if (++k.c > 0xfff) {
    if (k.ms < maxMs) k.ms++;
    k.c = random12();
  }
  return [k.ms, k.c];
}

export function randomUUIDv7(encoding?: any, timestamp?: any): any {
  if (typeof encoding === "number" || encoding instanceof Date) {
    timestamp = encoding;
    encoding = undefined;
  }
  let t0: number;
  if (timestamp === undefined) t0 = Date.now();
  else {
    t0 = timestamp instanceof Date ? timestamp.getTime() : Number(timestamp);
    if (!(t0 >= 0 && t0 <= maxMs)) throw new RangeError("timestamp must be between 0 and 281474976710655 (2^48 - 1)");
    t0 = Math.trunc(t0);
  }
  const [ms, c] = next(timestamp === undefined ? nowClock : givenClock, t0, timestamp !== undefined);
  const b = new Uint8Array(16);
  crypto.getRandomValues(b);
  let t = ms;
  for (let i = 5; i >= 0; i--) {
    b[i] = t % 256;
    t = Math.floor(t / 256);
  }
  b[6] = 0x70 | ((c >> 8) & 0x0f);
  b[7] = c & 0xff;
  b[8] = (b[8] & 0x3f) | 0x80;
  const enc = encoding === undefined ? "hex" : String(encoding);
  if (enc === "buffer") return Buffer.from(b);
  if (enc === "base64" || enc === "base64url") return Buffer.from(b).toString(enc);
  if (enc !== "hex") throw new TypeError("Invalid encoding: " + enc);
  const h = Buffer.from(b).toString("hex");
  return h.slice(0, 8) + "-" + h.slice(8, 12) + "-" + h.slice(12, 16) + "-" + h.slice(16, 20) + "-" + h.slice(20);
}

// compression

// checkInput: the TypeError of an input that is not a string, an ArrayBuffer or a view, raised before any option is read
function checkInput(v: any): void {
  if (typeof v === "string" || v instanceof String || v instanceof ArrayBuffer || ArrayBuffer.isView(v)) return;
  if (typeof SharedArrayBuffer !== "undefined" && v instanceof SharedArrayBuffer) return;
  throw errors.nodeError(TypeError, "ERR_INVALID_ARG_TYPE", "data must be a string, ArrayBuffer or ArrayBufferView");
}

// inputBytes: the bytes of an input as they are now (a detached or shrunk buffer is shorter, down to none)
function inputBytes(v: any): Uint8Array {
  checkInput(v);
  if (typeof v === "string") return Buffer.from(v);
  if (v instanceof String) return Buffer.from(String(v));
  if (ArrayBuffer.isView(v)) return v.byteLength === 0 ? new Uint8Array(0) : new Uint8Array(v.buffer, v.byteOffset, v.byteLength);
  return v.byteLength === 0 ? new Uint8Array(0) : new Uint8Array(v);
}

// optNumber(v): an option's value as a number: a primitive's own, an object's primitive (its valueOf, then toString), a
// BigInt's value; an integer outside 32 bits is the caller's out-of-range
function optNumber(v: any): number {
  if (typeof v === "object" && v !== null) {
    const tp = v[Symbol.toPrimitive];
    if (typeof tp === "function") v = tp.call(v, "number");
    else {
      v = typeof v.valueOf === "function" ? v.valueOf() : v;
      if (typeof v === "object" && v !== null) v = String(v);
    }
  }
  if (typeof v === "symbol") throw new TypeError("Cannot convert a symbol to a number");
  return Number(v);
}

const zlibInvalid = () => new Error("Zlib error: Invalid argument");
const fits32 = (n: number) => n >= -(2 ** 31) && n < 2 ** 31;

// the options of Bun.gzipSync and the others: library "libdeflate" (the default, levels 0..12, neither memLevel nor strategy) or
// "zlib" (levels -1..9, memLevel 1..9, strategy 0..4, node:zlib's own checks and codes); memLevel or strategy asked of no
// library names zlib's. Arbace has one deflate, zlib's, for both: a libdeflate level above 9 is zlib's best.
function levelOf(o: any): number {
  const l = o?.level;
  const lib = o?.library;
  if (lib !== undefined && lib !== "zlib" && lib !== "libdeflate") {
    throw nodeError(TypeError, "ERR_INVALID_ARG_VALUE", "The property 'options.library' must be one of: 'libdeflate', 'zlib'. Received " + String(lib));
  }
  const deflib = lib === "libdeflate" || (lib === undefined && o?.memLevel === undefined && o?.strategy === undefined);
  if (l === undefined) return -1;
  if (!deflib) {
    if (typeof l !== "number") throw argType("options.level", "of type number", l);
    if (!Number.isFinite(l) || l < -1 || l > 9) throw outOfRange("options.level", ">= -1 and <= 9", l);
    return l;
  }
  const n = optNumber(l);
  if (!fits32(n) && n === n) throw zlibInvalid();
  if (!Number.isInteger(n) || n < 0 || n > 12) throw new Error("Compression level must be between 0 and 12");
  return n > 9 ? 9 : n;
}

function wholeOf(o: any, name: string, lo: number, hi: number, dflt: number): number {
  const n = o?.[name];
  if (n === undefined) return dflt;
  if (typeof n !== "number") throw argType("options." + name, "of type number", n);
  if (!Number.isFinite(n) || n < lo || n > hi) throw outOfRange("options." + name, ">= " + lo + " and <= " + hi, n);
  if (!Number.isInteger(n)) throw outOfRange("options." + name, "an integer", n);
  return n;
}

function memLevelOf(o: any): number {
  if (o?.library === "libdeflate") return 8;
  return wholeOf(o, "memLevel", 1, 9, 8);
}

function strategyOf(o: any): number {
  if (o?.library === "libdeflate") return 0;
  return wholeOf(o, "strategy", 0, 4, 0);
}

// formatOf: the format windowBits names (9..15 zlib, -9..-15 raw, 25..31 gzip), else the function's own
function formatOf(o: any, dflt: string): string {
  let w = o?.windowBits;
  if (w === undefined) return dflt;
  w = optNumber(w);
  if (!fits32(w)) throw zlibInvalid();
  if (w >= 9 && w <= 15) return "deflate";
  if (w <= -9 && w >= -15) return "raw";
  if (w >= 25 && w <= 31) return "gzip";
  throw new RangeError("windowBits must be in 9..15, -9..-15 or 25..31");
}

function windowBitsOf(o: any): number {
  const w = o?.windowBits;
  if (w === undefined) return 15;
  return w >= 25 ? w - 16 : Math.abs(w);
}

const unformat: Record<string, string> = { deflate: "inflate", raw: "raw", gzip: "gunzip" };

export function gzipSync(data: any, options?: any): Uint8Array {
  checkInput(data);
  const f = formatOf(options, "gzip"), l = levelOf(options);
  return new Uint8Array(zn.deflate(inputBytes(data), f, l, memLevelOf(options), strategyOf(options), windowBitsOf(options)));
}
export function deflateSync(data: any, options?: any): Uint8Array {
  checkInput(data);
  const f = formatOf(options, "raw"), l = levelOf(options);
  return new Uint8Array(zn.deflate(inputBytes(data), f, l, memLevelOf(options), strategyOf(options), windowBitsOf(options)));
}
export function gunzipSync(data: any, options?: any): Uint8Array {
  checkInput(data);
  const f = formatOf(options, "gzip");
  return new Uint8Array(zn.inflate(inputBytes(data), unformat[f]));
}
export function inflateSync(data: any, options?: any): Uint8Array {
  checkInput(data);
  const f = formatOf(options, "raw");
  return new Uint8Array(zn.inflate(inputBytes(data), unformat[f]));
}

// zstd (Bun.zstdCompress and zstdDecompress, with their synchronous forms): the frame format of internal/zstd.ts, the level
// 1 to 22, the async forms promises that settle on the next task; input a string, a buffer or a view

function zstdLevel(o: any): number {
  const l = o?.level;
  if (l === undefined) return 3;
  const n = optNumber(l);
  if (!Number.isInteger(n) || n < 1 || n > 22) throw new Error("Compression level must be between 1 and 22");
  return n;
}

// the frame of the reference encoder (zstd 1.5.7's ZSTD_compress at the level, byte for byte Bun's: clib's node program)
function zstdEncode(bytes: Uint8Array, level: number): Uint8Array {
  return new Uint8Array(cc.zstdCompress(bytes, level));
}

export function zstdCompressSync(data: any, options?: any): Buffer {
  checkInput(data);
  const level = zstdLevel(options);
  const out = zstdEncode(inputBytes(data), level);
  return Buffer.from(out.buffer, out.byteOffset, out.byteLength);
}
export function zstdDecompressSync(data: any): Buffer {
  const out = zstd.decode(inputBytes(data), true);
  return Buffer.from(out.buffer, out.byteOffset, out.byteLength);
}
export function zstdCompress(data: any, options?: any): Promise<Buffer> {
  checkInput(data);
  const level = zstdLevel(options);
  const bytes = inputBytes(data).slice();
  return new Promise((resolve, reject) => {
    setTimeout(() => {
      try {
        const out = zstdEncode(bytes, level);
        resolve(Buffer.from(out.buffer, out.byteOffset, out.byteLength));
      } catch (e) {
        reject(e);
      }
    }, 0);
  });
}
export function zstdDecompress(data: any): Promise<Buffer> {
  let bytes: Uint8Array;
  try {
    bytes = inputBytes(data).slice();
  } catch (e) {
    return Promise.reject(e);
  }
  return new Promise((resolve, reject) => {
    setTimeout(() => {
      try {
        const out = zstd.decode(bytes, true);
        resolve(Buffer.from(out.buffer, out.byteOffset, out.byteLength));
      } catch (e) {
        reject(e);
      }
    }, 0);
  });
}

// semver

type Ver = { v: number[]; pre: (string | number)[] };

function parseVersion(s: string): Ver | null {
  s = s.trim().replace(/^[=v]+/, "").trim();
  const m = /^(\d+)(?:\.(\d+)(?:\.(\d+))?)?(?:-([0-9A-Za-z.-]+))?(?:\+[0-9A-Za-z.-]+)?$/.exec(s);
  if (!m) return null;
  const nums = [m[1], m[2] ?? "0", m[3] ?? "0"].map(Number);
  if (nums.some(n => n > Number.MAX_SAFE_INTEGER)) return null;
  const pre = m[4] ? m[4].split(".").map(x => (/^\d+$/.test(x) ? Number(x) : x)) : [];
  return { v: nums, pre };
}

function cmpPre(a: (string | number)[], b: (string | number)[]): number {
  if (a.length === 0 && b.length === 0) return 0;
  if (a.length === 0) return 1;
  if (b.length === 0) return -1;
  for (let i = 0; i < Math.max(a.length, b.length); i++) {
    if (i >= a.length) return -1;
    if (i >= b.length) return 1;
    const x = a[i], y = b[i];
    if (x === y) continue;
    if (typeof x === "number" && typeof y === "number") return x < y ? -1 : 1;
    if (typeof x === "number") return -1;
    if (typeof y === "number") return 1;
    return x < y ? -1 : 1;
  }
  return 0;
}

function cmp(a: Ver, b: Ver): number {
  for (let i = 0; i < 3; i++) if (a.v[i] !== b.v[i]) return a.v[i] < b.v[i] ? -1 : 1;
  return cmpPre(a.pre, b.pre);
}

type Comp = { op: string; ver: Ver };

const isX = (s: string | undefined) => s === undefined || s === "" || s === "x" || s === "X" || s === "*";

// partial: a partial version's parts (null where x or missing) and its prerelease
function partial(s: string): { p: (number | null)[]; pre: (string | number)[] } | null {
  s = s.trim().replace(/^[=v]+/, "");
  const m = /^(\d+|[xX*])?(?:\.(\d+|[xX*]))?(?:\.(\d+|[xX*]))?(?:-([0-9A-Za-z.-]+))?(?:\+[0-9A-Za-z.-]+)?$/.exec(s);
  if (!m) return null;
  const p: (number | null)[] = [m[1], m[2], m[3]].map(x => (isX(x) ? null : Number(x)));
  for (let i = 1; i < 3; i++) if (p[i - 1] === null) p[i] = null;
  return { p, pre: m[4] ? m[4].split(".").map(x => (/^\d+$/.test(x) ? Number(x) : x)) : [] };
}

const V = (a: number, b: number, c: number, pre: (string | number)[] = []): Ver => ({ v: [a, b, c], pre });
const ZPRE: (string | number)[] = [0];

function comparators(op: string, s: string): Comp[] | null {
  const pp = partial(s);
  if (!pp) return null;
  const [M, m, p] = pp.p;
  const pre = pp.pre;
  if (M === null) return op === "<" || op === ">" ? [{ op: "<", ver: V(0, 0, 0, ZPRE) }] : [];
  switch (op) {
    case "^":
      if (m === null) return [{ op: ">=", ver: V(M, 0, 0) }, { op: "<", ver: V(M + 1, 0, 0, ZPRE) }];
      if (p === null) return M > 0 ? [{ op: ">=", ver: V(M, m, 0) }, { op: "<", ver: V(M + 1, 0, 0, ZPRE) }] : [{ op: ">=", ver: V(0, m, 0) }, { op: "<", ver: V(0, m + 1, 0, ZPRE) }];
      if (M > 0) return [{ op: ">=", ver: V(M, m, p, pre) }, { op: "<", ver: V(M + 1, 0, 0, ZPRE) }];
      if (m > 0) return [{ op: ">=", ver: V(0, m, p, pre) }, { op: "<", ver: V(0, m + 1, 0, ZPRE) }];
      return [{ op: ">=", ver: V(0, 0, p, pre) }, { op: "<", ver: V(0, 0, p + 1, ZPRE) }];
    case "~":
      if (m === null) return [{ op: ">=", ver: V(M, 0, 0) }, { op: "<", ver: V(M + 1, 0, 0, ZPRE) }];
      return [{ op: ">=", ver: V(M, m, p ?? 0, pre) }, { op: "<", ver: V(M, m + 1, 0, ZPRE) }];
    case "":
    case "=":
      if (m === null) return [{ op: ">=", ver: V(M, 0, 0) }, { op: "<", ver: V(M + 1, 0, 0, ZPRE) }];
      if (p === null) return [{ op: ">=", ver: V(M, m, 0) }, { op: "<", ver: V(M, m + 1, 0, ZPRE) }];
      return [{ op: "=", ver: V(M, m, p, pre) }];
    case ">":
      if (m === null) return [{ op: ">=", ver: V(M + 1, 0, 0) }];
      if (p === null) return [{ op: ">=", ver: V(M, m + 1, 0) }];
      return [{ op: ">", ver: V(M, m, p, pre) }];
    case ">=":
      return [{ op: ">=", ver: V(M, m ?? 0, p ?? 0, pre) }];
    case "<":
      return [{ op: "<", ver: V(M, m ?? 0, p ?? 0, m === null || p === null ? ZPRE : pre) }];
    case "<=":
      if (m === null) return [{ op: "<", ver: V(M + 1, 0, 0, ZPRE) }];
      if (p === null) return [{ op: "<", ver: V(M, m + 1, 0, ZPRE) }];
      return [{ op: "<=", ver: V(M, m, p, pre) }];
  }
  return null;
}

function hyphenHigh(s: string): Comp[] {
  const pp = partial(s);
  if (!pp || pp.p[0] === null) return [];
  const [M, m, p] = pp.p as number[];
  if (m === null) return [{ op: "<", ver: V(M + 1, 0, 0, ZPRE) }];
  if (p === null) return [{ op: "<", ver: V(M, m + 1, 0, ZPRE) }];
  return [{ op: "<=", ver: V(M, m, p, pp.pre) }];
}

function parseSet(set: string): Comp[] {
  set = set.trim();
  const hy = /^(\S+)\s+-\s+(\S+)$/.exec(set);
  if (hy) return [...(comparators(">=", hy[1]) ?? []), ...hyphenHigh(hy[2])];
  const toks = set.replace(/(<=|>=|[<>=~^])\s+/g, "$1").split(/\s+/).filter(t => t !== "");
  const out: Comp[] = [];
  for (const t of toks) {
    const m = /^(<=|>=|[<>=~^]|~>)?(.*)$/.exec(t)!;
    const op = m[1] === "~>" ? "~" : m[1] ?? "";
    const c = comparators(op, m[2]);
    if (c) out.push(...c);
  }
  return out;
}

function test(c: Comp, v: Ver): boolean {
  const r = cmp(v, c.ver);
  switch (c.op) {
    case "=": return r === 0;
    case ">": return r > 0;
    case ">=": return r >= 0;
    case "<": return r < 0;
    case "<=": return r <= 0;
  }
  return false;
}

function satisfies(version: any, range: any): boolean {
  const vs = String(version), rs = String(range);
  if (/[^\x00-\x7f]/.test(vs) || /[^\x00-\x7f]/.test(rs)) return false;
  const v = parseVersion(vs);
  if (!v) return false;
  for (const set of rs.split("||")) {
    const comps = parseSet(set);
    if (!comps.every(c => test(c, v))) continue;
    if (v.pre.length > 0 && !comps.some(c => c.ver.pre.length > 0 && c.ver.pre !== ZPRE && c.ver.v[0] === v.v[0] && c.ver.v[1] === v.v[1] && c.ver.v[2] === v.v[2])) continue;
    return true;
  }
  return false;
}

function order(a: any, b: any): number {
  const x = parseVersion(String(a)), y = parseVersion(String(b));
  if (!x || !y) {
    if (!x && !y) return 0;
    return x ? 1 : -1;
  }
  return cmp(x, y);
}

export const semver = { satisfies, order };

// TOML

export const TOML = {
  parse(text: any): any {
    if (text === undefined || text === null) throw new TypeError("Expected a string to parse");
    let s: string;
    if (typeof text === "string") s = text;
    else if (text instanceof ArrayBuffer || (typeof SharedArrayBuffer !== "undefined" && text instanceof SharedArrayBuffer) || ArrayBuffer.isView(text) || (typeof text === "object" && blobRecord(text))) {
      const b = text instanceof ArrayBuffer || (typeof SharedArrayBuffer !== "undefined" && text instanceof SharedArrayBuffer) ? new Uint8Array(text) : ArrayBuffer.isView(text) ? new Uint8Array(text.buffer, text.byteOffset, text.byteLength) : $blob.bytes(text);
      try {
        s = new TextDecoder("utf-8", { fatal: true }).decode(b.slice());
      } catch {
        throw new SyntaxError("TOML Parse error: Invalid UTF-8 byte sequence");
      }
    } else s = String(text);
    if (s.charCodeAt(0) === 0xfeff) s = s.slice(1);
    return tomlParse(s.toWellFormed ? s.toWellFormed() : s);
  },
  stringify: tomlStringify,
};

// escapeHTML

export function escapeHTML(v: any): string {
  if (typeof v === "symbol") throw new TypeError("Cannot convert a symbol to a string");
  const s = String(v);
  if (!/[&<>"']/.test(s)) return s;
  return s.replace(/[&<>"']/g, c => (c === "&" ? "&amp;" : c === "<" ? "&lt;" : c === ">" ? "&gt;" : c === '"' ? "&quot;" : "&#x27;"));
}

// stringWidth: the grapheme clusters' columns, ANSI escapes ignored (JS10.14: one recognizer and segmenter with sliceAnsi, ansi.ts)
export { stringWidth };

export default {
  randomUUIDv7, gzipSync, gunzipSync, deflateSync, inflateSync, zstdCompress, zstdCompressSync, zstdDecompress, zstdDecompressSync,
  semver, TOML, escapeHTML, stringWidth,
};
