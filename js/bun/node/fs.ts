// its ReadStream and WriteStream follow Node's lib/internal/fs/streams.js (nodejs/node), whose notice follows (LICENSE.md, "Node.js");
// its Utf8Stream follows lib/internal/streams/fast-utf8-stream.js, which is SonicBoom (MIT, Matteo Collina; LICENSE.md, "Third-party code of the Bun layer").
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
// node:fs (doc/js/SPEC.md §17.2's JS10.4) as Node's documentation states it (fs.md): the synchronous, callback and
// promise forms over the host's mounts (the native, node_fs.go: a write only to a read-write mount, EROFS on a
// read-only one; a path outside the mounts ENOENT, the sandbox is absent there: JSS82 (a)), Stats and Dirent, the descriptors, the constants, and the streams
// createReadStream and createWriteStream over node:stream. A callback runs after the operation, at the loop's next turn
// (setImmediate's). fs.watch, watchFile and the descriptors' vectored I/O are refused by name. Arbace's own, from the
// documentation.
import n0 from "arbace:native/fs";
import bn from "arbace:native/buffer";
import { Buffer } from "node:buffer";
import { argType, argValue, nodeError, validateFunction, validateBoolean, validateInteger, outOfRange, AbortError, getSyntheticLimit } from "arbace:layer/internal/errors";
import { EventEmitter } from "node:events";
import { normalizeEncoding } from "arbace:layer/internal/encoding";
import { Glob } from "arbace:layer/bun/glob";
import { inspect } from "arbace:layer/internal/inspect";

const g: any = globalThis;

// An error's path is the path as the caller gave it (Node's), not the guest's absolute one the native names it by: the natives
// are called through wrappers that put the given text back into the error's message, path and dest.
function resolveGiven(s: string): string {
  const parts: string[] = [];
  for (const c of (s.startsWith("/") ? s : n0.cwd() + "/" + s).split("/")) {
    if (c === "" || c === ".") continue;
    if (c === "..") parts.pop();
    else parts.push(c);
  }
  return "/" + parts.join("/");
}
function withGivenPath(e: any, args: any[]): any {
  if (!e || typeof e.message !== "string" || typeof e.path !== "string") return e;
  const strs = args.filter((a: any) => typeof a === "string" && a !== "");
  for (const field of ["path", "dest"]) {
    const guest = e[field];
    if (typeof guest !== "string") continue;
    const given = strs.find((a: string) => a !== guest && resolveGiven(a) === guest);
    if (given !== undefined) {
      e.message = e.message.split("'" + guest + "'").join("'" + given + "'");
      e[field] = given;
    }
  }
  return e;
}
const n: any = {};
for (const k of Object.getOwnPropertyNames(n0)) {
  const f = n0[k];
  n[k] = typeof f !== "function" ? f : function (...a: any[]) {
    try {
      return f(...a);
    } catch (e: any) {
      throw withGivenPath(e, a);
    }
  };
}

export const constants = Object.freeze({
  F_OK: 0, R_OK: 4, W_OK: 2, X_OK: 1,
  COPYFILE_EXCL: 1, COPYFILE_FICLONE: 2, COPYFILE_FICLONE_FORCE: 4,
  O_RDONLY: 0, O_WRONLY: 1, O_RDWR: 2, O_CREAT: 64, O_EXCL: 128, O_NOCTTY: 256, O_TRUNC: 512, O_APPEND: 1024,
  O_DIRECTORY: 65536, O_NOATIME: 262144, O_NOFOLLOW: 131072, O_SYNC: 1052672, O_DSYNC: 4096, O_DIRECT: 16384,
  O_NONBLOCK: 2048,
  S_IFMT: 61440, S_IFREG: 32768, S_IFDIR: 16384, S_IFCHR: 8192, S_IFBLK: 24576, S_IFIFO: 4096, S_IFLNK: 40960,
  S_IFSOCK: 49152, S_IRWXU: 448, S_IRUSR: 256, S_IWUSR: 128, S_IXUSR: 64, S_IRWXG: 56, S_IRGRP: 32, S_IWGRP: 16,
  S_IXGRP: 8, S_IRWXO: 7, S_IROTH: 4, S_IWOTH: 2, S_IXOTH: 1,
  UV_FS_COPYFILE_EXCL: 1, UV_FS_O_FILEMAP: 0, UV_DIRENT_UNKNOWN: 0, UV_DIRENT_FILE: 1, UV_DIRENT_DIR: 2,
  UV_DIRENT_LINK: 3, UV_DIRENT_FIFO: 4, UV_DIRENT_SOCKET: 5, UV_DIRENT_CHAR: 6, UV_DIRENT_BLOCK: 7,
});
export const { F_OK, R_OK, W_OK, X_OK } = constants;

// pathOf is a path argument as a string: a string, a String object, a Buffer (UTF-8) or a file: URL.
function pathOf(p: any, name = "path"): string {
  if (typeof p === "string") {
    if (p.includes("\u0000")) {
      throw nodeError(TypeError, "ERR_INVALID_ARG_VALUE", "The argument '" + name + "' must be a string, Uint8Array, or URL without null bytes. Received " + JSON.stringify(p).replace(/"/g, "'"));
    }
    return p;
  }
  if (p instanceof Uint8Array) return bn.decode(p, "utf8");
  // any other view, or an ArrayBuffer, as Bun's PathLike takes it: its bytes as UTF-8
  if (ArrayBuffer.isView(p)) return bn.decode(new Uint8Array(p.buffer, p.byteOffset, p.byteLength), "utf8");
  if (p instanceof ArrayBuffer) return bn.decode(new Uint8Array(p), "utf8");
  if (p instanceof String) return pathOf(p.valueOf(), name); // a String object, as Bun takes it (JS10.13)
  if (p && typeof p === "object" && typeof p.href === "string" && p.protocol !== undefined) {
    if (p.protocol !== "file:") throw nodeError(TypeError, "ERR_INVALID_URL_SCHEME", "The URL must be of scheme file");
    return decodeURIComponent(p.pathname);
  }
  throw argType(name, "of type string or an instance of Buffer or URL", p);
}

function optionsOf(o: any, def: any): any {
  if (o === undefined || o === null) return def;
  if (typeof o === "string") return { ...def, encoding: o };
  if (typeof o === "function") return def;
  if (typeof o !== "object") throw argType("options", "of type string or an instance of Object", o);
  const r = { ...def, ...o };
  for (const k of Object.keys(def)) if (r[k] === undefined || (r[k] === null && (k === "flag" || k === "mode"))) r[k] = def[k];
  return r;
}

function encodingOf(enc: any): string | null {
  if (enc === undefined || enc === null || enc === "buffer") return enc === "buffer" ? "buffer" : null;
  const e = normalizeEncoding(enc);
  if (e === undefined) {
    throw nodeError(TypeError, "ERR_INVALID_ARG_VALUE", "The argument 'encoding' is invalid encoding. Received '" + enc + "'");
  }
  return e;
}

function decodeAs(b: any, enc: string | null): any {
  if (enc === null || enc === "buffer") return b;
  return b.toString(enc);
}

function nameAs(s: string, enc: string | null): any {
  if (enc === "buffer") return Buffer.from(s);
  if (enc === null || enc === "utf8") return s;
  return Buffer.from(s, "utf8").toString(enc);
}

function bytesOf(data: any, enc?: any, name = "data"): Uint8Array {
  if (typeof data === "string") return Buffer.from(data, encodingOf(enc) ?? "utf8");
  if (ArrayBuffer.isView(data)) return new Uint8Array(data.buffer, data.byteOffset, data.byteLength);
  if (data instanceof ArrayBuffer || (typeof SharedArrayBuffer !== "undefined" && data instanceof SharedArrayBuffer)) return new Uint8Array(data);
  throw argType(name, "of type string or an instance of Buffer, TypedArray, or DataView", data);
}

function modeOf(m: any, def: number): number {
  if (m === undefined || m === null) return def;
  if (typeof m === "string") {
    if (!/^[0-7]+$/.test(m)) throw nodeError(TypeError, "ERR_INVALID_ARG_VALUE", "The argument 'mode' must be a 32-bit unsigned integer or an octal string. Received '" + m + "'");
    const v = parseInt(m, 8);
    if (v > 4294967295) throw outOfRange("mode", ">= 0 && <= 4294967295", v);
    return v;
  }
  if (typeof m !== "number") throw argType("mode", "of type number", m);
  if (!Number.isInteger(m)) throw nodeError(RangeError, "ERR_OUT_OF_RANGE", 'The value of "mode" is out of range. It must be an integer. Received ' + m);
  if (m < 0 || m > 4294967295) throw outOfRange("mode", ">= 0 && <= 4294967295", m);
  return m;
}

function isFd(p: any): boolean {
  return typeof p === "number";
}

const S_IFMT = 61440;

// Stats as Node's documentation gives it (fs.md, DEP0180): callable with or without new, the dates lazy accessors of the
// prototype (a set replaces them with an own value), the methods answering undefined for a receiver that is not an object.
const statNumbers = ["dev", "mode", "nlink", "uid", "gid", "rdev", "blksize", "ino", "size", "blocks"];
const statTimes = ["atime", "mtime", "ctime", "birthtime"];

export function Stats(this: any, dev?: any, mode?: any, nlink?: any, uid?: any, gid?: any, rdev?: any, blksize?: any, ino?: any, size?: any, blocks?: any, atimeMs?: any, mtimeMs?: any, ctimeMs?: any, birthtimeMs?: any): any {
  const self = this instanceof Stats ? this : Object.create(Stats.prototype);
  self.dev = dev; self.mode = mode; self.nlink = nlink; self.uid = uid; self.gid = gid; self.rdev = rdev;
  self.blksize = blksize; self.ino = ino; self.size = size; self.blocks = blocks;
  self.atimeMs = atimeMs; self.mtimeMs = mtimeMs; self.ctimeMs = ctimeMs; self.birthtimeMs = birthtimeMs;
  return self;
}

function modeTest(proto: any, bits: number): (this: any) => boolean | undefined {
  return function (this: any) {
    if (this === null || (typeof this !== "object" && typeof this !== "function")) return undefined;
    return (Number(this.mode) & S_IFMT) === bits;
  };
}
for (const [name, bits] of [["isFile", 32768], ["isDirectory", 16384], ["isSymbolicLink", 40960], ["isFIFO", 4096], ["isSocket", 49152], ["isCharacterDevice", 8192], ["isBlockDevice", 24576]] as [string, number][]) {
  Object.defineProperty(Stats.prototype, name, { value: modeTest(Stats.prototype, bits), writable: true, configurable: true, enumerable: false });
}
function dateAccessors(proto: any, fromMs: (ms: any) => Date) {
  for (const t of statTimes) {
    Object.defineProperty(proto, t, {
      get(this: any) {
        if (this === null || typeof this !== "object" || !(t + "Ms" in this)) return undefined;
        const d = fromMs(this[t + "Ms"]);
        Object.defineProperty(this, t, { value: d, writable: true, configurable: true, enumerable: true });
        return d;
      },
      set(this: any, v: any) {
        if (this === null || (typeof this !== "object" && typeof this !== "function")) throw nodeError(TypeError, "ERR_INVALID_THIS", "Value of \"this\" must be of type Stats");
        Object.defineProperty(this, t, { value: v, writable: true, configurable: true, enumerable: true });
      },
      configurable: true,
      enumerable: true,
    });
  }
}
dateAccessors(Stats.prototype, (ms: any) => new Date(Math.floor(Number(ms))));

export class BigIntStats {
  constructor(o?: any) {
    if (o) {
      for (const k of statNumbers) (this as any)[k] = BigInt(o[k]);
      for (const k of statTimes) {
        (this as any)[k + "Ms"] = BigInt(Math.floor(o[k + "Ms"]));
        (this as any)[k + "Ns"] = BigInt(Math.floor(o[k + "Ms"] * 1e6));
      }
    }
  }
}
for (const name of ["isFile", "isDirectory", "isSymbolicLink", "isFIFO", "isSocket", "isCharacterDevice", "isBlockDevice"]) {
  Object.defineProperty(BigIntStats.prototype, name, { value: (Stats.prototype as any)[name], writable: true, configurable: true, enumerable: false });
}
dateAccessors(BigIntStats.prototype, (ms: any) => new Date(Number(ms)));
Object.setPrototypeOf(BigIntStats.prototype, Stats.prototype);

function statsOf0(o: any): any {
  const s: any = Object.create(Stats.prototype);
  for (const k of statNumbers) s[k] = o[k];
  s.atimeMs = o.atimeMs; s.mtimeMs = o.mtimeMs; s.ctimeMs = o.ctimeMs; s.birthtimeMs = o.birthtimeMs;
  return s;
}

function statsOf(o: any, opts?: any): any {
  return opts?.bigint ? new BigIntStats(o) : statsOf0(o);
}

export class Dirent {
  name: any;
  parentPath: string;
  path: string;
  #kind: string;
  constructor(name: any, kind: string, parent: string) {
    this.name = name;
    this.parentPath = parent;
    this.path = parent;
    this.#kind = kind;
  }
  isFile(): boolean {
    return this.#kind === "file";
  }
  isDirectory(): boolean {
    return this.#kind === "dir";
  }
  isSymbolicLink(): boolean {
    return this.#kind === "link";
  }
  isFIFO(): boolean {
    return false;
  }
  isSocket(): boolean {
    return false;
  }
  isCharacterDevice(): boolean {
    return false;
  }
  isBlockDevice(): boolean {
    return false;
  }
}

// The synchronous forms.

export function existsSync(p: any): boolean {
  try {
    return n.exists(pathOf(p));
  } catch {
    return false;
  }
}

export function accessSync(p: any, mode = F_OK): void {
  n.access(pathOf(p), mode);
}

export function statSync(p: any, options?: any): any {
  try {
    return statsOf(n.stat(pathOf(p), true), options);
  } catch (e: any) {
    if (options?.throwIfNoEntry === false && e?.code === "ENOENT") return undefined;
    throw e;
  }
}

export function lstatSync(p: any, options?: any): any {
  try {
    return statsOf(n.stat(pathOf(p), false), options);
  } catch (e: any) {
    if (options?.throwIfNoEntry === false && e?.code === "ENOENT") return undefined;
    throw e;
  }
}

export function fstatSync(fd: number, options?: any): any {
  validateInteger(fd, "fd", 0, 2147483647);
  return statsOf(n.fstat(fd), options);
}

// What a whole read refuses past (Bun's allocator, bun:internal-for-testing's setSyntheticAllocationLimitForTesting; 2^32 - 1 bytes
// unset) fails as Bun's read does, ENOMEM from "read" (the path in the message when the read was of a path); a file of unknown
// length (a device, a pipe, a descriptor's rest) is read in steps whose size doubles up to a MiB, the limit checked before each
// is kept, so an endless one ends at the limit and never allocates up to it first; jsi's own bound on one data block (2^28 bytes)
// is the limit's ceiling there, past which no read could be held either.
const kReadCeiling = 2 ** 28;
function enomem(path?: string): any {
  const e: any = new Error("ENOMEM: not enough memory, read" + (path === undefined ? "" : " '" + path + "'"));
  e.errno = -12;
  e.code = "ENOMEM";
  e.syscall = "read";
  if (path !== undefined) e.path = path;
  return e;
}
function readSteps(fd: number, limit: number, path?: string, upTo: number = Infinity): any {
  const cap = Math.min(limit, kReadCeiling);
  const chunks: any[] = [];
  let total = 0;
  let size = 65536;
  for (;;) {
    const c = Buffer.alloc(size);
    const k = n.read(fd, c, -1);
    if (k === 0) break;
    // a window's end (a sliced Bun.file): the bytes up to it, the rest never read
    const take = Math.min(k, upTo - total);
    if (total + take > cap) throw enomem(path);
    total += take;
    chunks.push(take === size ? c : c.subarray(0, take));
    if (total >= upTo) break;
    if (size < 1048576) size *= 2;
  }
  return Buffer.concat(chunks);
}

// readFileBounded(p, limit, upTo): readFileSync's bytes of a path or a descriptor (no encoding, flag "r"), refused past limit bytes;
// upTo, a window's end: a file that is not a regular one (a device, a pipe) is read to it and no further
export function readFileBounded(p: any, limit: number, upTo: number = Infinity): any {
  if (isFd(p)) return readSteps(p, limit, undefined, upTo);
  const path = pathOf(p);
  let st: any;
  try {
    st = n.stat(path, true);
  } catch {
    // the open's own error is the read's (a missing path, a refused directory)
  }
  if (st !== undefined) {
    if (st.size > limit) throw enomem(path);
    const kind = Number(st.mode) & S_IFMT;
    if (kind !== 32768 && kind !== 16384) {
      const fd = openSync(path, "r");
      try {
        return readSteps(fd, limit, path, upTo);
      } finally {
        closeSync(fd);
      }
    }
  }
  return Buffer.from(n.readFile(path));
}

export function readFileSync(p: any, options?: any): any {
  if (!isFd(p)) p = pathOf(p);
  const o = optionsOf(options, { flag: "r" });
  const enc = encodingOf(o.encoding);
  if (typeof o.flag !== "number") flagsOf(o.flag);
  const limit = Math.min(getSyntheticLimit(), 4294967295);
  let b: any;
  if (isFd(p)) {
    b = readSteps(p, limit);
  } else if (typeof o.flag === "string" && o.flag !== "r" && o.flag !== "rs" && o.flag !== "sr" && o.flag !== "r+" && o.flag !== "rs+" && o.flag !== "sr+") {
    // a flag that opens for writing: a write-only one cannot read (EBADF), the others create the file as open does
    if (/^(a|ax|xa|as|sa|w|wx|xw)$/.test(o.flag)) {
      const e: any = new Error("EBADF: bad file descriptor, read");
      e.errno = -9;
      e.code = "EBADF";
      e.syscall = "read";
      throw e;
    }
    const fd = openSync(p, o.flag);
    try {
      b = readSteps(fd, limit, p);
    } finally {
      closeSync(fd);
    }
  } else b = readFileBounded(p, limit);
  return decodeAs(b, enc);
}

function writeAll(fd: number, b: Uint8Array): void {
  let off = 0;
  while (off < b.length) off += n.write(fd, b.subarray(off), -1);
}

export function writeFileSync(p: any, data: any, options?: any): void {
  // the path is the caller's at the call: read before the options' getters can change its buffer
  if (!isFd(p)) p = pathOf(p);
  const o = optionsOf(options, { encoding: "utf8", mode: 0o666, flag: "w" });
  const b = bytesOf(data, o.encoding);
  const fl = o.flag;
  if (typeof fl !== "number") flagsOf(fl);
  if (isFd(p)) return writeAll(p, b);
  if (fl === "w" || fl === "a" || fl === "wx" || fl === "xw" || fl === "ax" || fl === "xa") {
    n.writeFile(pathOf(p), b, fl, modeOf(o.mode, 0o666));
    return;
  }
  // any other flag (a number, r+, w+, rs+ ...): the file is opened as asked and the bytes written from its start (or its end)
  const fd = openSync(p, fl, modeOf(o.mode, 0o666));
  try {
    writeAll(fd, b);
  } finally {
    closeSync(fd);
  }
}

export function appendFileSync(p: any, data: any, options?: any): void {
  const o = optionsOf(options, { encoding: "utf8", mode: 0o666, flag: "a" });
  writeFileSync(p, data, o);
}

function readdirOf(dir: string, o: any): any[] {
  const enc = encodingOf(o.encoding);
  const out: any[] = [];
  const walk = (d: string, rel: string) => {
    for (const [name, kind] of n.readdir(d) as [string, string][]) {
      const r = rel ? rel + "/" + name : name;
      // the program's own constant, not the host's string of this entry: a listing of many entries keeps one of each kind
      if (o.withFileTypes) out.push(new Dirent(nameAs(name, enc), kind === "file" ? "file" : kind === "dir" ? "dir" : kind === "link" ? "link" : "other", d));
      else out.push(nameAs(r, enc));
      if (o.recursive && kind === "dir") walk(d + "/" + name, r);
      else if (o.recursive && kind === "link") {
        // Bun's walker opens a symbolic link as a directory: a loop is an error (ELOOP, the kernel's limit of 40 links), a broken
        // link or one to a file is skipped
        try {
          walk(d + "/" + name, r);
        } catch (e: any) {
          if (e?.code !== "ENOENT" && e?.code !== "ENOTDIR" && e?.code !== "EACCES" && e?.code !== "EPERM") throw e;
        }
      }
    }
  };
  walk(dir.replace(/\/+$/, "") || "/", "");
  return out;
}

export function readdirSync(p: any, options?: any): any[] {
  return readdirOf(pathOf(p), optionsOf(options, { encoding: "utf8" }));
}

export function mkdirSync(p: any, options?: any): any {
  p = pathOf(p);
  const o = typeof options === "number" || typeof options === "string" ? { mode: options } : options ?? {};
  if (o.recursive !== undefined && typeof o.recursive !== "boolean") {
    throw nodeError(TypeError, "ERR_INVALID_ARG_TYPE", 'The "recursive" property must be of type boolean, got ' + typeof o.recursive);
  }
  const r = n.mkdir(pathOf(p), !!o.recursive, modeOf(o.mode, 0o777));
  return o.recursive ? r : undefined;
}

export function rmSync(p: any, options?: any): void {
  const o = options ?? {};
  n.rm(pathOf(p), !!o.recursive, !!o.force, "");
}

export function rmdirSync(p: any, options?: any): void {
  const o = options ?? {};
  if (o.recursive) n.rm(pathOf(p), true, false, "");
  else n.rm(pathOf(p), false, false, "dir");
}

export function unlinkSync(p: any): void {
  n.rm(pathOf(p), false, false, "file");
}

export function renameSync(from: any, to: any): void {
  n.rename(pathOf(from, "oldPath"), pathOf(to, "newPath"));
}

export function copyFileSync(from: any, to: any, mode = 0): void {
  n.copyFile(pathOf(from, "src"), pathOf(to, "dest"), (mode & 1) !== 0);
}

// cp as Node's documentation states it (fs.md): dereference, errorOnExist, filter, force, mode, preserveTimestamps, recursive,
// verbatimSymlinks. A symbolic link is copied as a link, its target an absolute path (a relative one resolved against the
// directory of the source link) unless verbatimSymlinks; the destination of a file is created with the source's mode, a
// directory made with the source's mode.
function cpError(code: string, message: string, path: string, errno = 0, syscall = "cp"): any {
  const e = nodeError(Error, code, message);
  e.path = path;
  e.syscall = syscall;
  e.errno = errno;
  return e;
}

function absPath(p: string): string {
  if (p.startsWith("/")) return p;
  const cwd = n.cwd();
  return (cwd.endsWith("/") ? cwd : cwd + "/") + p;
}

function normPath(p: string): string {
  const out: string[] = [];
  for (const seg of absPath(p).split("/")) {
    if (seg === "" || seg === ".") continue;
    if (seg === "..") out.pop();
    else out.push(seg);
  }
  return "/" + out.join("/");
}

function dirnameOf(p: string): string {
  const i = p.lastIndexOf("/");
  return i <= 0 ? "/" : p.slice(0, i);
}

function cpOptions(options: any): any {
  if (options !== undefined && options !== null && typeof options !== "object") throw argType("options", "of type object", options);
  const o = { dereference: false, errorOnExist: false, force: true, preserveTimestamps: false, recursive: false, verbatimSymlinks: false, ...(options ?? {}) };
  for (const k of ["dereference", "errorOnExist", "force", "preserveTimestamps", "recursive", "verbatimSymlinks"]) validateBoolean((o as any)[k], "options." + k);
  if (o.filter !== undefined) validateFunction(o.filter, "options.filter");
  return o;
}

function cpEntry(srcArg: string, destArg: string, src: string, dest: string, o: any, top: boolean): void {
  const srcStat = o.dereference ? statSync(src) : lstatSync(src);
  const destStat = lstatSync(dest, { throwIfNoEntry: false });
  const srcIsDir = srcStat.isDirectory();
  if (destStat) {
    if (normPath(src) === normPath(dest)) {
      throw cpError("ERR_FS_CP_EINVAL", "src and dest cannot be the same " + (top ? destArg : dest), top ? destArg : dest, -22);
    }
    if (srcIsDir && !destStat.isDirectory()) {
      throw cpError("ERR_FS_CP_DIR_TO_NON_DIR", "Cannot overwrite non-directory " + dest + " with directory " + src, top ? destArg : dest, -21);
    }
    if (!srcIsDir && destStat.isDirectory()) {
      throw cpError("ERR_FS_CP_NON_DIR_TO_DIR", "Cannot overwrite directory " + dest + " with non-directory " + src, top ? destArg : dest, -20);
    }
  }
  if (srcIsDir) {
    const ns = normPath(src) + "/", nd = normPath(dest) + "/";
    if (nd.startsWith(ns)) {
      throw cpError("ERR_FS_CP_EINVAL", "Cannot copy " + src + " to a subdirectory of self " + dest, top ? destArg : dest, -22);
    }
  }
  if (o.filter && !o.filter(src, dest)) return;
  mkdirSync(dirnameOf(normPath(dest)), { recursive: true });
  if (srcIsDir) {
    if (!o.recursive) {
      throw cpError("ERR_FS_EISDIR", "Recursive option is not enabled, cannot copy a directory: " + (top ? srcArg : src), top ? srcArg : src, -21);
    }
    if (!destStat) mkdirSync(dest);
    for (const [name] of n.readdir(src) as [string, string][]) cpEntry(srcArg, destArg, src + "/" + name, dest + "/" + name, o, false);
    if (!destStat) chmodSync(dest, srcStat.mode & 0o7777);
    return;
  }
  if (srcStat.isSymbolicLink()) {
    let t: string = n.readlink(src);
    if (!o.verbatimSymlinks && !t.startsWith("/")) t = normPath(dirnameOf(normPath(src)) + "/" + t);
    if (destStat) {
      if (!o.force) {
        if (o.errorOnExist) throw cpError("ERR_FS_CP_EEXIST", "Target already exists: cp returned EEXIST (" + dest + " already exists)", top ? destArg : dest, -17);
        return;
      }
      n.rm(dest, false, false, "file");
    }
    n.symlink(t, dest);
    return;
  }
  if (!srcStat.isFile()) {
    if (srcStat.isFIFO()) throw cpError("ERR_FS_CP_FIFO_PIPE", "Cannot copy a FIFO pipe: " + src, top ? srcArg : src, -22);
    if (srcStat.isSocket()) throw cpError("ERR_FS_CP_SOCKET", "Cannot copy a socket file: " + src, top ? srcArg : src, -22);
    throw cpError("ERR_FS_CP_UNKNOWN", "Cannot copy an unknown file type: " + src, top ? srcArg : src, -22);
  }
  if (destStat) {
    if (!o.force) {
      if (o.errorOnExist) throw cpError("ERR_FS_CP_EEXIST", "Target already exists: cp returned EEXIST (" + dest + " already exists)", top ? destArg : dest, -17);
      return;
    }
    n.rm(dest, false, false, "file");
  }
  n.copyFile(src, dest, false);
  if (o.preserveTimestamps) utimesSync(dest, srcStat.atimeMs / 1000, srcStat.mtimeMs / 1000);
}

export function cpSync(from: any, to: any, options?: any): void {
  const o = cpOptions(options);
  const srcArg = pathOf(from, "src"), destArg = pathOf(to, "dest");
  cpEntry(srcArg, destArg, srcArg, destArg, o, true);
}

// an error of one syscall given as another's, at the path the caller gave (Node's realpath: lstat in JS, realpath in the native)
function asSyscall(e: any, syscall: string, given: string): any {
  if (e && typeof e.message === "string") {
    e.message = e.message.replace(/, \w+ '[^']*'$/, ", " + syscall + " '" + given + "'");
    e.syscall = syscall;
    e.path = given;
  }
  return e;
}

// Node's fs.realpathSync: from path.resolve(path), a component at a time by lstat; the host resolves it whole, and only a path
// it refuses is walked to name the component (and the lstat) that failed
function realpathJs(given: string): string {
  const abs = resolveGiven(given);
  try {
    return n.realpath(abs);
  } catch (e: any) {
    if (e?.code !== "ENOENT" && e?.code !== "ENOTDIR") throw e;
    let prefix = "";
    for (const c of abs.split("/").slice(1)) {
      prefix += "/" + c;
      try {
        n.stat(prefix, false);
      } catch (e2: any) {
        throw asSyscall(e2, "lstat", prefix);
      }
    }
    throw e;
  }
}

// realpath(3), the native variants' (fs.realpathSync.native, fs.realpath.native, fs.promises.realpath): the path is the system's
// to read, not path.resolve's: "dir/../x" goes through dir (a link's target), "file/" and "file/.." are ENOTDIR, "" is ENOENT
function realpathNative(given: string): string {
  const fail = (code: string, desc: string, errno: number): never => {
    const e: any = new Error(code + ": " + desc + ", realpath '" + given + "'");
    e.errno = errno; e.code = code; e.syscall = "realpath"; e.path = given;
    throw e;
  };
  if (given === "") return fail("ENOENT", "no such file or directory", -2);
  const parts = given.split("/");
  if (!parts.includes("..") && !given.endsWith("/")) return n.realpath(given);
  let cur = "/";
  let lexical = false; // a working directory that is gone: ".." is its name's parent, and what is left must still exist
  if (!given.startsWith("/")) {
    try {
      cur = n.realpath(n0.cwd());
    } catch {
      cur = n0.cwd();
      lexical = true;
    }
  }
  let comps = parts.filter((c) => c !== "" && c !== ".");
  const needDir = given.endsWith("/") || parts[parts.length - 1] === ".." || parts[parts.length - 1] === ".";
  let isDir = true;
  let links = 0;
  while (comps.length > 0) {
    const c = comps.shift()!;
    if (!isDir) fail("ENOTDIR", "not a directory", -20);
    if (c === "..") {
      cur = cur.slice(0, Math.max(cur.lastIndexOf("/"), 0)) || "/";
      continue;
    }
    const next = cur === "/" ? "/" + c : cur + "/" + c;
    let st: any;
    try {
      st = lstatSync(next);
    } catch (e: any) {
      throw asSyscall(e, "realpath", given);
    }
    if (st.isSymbolicLink()) {
      if (++links > 40) fail("ELOOP", "too many symbolic links encountered", -40);
      const target: string = n.readlink(next);
      if (target.startsWith("/")) cur = "/";
      comps = target.split("/").filter((x) => x !== "" && x !== ".").concat(comps);
      continue;
    }
    cur = next;
    isDir = st.isDirectory();
  }
  if (needDir && !isDir) fail("ENOTDIR", "not a directory", -20);
  if (lexical) {
    try {
      n.stat(cur, false);
    } catch (e: any) {
      throw asSyscall(e, "realpath", given);
    }
  }
  return cur;
}

export function realpathSync(p: any, options?: any): any {
  const o = optionsOf(options, { encoding: "utf8" });
  const enc = encodingOf(o.encoding);
  return nameAs(realpathJs(pathOf(p)), enc);
}
function realpathNativeSync(p: any, options?: any): any {
  const o = optionsOf(options, { encoding: "utf8" });
  const enc = encodingOf(o.encoding);
  return nameAs(realpathNative(pathOf(p)), enc);
}
realpathSync.native = realpathNativeSync;

export function readlinkSync(p: any, options?: any): any {
  const o = optionsOf(options, { encoding: "utf8" });
  const enc = encodingOf(o.encoding);
  return nameAs(n.readlink(pathOf(p)), enc);
}

export function linkSync(existing: any, dest: any): void {
  n.link(pathOf(existing, "existingPath"), pathOf(dest, "newPath"));
}

export function symlinkSync(target: any, p: any, _type?: any): void {
  n.symlink(pathOf(target, "target"), pathOf(p));
}

export function chmodSync(p: any, mode: any): void {
  n.chmod(pathOf(p), modeOf(mode, 0));
}
export const lchmodSync = undefined;

export function chownSync(p: any, _uid: number, _gid: number): void {
  n.access(pathOf(p), F_OK);
}
export function lchownSync(p: any, _uid: number, _gid: number): void {
  n.stat(pathOf(p), false);
}

export function truncateSync(p: any, len = 0): void {
  validateInteger(len, "len");
  if (len < 0) len = 0;
  if (isFd(p)) return n.ftruncate(p, len);
  n.truncate(pathOf(p), len);
}

export function ftruncateSync(fd: number, len = 0): void {
  validateInteger(len, "len");
  n.ftruncate(fd, len < 0 ? 0 : len);
}

function timeOf(t: any, name: string): number {
  if (t instanceof Date) return t.getTime();
  if (typeof t === "number") return !Number.isFinite(t) || t < 0 ? Date.now() : t * 1000;
  if (typeof t === "string" && t !== "" && !Number.isNaN(Number(t))) return Number(t) * 1000;
  throw argType(name, "of type number or an instance of Date", t);
}

export function utimesSync(p: any, atime: any, mtime: any): void {
  n.utimes(pathOf(p), timeOf(atime, "atime"), timeOf(mtime, "mtime"));
}

// the operation's name in an error (Node's: lutime, futime), the native's being the one it was written for
function named(e: any, from: string, to: string): any {
  if (e && e.syscall === from) {
    e.syscall = to;
    if (typeof e.message === "string") e.message = e.message.replace(", " + from, ", " + to);
  }
  return e;
}
export function lutimesSync(p: any, atime: any, mtime: any): void {
  try {
    utimesSync(p, atime, mtime);
  } catch (e: any) {
    throw named(e, "utime", "lutime");
  }
}

export function futimesSync(fd: number, atime: any, mtime: any): void {
  try {
    n.utimes(n.fdPath(fd), timeOf(atime, "atime"), timeOf(mtime, "mtime"));
  } catch (e: any) {
    throw named(named(e, "fstat", "futime"), "utime", "futime");
  }
}

export function mkdtempSync(prefix: any, options?: any): any {
  const o = optionsOf(options, { encoding: "utf8" });
  const enc = encodingOf(o.encoding);
  const pre = pathOf(prefix, "prefix");
  if (pre === "") {
    const e: any = new Error("EINVAL: invalid argument, mkdtemp");
    e.errno = -22;
    e.code = "EINVAL";
    e.syscall = "mkdtemp";
    throw e;
  }
  const letters = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789";
  for (let tries = 0; tries < 10000; tries++) {
    let name = pre;
    for (let i = 0; i < 6; i++) name += letters[Math.floor(Math.random() * 62)];
    try {
      n.mkdir(name, false, 0o700);
      return nameAs(name, enc);
    } catch (e: any) {
      if (e?.code === "EEXIST") continue;
      const shown = pre + "XXXXXX";
      if (e && typeof e.message === "string") e.message = e.message.replace(", mkdir '" + name + "'", ", mkdtemp '" + shown + "'");
      if (e) {
        e.syscall = "mkdtemp";
        e.path = shown;
      }
      throw e;
    }
  }
  throw new Error("EEXIST: file already exists, mkdtemp '" + pre + "XXXXXX'");
}

export function statfsSync(p: any, options?: any): any {
  const o = n.statfs(pathOf(p));
  const big = !!options?.bigint;
  const r: any = {};
  for (const k of ["type", "bsize", "blocks", "bfree", "bavail", "files", "ffree"]) r[k] = big ? BigInt(o[k]) : o[k];
  return Object.setPrototypeOf(r, StatFs.prototype);
}
export class StatFs {}
export const statfs = callbackForm(statfsSync, 2);

export async function openAsBlob(p: any, options?: any): Promise<any> {
  const b = readFileSync(p);
  return new (globalThis as any).Blob([b], { type: options?.type ?? "" });
}

const numericFlags: any = { 0: "r", 2: "r+", 577: "w", 705: "wx", 578: "w+", 706: "wx+", 1089: "a", 1217: "ax", 1090: "a+", 1218: "ax+" };

function numericFlagOf(f: number): void {
  if (!Number.isInteger(f)) throw nodeError(RangeError, "ERR_OUT_OF_RANGE", 'The value of "flags" is out of range. It must be an integer. Received ' + f);
  if (f < -2147483648 || f > 4294967295) throw outOfRange("flags", ">= -2147483648 && <= 4294967295", f);
}
function flagsOf(f: any): string {
  if (f === undefined || f === null) return "r";
  if (typeof f === "number") {
    numericFlagOf(f);
    const s = numericFlags[f];
    if (s === undefined) throw nodeError(TypeError, "ERR_INVALID_ARG_VALUE", "The argument 'flags' is invalid. Received " + f);
    return s;
  }
  if (typeof f !== "string" || !/^(r|rs|sr|r\+|rs\+|sr\+|w|wx|xw|w\+|wx\+|xw\+|a|ax|xa|as|sa|a\+|ax\+|xa\+|as\+|sa\+)$/.test(f)) {
    throw nodeError(TypeError, "ERR_INVALID_ARG_VALUE", "The argument 'flags' is invalid. Received " + inspect(f));
  }
  return f;
}

export function openSync(p: any, flags?: any, mode?: any): number {
  if (typeof flags === "number") {
    numericFlagOf(flags);
    return n.open(pathOf(p), "r", modeOf(mode, 0o666), flags + 1);
  }
  return n.open(pathOf(p), flagsOf(flags), modeOf(mode, 0o666));
}

export function closeSync(fd: number): void {
  if (typeof fd !== "number") throw argType("fd", "of type number", fd);
  n.close(fd);
}

function validFd(fd: any): number {
  validateInteger(fd, "fd", 0, 2147483647);
  return fd;
}

function validateBuffer(buffer: any, name = "buffer"): void {
  if (!ArrayBuffer.isView(buffer)) throw argType(name, "an instance of Buffer, TypedArray, or DataView", buffer);
}

export function readSync(fd: number, buffer: any, offsetOrOptions?: any, length?: number, position?: any): number {
  validFd(fd);
  validateBuffer(buffer);
  let offset = offsetOrOptions;
  if (offsetOrOptions !== null && typeof offsetOrOptions === "object") {
    ({ offset = 0, length, position = null } = offsetOrOptions);
  }
  if (offset === undefined) offset = 0;
  else validateInteger(offset, "offset", 0);
  if (length !== null && typeof length === "object") {
    // an object's length is coerced (Bun's), which may detach the buffer: then the read is refused
    length = Number(length);
    if (buffer.buffer.detached) {
      throw nodeError(TypeError, "ERR_INVALID_STATE", "Invalid state: the buffer was detached while the arguments were read");
    }
  }
  length ??= buffer.byteLength - offset;
  validateInteger(length, "length", 0);
  if (offset > buffer.byteLength) throw outOfRange("offset", ">= 0 && <= " + buffer.byteLength, offset);
  if (offset + length > buffer.byteLength) throw outOfRange("length", ">= 0 && <= " + (buffer.byteLength - offset), length);
  if (length === 0) return 0;
  const v = new Uint8Array(buffer.buffer, buffer.byteOffset + offset, length);
  const pos = position === null || position === undefined || position === -1 ? -1 : Number(position);
  return n.read(fd, v, pos);
}

// Node's GetOffset: a position counts only when it is a safe non-negative integer Number; anything else is the current offset
function positionOf(pos: any): number {
  return typeof pos === "number" && Number.isSafeInteger(pos) && pos >= 0 ? pos : -1;
}

const IOV_MAX = 1024;

function validateBuffers(buffers: any): void {
  if (!Array.isArray(buffers)) throw argType("buffers", "an instance of ArrayBufferView[]", buffers);
  for (const b of buffers) if (!ArrayBuffer.isView(b)) throw argType("buffers", "an instance of ArrayBufferView[]", buffers);
}

// viewsOf: the buffers array's elements, each read once (an element's getter runs once), validated
function viewsOf(buffers: any): any[] {
  if (!Array.isArray(buffers)) throw argType("buffers", "an instance of ArrayBufferView[]", buffers);
  const list = Array.from(buffers);
  validateBuffers(list);
  return list;
}

export function writevSync(fd: number, buffers: any, position?: any): number {
  validFd(fd);
  // every element read before any is written: one an element's getter detached meanwhile writes nothing
  buffers = viewsOf(buffers);
  let pos = positionOf(position);
  let total = 0;
  for (const b of buffers) {
    if (b.buffer.detached) continue;
    const u = new Uint8Array(b.buffer, b.byteOffset, b.byteLength);
    let off = 0;
    while (off < u.length) {
      const k = n.write(fd, u.subarray(off), pos);
      off += k;
      if (pos >= 0) pos += k;
    }
    total += u.length;
  }
  return total;
}

// readv fills at most IOV_MAX buffers, in order, and stops at the first short read (libuv's cap on POSIX)
export function readvSync(fd: number, buffers: any, position?: any): number {
  validFd(fd);
  validateBuffers(buffers);
  let pos = positionOf(position);
  let total = 0;
  for (let i = 0; i < buffers.length && i < IOV_MAX; i++) {
    const b = buffers[i];
    const u = new Uint8Array(b.buffer, b.byteOffset, b.byteLength);
    const k = n.read(fd, u, pos);
    total += k;
    if (pos >= 0) pos += k;
    if (k < u.length) break;
  }
  return total;
}

export function writeSync(fd: number, data: any, a?: any, b?: any, c?: any): number {
  validFd(fd);
  let bytes: Uint8Array, pos: any;
  if (typeof data === "string") {
    pos = a;
    bytes = Buffer.from(data, b === undefined || b === null || b === "buffer" ? "utf8" : b);
  } else {
    validateBuffer(data, "buffer");
    let offset = a, length = b;
    pos = c;
    if (a !== null && typeof a === "object") ({ offset, length, position: pos = null } = a);
    if (offset === undefined) offset = 0;
    else validateInteger(offset, "offset", 0);
    if (typeof length !== "number") length = data.byteLength - offset;
    if (offset > data.byteLength) throw outOfRange("offset", "<= " + data.byteLength, offset);
    if (length < 0) throw outOfRange("length", ">= 0", length);
    if (length > data.byteLength - offset) throw outOfRange("length", "<= " + (data.byteLength - offset), length);
    bytes = new Uint8Array(data.buffer, data.byteOffset + offset, length);
  }
  return n.write(fd, bytes, positionOf(pos));
}

export function fsyncSync(fd: number): void {
  try {
    n.fstat(fd);
  } catch (e: any) {
    if (e && e.code === "EBADF") {
      e.fd = fd;
      e.syscall = "fsync";
    }
    throw e;
  }
}
export function fdatasyncSync(fd: number): void {
  try {
    fsyncSync(fd);
  } catch (e: any) {
    if (e && e.syscall === "fsync") {
      e.syscall = "fdatasync";
      if (typeof e.message === "string") e.message = "EBADF: bad file descriptor, fdatasync";
    }
    throw e;
  }
}

export function opendirSync(p: any, options?: any): any {
  const o = optionsOf(options, { encoding: "utf8" });
  validateInteger(o.bufferSize ?? 32, "options.bufferSize", 1, 2 ** 32 - 1);
  const dir = pathOf(p);
  let entries: any[];
  try {
    entries = readdirOf(dir, { encoding: o.encoding, withFileTypes: true });
  } catch (e: any) {
    if (e?.syscall === "scandir") {
      e.syscall = "opendir";
      e.message = e.message.replace(", scandir ", ", opendir ");
    }
    throw e;
  }
  return new Dir(dir, entries);
}

const symDispose: any = (Symbol as any).dispose ?? Symbol.for("Symbol.dispose");
const symAsyncDispose: any = (Symbol as any).asyncDispose ?? Symbol.for("Symbol.asyncDispose");

export class Dir {
  path: string;
  #entries: any[];
  #closed = false;
  constructor(p: string, entries: any[]) {
    this.path = p;
    this.#entries = entries;
  }
  #check(): void {
    if (this.#closed) throw nodeError(Error, "ERR_DIR_CLOSED", "Directory handle was closed");
  }
  readSync(): any {
    this.#check();
    return this.#entries.shift() ?? null;
  }
  read(cb?: any): any {
    if (cb !== undefined) validateFunction(cb, "callback");
    this.#check();
    if (cb) {
      later(() => cb(null, this.#entries.shift() ?? null));
      return;
    }
    return Promise.resolve().then(() => this.#entries.shift() ?? null);
  }
  closeSync(): void {
    this.#check();
    this.#closed = true;
  }
  close(cb?: any): any {
    if (cb !== undefined) validateFunction(cb, "callback");
    this.#check();
    this.#closed = true;
    if (cb) {
      later(() => cb(null));
      return;
    }
    return Promise.resolve();
  }
  async *[Symbol.asyncIterator](): AsyncGenerator<any> {
    try {
      let e;
      while ((e = this.readSync()) !== null) yield e;
    } finally {
      if (!this.#closed) this.closeSync();
    }
  }
  [symDispose](): void {
    if (!this.#closed) this.closeSync();
  }
  async [symAsyncDispose](): Promise<void> {
    if (!this.#closed) this.#closed = true;
  }
}

function refused(name: string): () => never {
  return () => {
    throw nodeError(Error, "ERR_METHOD_NOT_IMPLEMENTED", "The " + name + " method is not implemented (Arbace's Bun layer, JS10.4)");
  };
}
// fs.watch (Node's documentation): an FSWatcher polling the path's entries every few milliseconds (the sandbox has no inotify):
// 'rename' for an entry that appears or goes, 'change' for one whose size or modification time moved, the listener called with
// the event and the entry's name (relative to the watched directory, a Buffer for the encoding "buffer"; a watched file is its
// own name). The first scan is the baseline, so only what happens after the call is reported.
class FSWatcher extends EventEmitter {
  #timer: any;
  #snap: Map<string, string>;
  #closed = false;
  #scan: () => Map<string, string>;
  #name: (n: string) => any;
  constructor(scan: () => Map<string, string>, name: (n: string) => any, persistent: boolean) {
    super();
    this.#scan = scan;
    this.#name = name;
    this.#snap = scan();
    this.#timer = g.setInterval(() => this.#poll(), 5);
    if (!persistent) this.#timer.unref();
  }
  #poll(): void {
    if (this.#closed) return;
    let now: Map<string, string>;
    try {
      now = this.#scan();
    } catch {
      now = new Map();
    }
    const before = this.#snap;
    this.#snap = now;
    const events: [string, string][] = [];
    for (const [k, sig] of now) {
      const old = before.get(k);
      if (old === undefined) events.push(["rename", k]);
      else if (old !== sig) events.push([old.split(":")[0] !== sig.split(":")[0] ? "rename" : "change", k]);
    }
    for (const k of before.keys()) if (!now.has(k)) events.push(["rename", k]);
    for (const [ev, k] of events) {
      if (this.#closed) return;
      this.emit("change", ev, this.#name(k));
    }
  }
  close(): void {
    if (this.#closed) return;
    this.#closed = true;
    g.clearInterval(this.#timer);
    g.queueMicrotask(() => this.emit("close"));
  }
  ref(): this {
    this.#timer.ref();
    return this;
  }
  unref(): this {
    this.#timer.unref();
    return this;
  }
}
export function watch(p: any, options?: any, listener?: any): any {
  if (typeof options === "function") {
    listener = options;
    options = undefined;
  }
  const o = optionsOf(options, { persistent: true, recursive: false, encoding: "utf8" });
  const enc = encodingOf(o.encoding);
  const path = pathOf(p);
  let st: any;
  try {
    st = statSync(path);
  } catch (e: any) {
    if (e && typeof e.message === "string") e.message = e.message.replace(/, stat '/, ", watch '");
    if (e) e.syscall = "watch";
    throw e;
  }
  const sig = (s: any) => (s.isDirectory() ? "d" : "f") + ":" + s.size + ":" + s.mtimeMs + ":" + s.ino;
  const walk = (dir: string, rel: string, into: Map<string, string>, recursive: boolean) => {
    let names: string[];
    try {
      names = readdirSync(dir) as string[];
    } catch {
      return;
    }
    for (const n of names) {
      let s: any;
      try {
        s = lstatSync(dir + "/" + n);
      } catch {
        continue;
      }
      const r = rel === "" ? n : rel + "/" + n;
      into.set(r, sig(s));
      if (recursive && s.isDirectory()) walk(dir + "/" + n, r, into, true);
    }
  };
  const base = path.split("/").filter((x: string) => x !== "").pop() ?? path;
  const scan = st.isDirectory()
    ? () => {
        const m = new Map<string, string>();
        walk(path, "", m, o.recursive === true);
        return m;
      }
    : () => {
        const m = new Map<string, string>();
        try {
          m.set(base, sig(statSync(path)));
        } catch {}
        return m;
      };
  const w = new FSWatcher(scan, (n: string) => (enc === "buffer" ? Buffer.from(n) : n), o.persistent !== false);
  if (typeof listener === "function") w.on("change", listener);
  if (o.signal) {
    const sig = o.signal;
    const onAbort = () => w.close();
    // close() releases the signal's listener at once (Bun drops its native callback there)
    const close = w.close.bind(w);
    w.close = () => {
      sig.removeEventListener("abort", onAbort);
      close();
    };
    if (sig.aborted) g.queueMicrotask(onAbort);
    else sig.addEventListener("abort", onAbort, { once: true });
  }
  return w;
}
export const watchFile = refused("fs.watchFile");
export const unwatchFile = refused("fs.unwatchFile");

// The callback forms: the operation at once, its result to the callback at the loop's next turn.

function later(f: () => void): void {
  g.setImmediate(f);
}

// held: the buffers (views or ArrayBuffers) an operation's native work holds until its result reaches the caller, pinned
// (n.pin: rt's ArrayBuffer.Pin) from the call to then: Bun keeps them attached while the work is in flight (a transfer
// copies them), released before the callback runs or the promise settles (JS11.4).
function held(bufs: any[]): () => void {
  const ab = bufs.filter((b) => ArrayBuffer.isView(b) || b instanceof ArrayBuffer);
  for (const b of ab) n0.pin(b);
  let done = false;
  return () => {
    if (done) return;
    done = true;
    for (const b of ab) n0.unpin(b);
  };
}

// The errors of argument validation are thrown by the call itself, as Node's are; the errors of the operation reach the callback.
const syncCodes = new Set([
  "ERR_INVALID_ARG_TYPE", "ERR_INVALID_ARG_VALUE", "ERR_OUT_OF_RANGE", "ERR_MISSING_ARGS", "ERR_INVALID_URL_SCHEME",
  "ERR_INVALID_FILE_URL_PATH", "ERR_INVALID_FILE_URL_HOST", "ERR_UNKNOWN_ENCODING", "ERR_INVALID_URL", "ERR_INVALID_FD",
  "ERR_INVALID_FD_TYPE",
]);

function abortOf(options: any): any {
  const sig = options !== null && typeof options === "object" ? options.signal : undefined;
  if (sig !== undefined && sig !== null && sig.aborted) return new AbortError(undefined, { cause: sig.reason });
  return undefined;
}

function callbackForm(sync: (...a: any[]) => any, arity: number, map?: (r: any) => any[], cbName = "cb", holdArg = -1): any {
  return function (...args: any[]) {
    let cb = args[args.length - 1];
    if (typeof cb !== "function") throw argType(cbName, "of type function", cb);
    args.pop();
    void arity;
    let r: any;
    let release = () => {};
    try {
      const ab = abortOf(args[args.length - 1]);
      if (ab) throw ab;
      r = sync(...args);
      if (holdArg >= 0) release = held([args[holdArg]]);
    } catch (e: any) {
      if (syncCodes.has(e?.code)) throw e;
      later(() => cb(e));
      return;
    }
    later(() => (release(), map ? cb(null, ...map(r)) : r === undefined ? cb(null) : cb(null, r)));
  };
}

export const access = callbackForm(accessSync, 2);
export const stat = callbackForm(statSync, 2);
export const lstat = callbackForm(lstatSync, 2);
export const fstat = callbackForm(fstatSync, 2);
export const readFile = callbackForm(readFileSync, 2);
export const writeFile = callbackForm(writeFileSync, 3, undefined, "cb", 1);
export const appendFile = callbackForm(appendFileSync, 3, undefined, "cb", 1);
export const readdir = callbackForm(readdirSync, 2);
export const mkdir = callbackForm(mkdirSync, 2);
export const rm = callbackForm(rmSync, 2);
export const rmdir = callbackForm(rmdirSync, 2);
export const unlink = callbackForm(unlinkSync, 1);
export const rename = callbackForm(renameSync, 2);
export const copyFile = callbackForm(copyFileSync, 3);
export const cp = callbackForm(cpSync, 3);
export const realpath: any = callbackForm(realpathSync, 2);
realpath.native = callbackForm(realpathNativeSync, 2);
export const readlink = callbackForm(readlinkSync, 2);
const symlinkCb = callbackForm(symlinkSync, 3);
// symlink(target, path[, type], callback): the 3-argument form's callback is validated; with a fourth argument Node validates
// the type alone and a callback that is no function is an ignored handler (the request's oncomplete), the link still made
export function symlink(target: any, p: any, type?: any, callback?: any): void {
  if (callback === undefined) return symlinkCb(target, p, type);
  if (type !== null && type !== undefined && type !== "dir" && type !== "file" && type !== "junction") {
    throw argValue("type", type, "must be one of: 'dir', 'file', 'junction', null, undefined");
  }
  if (typeof callback === "function") return symlinkCb(target, p, callback);
  try {
    symlinkSync(target, p, type);
  } catch (e: any) {
    if (syncCodes.has(e?.code)) throw e;
  }
}
export const link = callbackForm(linkSync, 2);
export const chmod = callbackForm(chmodSync, 2);
export const chown = callbackForm(chownSync, 3);
export const lchown = callbackForm(lchownSync, 3);
export const truncate = callbackForm(truncateSync, 2);
export const ftruncate = callbackForm(ftruncateSync, 2);
export const utimes = callbackForm(utimesSync, 3);
export const lutimes = callbackForm(lutimesSync, 3);
export const futimes = callbackForm(futimesSync, 3);
export const mkdtemp = callbackForm(mkdtempSync, 2);
export const open = callbackForm(openSync, 3);
export const close = function (fd: number, cb?: any) {
  if (cb === undefined) cb = () => {};
  return callbackForm(closeSync, 1)(fd, cb);
};
export const fsync = callbackForm(fsyncSync, 1);
export const fdatasync = callbackForm(fdatasyncSync, 1);
export const opendir = callbackForm(opendirSync, 2, undefined, "callback");

export function exists(p: any, cb: any): void {
  validateFunction(cb, "cb");
  const r = existsSync(p);
  later(() => cb(r));
}
// util.promisify(fs.exists) resolves with the boolean (the callback has no error argument), as fs.read and fs.write
// resolve with an object of their results
const promisifyCustom = Symbol.for("nodejs.util.promisify.custom");
Object.defineProperty(exists, promisifyCustom, {
  value: (p: any) => new Promise(resolve => exists(p, resolve)),
  configurable: true,
});

export function read(fd: number, buffer: any, offset?: any, length?: any, position?: any, cb?: any): void {
  const args = [...arguments];
  validFd(fd);
  cb = args.pop();
  validateFunction(cb, "cb");
  let buf = args[1];
  if (args.length <= 2 && !ArrayBuffer.isView(buf)) {
    // read(fd, [options], callback)
    const o = buf ?? {};
    if (typeof o !== "object") throw argType("options", "of type object", o);
    buf = o.buffer ?? Buffer.alloc(16384);
    args[1] = buf;
    args[2] = { offset: o.offset ?? 0, length: o.length ?? buf.byteLength - (o.offset ?? 0), position: o.position ?? null };
  }
  let k: number;
  let release = () => {};
  try {
    k = (readSync as any)(...args);
    release = held([buf]);
  } catch (e: any) {
    if (syncCodes.has(e?.code)) throw e;
    later(() => cb(e, 0, buf));
    return;
  }
  later(() => (release(), cb(null, k, buf)));
}
Object.defineProperty(read, promisifyCustom, {
  value: (...a: any[]) => new Promise((resolve, reject) => (read as any)(...a, (e: any, bytesRead: number, buffer: any) => (e ? reject(e) : resolve({ bytesRead, buffer })))),
  configurable: true,
});

export function write(fd: number, data: any, ...rest: any[]): void {
  const cb = rest.pop();
  validateFunction(cb, "cb");
  let k: number;
  let release = () => {};
  try {
    k = writeSync(fd, data, ...rest);
    release = held([data]);
  } catch (e: any) {
    if (syncCodes.has(e?.code)) throw e;
    later(() => cb(e, 0, data));
    return;
  }
  later(() => (release(), cb(null, k, data)));
}
Object.defineProperty(write, promisifyCustom, {
  value: (...a: any[]) => new Promise((resolve, reject) => (write as any)(...a, (e: any, bytesWritten: number, buffer: any) => (e ? reject(e) : resolve({ bytesWritten, buffer })))),
  configurable: true,
});

function vectorForm(sync: (fd: number, buffers: any, position?: any) => number, name: string): any {
  return function (fd: number, buffers: any, position?: any, cb?: any): void {
    if (typeof position === "function") {
      cb = position;
      position = null;
    }
    validFd(fd);
    validateBuffers(buffers);
    validateFunction(cb, "cb");
    let k: number;
    let release = () => {};
    try {
      k = sync(fd, buffers, position);
      release = held([...buffers]);
    } catch (e: any) {
      if (e && e.syscall === "read" || e?.syscall === "write") e.syscall = name;
      later(() => cb(e, 0, buffers));
      return;
    }
    later(() => (release(), cb(null, k, buffers)));
  };
}
export const readv = vectorForm(readvSync, "readv");
export const writev = vectorForm(writevSync, "writev");

// The promise forms (node:fs/promises).

function invalidState(what: string): any {
  return nodeError(Error, "ERR_INVALID_STATE", "Invalid state: " + what);
}

// A FileHandle collected without close(): its descriptor is closed, and the program told by an uncaught ERR_INVALID_STATE, as
// Node ends DEP0137. Each error is thrown by a tick of its own: one that nothing catches must not keep the others' descriptors open.
const droppedHandles = new FinalizationRegistry((held: { fd: number; path: any }) => {
  try {
    closeSync(held.fd);
  } catch {}
  const name = held.path === undefined ? "" : " (" + String(held.path) + ")";
  const e = nodeError(Error, "ERR_INVALID_STATE", "A FileHandle object was closed during garbage collection. This used to be allowed with a deprecation warning but is now considered an error. Please close FileHandle objects explicitly. File descriptor: " + held.fd + name);
  g.process.nextTick(() => {
    throw e;
  });
});

export class FileHandle extends EventEmitter {
  fd: number;
  #closing: Promise<void> | null = null;
  constructor(fd: number, path?: any) {
    super();
    this.fd = fd;
    if (fd >= 0) droppedHandles.register(this, { fd, path: typeof path === "string" ? path : undefined }, this);
  }
  close(): Promise<void> {
    if (this.#closing) return this.#closing;
    const fd = this.fd;
    this.fd = -1;
    droppedHandles.unregister(this);
    this.#closing = Promise.resolve().then(() => {
      if (fd >= 0) closeSync(fd);
      this.emit("close");
    });
    return this.#closing;
  }
  async stat(options?: any): Promise<any> {
    return fstatSync(this.fd, options);
  }
  async readFile(options?: any): Promise<any> {
    return readFileSync(this.fd, options);
  }
  async writeFile(data: any, options?: any): Promise<void> {
    const o = optionsOf(options, { encoding: "utf8" });
    if (isIterable(data)) {
      await writeIterable(this.fd, data, o);
      // the handle is used to the end: collected before, its descriptor would be closed under the writes
      void this.fd;
      return;
    }
    writeAll(this.fd, bytesOf(data, o.encoding));
  }
  async appendFile(data: any, options?: any): Promise<void> {
    return this.writeFile(data, options);
  }
  #live(sys: string): number {
    if (this.fd < 0) {
      // Bun's throwEBADFIfNecessary: a closed FileHandle's operation is a plain "Bad file descriptor" (libc's text, not libuv's)
      const e: any = new Error("Bad file descriptor");
      e.errno = -9;
      e.code = "EBADF";
      e.syscall = sys;
      throw e;
    }
    return this.fd;
  }
  readableWebStream(_options?: any): any {
    const fh = this;
    return new (globalThis as any).ReadableStream({
      async pull(c: any) {
        const b = Buffer.alloc(65536);
        const k = readSync(fh.#live("read"), b, 0, b.length, null);
        if (k === 0) c.close();
        else c.enqueue(new Uint8Array(b.buffer, b.byteOffset, k).slice());
      },
    });
  }
  async read(buffer?: any, offset?: any, length?: any, position?: any): Promise<any> {
    this.#live("read");
    if (buffer === undefined || (buffer !== null && typeof buffer === "object" && !ArrayBuffer.isView(buffer))) {
      const o = buffer ?? {};
      buffer = o.buffer ?? Buffer.alloc(16384);
      offset = o.offset ?? 0;
      length = o.length ?? buffer.byteLength - offset;
      position = o.position ?? null;
    }
    const bytesRead = readSync(this.fd, buffer, offset, length, position);
    return { bytesRead, buffer };
  }
  async write(data: any, a?: any, b?: any, c?: any): Promise<any> {
    this.#live("write");
    const bytesWritten = writeSync(this.fd, data, a, b, c);
    return { bytesWritten, buffer: data };
  }
  async readv(buffers: any, position?: any): Promise<any> {
    return { bytesRead: readvSync(this.fd, buffers, position), buffers };
  }
  async writev(buffers: any, position?: any): Promise<any> {
    return { bytesWritten: writevSync(this.fd, buffers, position), buffers };
  }
  async truncate(len = 0): Promise<void> {
    ftruncateSync(this.fd, len);
  }
  async sync(): Promise<void> {
    fsyncSync(this.fd);
  }
  async datasync(): Promise<void> {
    fsyncSync(this.fd);
  }
  async chmod(mode: any): Promise<void> {
    chmodSync(n.fdPath(this.fd), mode);
  }
  async utimes(atime: any, mtime: any): Promise<void> {
    futimesSync(this.fd, atime, mtime);
  }
  async *readLines(options?: any): AsyncGenerator<string> {
    const text: string = readFileSync(this.fd, { encoding: options?.encoding ?? "utf8" });
    const lines = text.split(/\r?\n/);
    if (lines.length && lines[lines.length - 1] === "") lines.pop();
    for (const l of lines) yield l;
  }
  createReadStream(options?: any): any {
    return createReadStream(null, { ...options, fd: this });
  }
  createWriteStream(options?: any): any {
    return createWriteStream(null, { ...options, fd: this });
  }
  // writer({ autoClose, start }): Bun's writer over the handle: write and writeSync of chunks, end (the bytes written in all),
  // fail; a writer made before close() refuses the stale descriptor (ERR_INVALID_STATE); with autoClose, end and fail close
  // the handle after the writes that are under way.
  writer(options?: any): any {
    const fh = this, fd0 = this.fd;
    let pos: number = typeof options?.start === "number" ? options.start : -1;
    const autoClose = !!options?.autoClose;
    let total = 0, done = false, inflight = 0;
    const live = () => {
      if (fh.fd !== fd0 || fd0 < 0) throw invalidState("FileHandle is closed");
      if (done) throw invalidState("the writer is closed");
    };
    const put = (chunk: any): number => {
      const b = bytesOf(chunk, "utf8");
      let off = 0;
      while (off < b.length) {
        const k = n.write(fd0, b.subarray(off), pos);
        off += k;
        if (pos >= 0) pos += k;
      }
      total += b.length;
      return b.length;
    };
    const finish = async () => {
      if (autoClose) {
        while (inflight > 0) await Promise.resolve();
        await fh.close();
      }
    };
    return {
      writeSync(chunk: any): number {
        live();
        return put(chunk);
      },
      async write(chunk: any): Promise<number> {
        live();
        inflight++;
        try {
          return put(chunk);
        } finally {
          inflight--;
        }
      },
      async end(): Promise<number> {
        done = true;
        await finish();
        return total;
      },
      endSync(): number {
        done = true;
        return total;
      },
      fail(_reason?: any): void {
        done = true;
        void finish();
      },
    };
  }
  // pull() and pullSync(): the file's bytes as an async or a synchronous iterable of chunks; made before close() they refuse
  // the stale descriptor when iterated.
  pull(options?: any): any {
    const fh = this, fd0 = this.fd, size = options?.chunkSize ?? 65536;
    return {
      async *[Symbol.asyncIterator]() {
        for (;;) {
          if (fh.fd !== fd0) throw invalidState("FileHandle is closed");
          const b = Buffer.alloc(size);
          const k = n.read(fd0, b, -1);
          if (k === 0) return;
          yield b.subarray(0, k);
        }
      },
    };
  }
  pullSync(options?: any): any {
    const fh = this, fd0 = this.fd, size = options?.chunkSize ?? 65536;
    return {
      *[Symbol.iterator]() {
        for (;;) {
          if (fh.fd !== fd0) throw invalidState("FileHandle is closed");
          const b = Buffer.alloc(size);
          const k = n.read(fd0, b, -1);
          if (k === 0) return;
          yield b.subarray(0, k);
        }
      },
    };
  }
  async [symAsyncDispose](): Promise<void> {
    return this.close();
  }
}

function isIterable(d: any): boolean {
  return d !== null && typeof d === "object" && !ArrayBuffer.isView(d) && (typeof d[Symbol.asyncIterator] === "function" || typeof d[Symbol.iterator] === "function");
}

async function writeIterable(fd: number, data: any, o: any): Promise<void> {
  for await (const chunk of data) {
    const ab = abortOf(o);
    if (ab) throw ab;
    writeAll(fd, bytesOf(chunk, o.encoding, "data"));
  }
}

// A promise form is settled at a later turn of the loop, as Bun settles it from its thread pool: a program that awaits one after
// another (a loop until an event) would starve the loop's timers and sockets were they settled at once.
const loopTurn = g.setImmediate;
const turned = (): Promise<void> => new Promise((resolve) => loopTurn(resolve));

// The promise forms: the operation after the call has returned (a microtask), so that an abort signal raised at once is seen.
function promiseForm(sync: (...a: any[]) => any, takesSignal = false): any {
  return async function (...args: any[]) {
    if (takesSignal) {
      const ab = abortOf(args[args.length - 1]);
      if (ab) throw ab;
      await null;
      const ab2 = abortOf(args[args.length - 1]);
      if (ab2) throw ab2;
    }
    try {
      return sync(...args);
    } finally {
      await turned();
    }
  };
}

async function writeFilePromise(p: any, data: any, options: any, flag: string): Promise<void> {
  // a buffer path is held while the options are read (Bun keeps it attached), then read: the path at the call
  const releasePath = held([p]);
  let o: any;
  try {
    o = optionsOf(options, { encoding: "utf8", mode: 0o666, flag });
    if (!(p instanceof FileHandle) && !isFd(p)) p = pathOf(p);
  } finally {
    releasePath();
  }
  options = o;
  const ab = abortOf(o);
  if (ab) throw ab;
  if (p instanceof FileHandle) return p.writeFile(data, o);
  if (isIterable(data)) {
    const fd = isFd(p) ? p : openSync(p, o.flag ?? flag, modeOf(o.mode, 0o666));
    try {
      await writeIterable(fd, data, o);
    } finally {
      if (!isFd(p)) closeSync(fd);
    }
    return;
  }
  const release = held([data]);
  try {
    await null;
    const ab2 = abortOf(o);
    if (ab2) throw ab2;
    return flag === "a" ? appendFileSync(p, data, options) : writeFileSync(p, data, options);
  } finally {
    release();
    await turned();
  }
}

// glob, globSync and promises.glob (JS10.13), as Node's documentation states them (fs.md): one pattern or an array of
// them, matched by Bun.Glob's matcher (bun/glob.ts) against the paths below options.cwd (process.cwd() when absent),
// relative and with "/"; the walk starts at a pattern's literal leading segments and descends no deeper than its segments
// unless it holds "**" ("a/**" matching "a" too); options.exclude, a function given the path (a Dirent with withFileTypes)
// or an array of patterns, prunes what it matches with what lies below; withFileTypes yields Dirents.
function globArgs(pattern: any, options: any): { patterns: string[]; cwd: string; exclude: any; types: boolean; follow: boolean } {
  const patterns = Array.isArray(pattern) ? pattern : [pattern];
  for (const p of patterns) if (typeof p !== "string") throw argType("pattern", "of type string or an instance of Array", pattern);
  if (options !== undefined && options !== null && typeof options !== "object") throw argType("options", "of type object", options);
  const o = options ?? {};
  const ex = o.exclude;
  if (ex !== undefined && typeof ex !== "function" && !Array.isArray(ex)) throw argType("options.exclude", "of type function or an instance of Array", ex);
  if (o.followSymlinks !== undefined && typeof o.followSymlinks !== "boolean") throw argType("options.followSymlinks", "of type boolean", o.followSymlinks);
  const cwd = o.cwd === undefined ? (globalThis as any).process.cwd() : pathOf(o.cwd, "options.cwd");
  return { patterns, cwd, exclude: ex, types: !!o.withFileTypes, follow: !!o.followSymlinks };
}

function globRun(a: ReturnType<typeof globArgs>): any[] {
  const out: any[] = [];
  const seen = new Set<string>();
  const exGlobs = Array.isArray(a.exclude) ? a.exclude.map((p: string) => new Glob(p)) : [];
  const abs = (rel: string) => (rel.startsWith("/") ? rel : rel === "" ? a.cwd : a.cwd + "/" + rel);
  const direntOf = (rel: string): any => {
    const full = abs(rel);
    const i = full.lastIndexOf("/");
    const st = lstatSync(full, { throwIfNoEntry: false });
    if (!st) return undefined;
    return new Dirent(full.slice(i + 1), st.isDirectory() ? "dir" : st.isSymbolicLink() ? "link" : "file", full.slice(0, i) || "/");
  };
  const excluded = (rel: string, d: any): boolean => {
    if (typeof a.exclude === "function") return !!a.exclude(a.types ? d ?? direntOf(rel) : rel);
    return exGlobs.some((g: any) => g.match(rel));
  };
  const add = (rel: string, d: any) => {
    if (seen.has(rel)) return;
    seen.add(rel);
    out.push(a.types ? d ?? direntOf(rel) : rel);
  };
  for (const pattern of a.patterns) {
    const segs = pattern.split("/");
    let i = 0;
    while (i < segs.length && !/[*?[\]{}!]/.test(segs[i])) i++;
    const base = segs.slice(0, i).join("/");
    if (i === segs.length) {
      if (existsSync(abs(base)) && !excluded(base, undefined)) add(base, undefined);
      continue;
    }
    const rest = segs.slice(i);
    const limit = rest.includes("**") ? Infinity : rest.length;
    const g = new Glob(pattern);
    const tail = pattern.endsWith("/**") ? new Glob(pattern.slice(0, -3)) : null;
    if (tail && base && tail.match(base) && existsSync(abs(base))) {
      if (excluded(base, undefined)) continue;
      add(base, undefined);
    }
    const walk = (dir: string, depth: number) => {
      let ents: any[];
      try {
        ents = readdirSync(abs(dir), { withFileTypes: true });
      } catch {
        return;
      }
      for (const d of ents) {
        const rel = dir ? dir + "/" + d.name : d.name;
        if (excluded(rel, d)) continue;
        if (g.match(rel) || (tail && tail.match(rel))) add(rel, d);
        let isDir = d.isDirectory();
        if (!isDir && a.follow && d.isSymbolicLink()) isDir = !!statSync(abs(rel), { throwIfNoEntry: false })?.isDirectory();
        if (isDir && depth < limit) walk(rel, depth + 1);
      }
    };
    walk(base, 1);
  }
  return out;
}

export function globSync(pattern: any, options?: any): any[] {
  return globRun(globArgs(pattern, options));
}

export function glob(pattern: any, options: any, callback?: any): void {
  if (typeof options === "function") {
    callback = options;
    options = undefined;
  }
  validateFunction(callback, "callback");
  let r: any, err: any = null;
  try {
    r = globRun(globArgs(pattern, options));
  } catch (e) {
    err = e;
  }
  later(() => (err ? callback(err) : callback(null, r)));
}

async function* globPromise(pattern: any, options?: any): AsyncGenerator<any> {
  yield* globRun(globArgs(pattern, options));
}
Object.defineProperty(globPromise, "name", { value: "glob" });

export const promises: any = {
  glob: globPromise,
  access: promiseForm(accessSync),
  exists: promiseForm(existsSync),
  fsync: promiseForm(fsyncSync),
  fdatasync: promiseForm(fdatasyncSync),
  stat: promiseForm(statSync),
  lstat: promiseForm(lstatSync),
  readFile: async (p: any, options?: any) => {
    if (p instanceof FileHandle) return p.readFile(options);
    const ab = abortOf(options);
    if (ab) throw ab;
    await null;
    const ab2 = abortOf(options);
    if (ab2) throw ab2;
    try {
      return readFileSync(p, options);
    } finally {
      await turned();
    }
  },
  writeFile: (p: any, data: any, options?: any) => writeFilePromise(p, data, options, "w"),
  appendFile: (p: any, data: any, options?: any) => (p instanceof FileHandle ? p.appendFile(data, options) : writeFilePromise(p, data, options, "a")),
  readdir: promiseForm(readdirSync),
  mkdir: promiseForm(mkdirSync),
  rm: promiseForm(rmSync),
  rmdir: promiseForm(rmdirSync),
  unlink: promiseForm(unlinkSync),
  rename: promiseForm(renameSync),
  copyFile: promiseForm(copyFileSync),
  cp: promiseForm(cpSync),
  realpath: promiseForm(realpathNativeSync),
  readlink: promiseForm(readlinkSync),
  symlink: promiseForm(symlinkSync),
  link: promiseForm(linkSync),
  chmod: promiseForm(chmodSync),
  lchmod: undefined,
  chown: promiseForm(chownSync),
  lchown: promiseForm(lchownSync),
  truncate: promiseForm(truncateSync),
  utimes: promiseForm(utimesSync),
  lutimes: promiseForm(lutimesSync),
  mkdtemp: promiseForm(mkdtempSync),
  opendir: promiseForm(opendirSync),
  statfs: promiseForm(statfsSync),
  open: promiseForm((p: any, flags?: any, mode?: any) => new FileHandle(openSync(p, flags, mode), p)),
  watch: refused("fs.promises.watch"),
  constants,
  FileHandle,
};

// The streams, over node:stream.

import * as streamNS from "node:stream";
function stream(): any {
  return streamNS;
}

// fs.ReadStream and fs.WriteStream as Node's lib/internal/fs/streams.js gives them (its documentation, fs.md): callable with
// or without new, over options.fs (open, read or write and writev, close; the module's own by default) or a FileHandle; the
// descriptor closed only when the I/O under way is done.
const kIsPerformingIO = Symbol("kIsPerformingIO");
const kIoDone = Symbol("kIoDone");
const kFs = Symbol("kFs");
const kHandle = Symbol("kHandle");

function streamFs(options: any, names: string[]): any {
  const given = options.fs;
  if (given === undefined || given === null) return fs;
  if (typeof given !== "object" && typeof given !== "function") throw argType("options.fs", "of type object", given);
  for (const k of names) {
    if (given[k] !== undefined && typeof given[k] !== "function") throw argType("options.fs." + k, "of type function", given[k]);
  }
  return given;
}

function handleOps(handle: any): any {
  return {
    read(_fd: any, buf: any, off: number, len: number, pos: any, cb: any) {
      handle.read(buf, off, len, pos).then((r: any) => cb(null, r.bytesRead, r.buffer), cb);
    },
    write(_fd: any, buf: any, off: number, len: number, pos: any, cb: any) {
      handle.write(buf, off, len, pos).then((r: any) => cb(null, r.bytesWritten, r.buffer), cb);
    },
    writev(_fd: any, bufs: any, pos: any, cb: any) {
      handle.writev(bufs, pos).then((r: any) => cb(null, r.bytesWritten, r.buffers), cb);
    },
    close(_fd: any, cb: any) {
      handle.close().then(() => cb(), cb);
    },
  };
}

function importFd(self: any, options: any, ops: string[]): void {
  let fdOpt = options.fd;
  if (typeof fdOpt === "number") {
    self.fd = fdOpt;
    self[kFs] = streamFs(options, ops);
    return;
  }
  if (fdOpt !== null && typeof fdOpt === "object" && fdOpt instanceof FileHandle) {
    if (options.fs) throw nodeError(TypeError, "ERR_METHOD_NOT_IMPLEMENTED", "The FileHandle with fs method is not implemented");
    self[kHandle] = fdOpt;
    self.fd = fdOpt.fd;
    self[kFs] = handleOps(fdOpt);
    fdOpt.on("close", () => {
      self.fd = null;
      if (!self.destroyed) self.destroy();
    });
    return;
  }
  if (fdOpt === undefined || fdOpt === null) {
    self.fd = null;
    self[kFs] = streamFs(options, ops);
    return;
  }
  throw argType("options.fd", "of type number or an instance of FileHandle", fdOpt);
}

function closeStream(self: any, err: any, cb: any): void {
  if (!self.fd) {
    cb(err);
  } else {
    self[kFs].close(self.fd, (er: any) => cb(er || err));
    self.fd = null;
  }
}

function openStream(self: any, flags: any, mode: any, cb: any): void {
  if (typeof self.fd === "number") return cb();
  self[kFs].open(self.path, flags, mode, (er: any, fd: number) => {
    if (er) {
      cb(er);
    } else {
      self.fd = fd;
      cb();
      self.emit("open", self.fd);
      self.emit("ready");
    }
  });
}

function validStartEnd(o: any, self: any): void {
  if (o.start !== undefined) validateInteger(o.start, "start", 0);
  if (o.end === undefined) o.end = Infinity;
  else if (o.end !== Infinity) {
    validateInteger(o.end, "end", 0);
    if (o.start !== undefined && o.start > o.end) {
      throw outOfRange("start", "<= \"end\" (here: " + o.end + ")", o.start);
    }
  }
  self.start = o.start;
  self.end = o.end;
  self.pos = o.start;
}

export function ReadStream(this: any, p: any, options?: any): any {
  if (!(this instanceof ReadStream)) return new (ReadStream as any)(p, options);
  const o = { ...optionsOf(options, {}) };
  if (o.highWaterMark === undefined) o.highWaterMark = 64 * 1024;
  o.autoDestroy = o.autoClose === undefined ? true : o.autoClose;
  if (o.emitClose === undefined) o.emitClose = true;
  encodingOf(o.encoding);
  importFd(this, o, ["open", "close", "read"]);
  this.path = this.fd === null || o.path !== undefined ? pathOf(this.fd === null ? p : o.path) : undefined;
  this.flags = o.flags === undefined ? "r" : o.flags;
  this.mode = o.mode === undefined ? 0o666 : o.mode;
  validStartEnd(o, this);
  this.bytesRead = 0;
  this[kIsPerformingIO] = false;
  (stream().Readable as any).call(this, o);
  return this;
}
Object.setPrototypeOf(ReadStream.prototype, stream().Readable.prototype);
Object.setPrototypeOf(ReadStream, stream().Readable);
Object.defineProperty(ReadStream.prototype, "pending", { get(this: any) { return this.fd === null; }, configurable: true });
ReadStream.prototype._construct = function (this: any, cb: any) {
  openStream(this, this.flags, this.mode, cb);
};
ReadStream.prototype._read = function (this: any, size: number) {
  let n2 = this.pos !== undefined ? Math.min(this.end - this.pos + 1, size) : Math.min(this.end - this.bytesRead + 1, size);
  if (n2 <= 0) {
    this.push(null);
    return;
  }
  const buf = Buffer.allocUnsafeSlow(n2);
  this[kIsPerformingIO] = true;
  this[kFs].read(this.fd, buf, 0, n2, this.pos, (er: any, bytesRead: number, b: any) => {
    this[kIsPerformingIO] = false;
    if (this.destroyed) {
      this.emit(kIoDone, er);
      return;
    }
    if (er) {
      this.destroy(er);
    } else if (bytesRead > 0) {
      if (this.pos !== undefined) this.pos += bytesRead;
      this.bytesRead += bytesRead;
      if (bytesRead !== b.length) {
        const dst = Buffer.allocUnsafeSlow(bytesRead);
        b.copy(dst, 0, 0, bytesRead);
        b = dst;
      }
      this.push(b);
    } else {
      this.push(null);
    }
  });
};
ReadStream.prototype._destroy = function (this: any, err: any, cb: any) {
  if (this[kIsPerformingIO]) this.once(kIoDone, (er: any) => closeStream(this, err || er, cb));
  else closeStream(this, err, cb);
};
ReadStream.prototype.close = function (this: any, cb?: any) {
  if (typeof cb === "function") stream().finished(this, cb);
  this.destroy();
};
Object.defineProperty(ReadStream.prototype, "autoClose", {
  get(this: any) {
    return this._readableState.autoDestroy;
  },
  set(this: any, v: any) {
    this._readableState.autoDestroy = v;
  },
  configurable: true,
});

export function WriteStream(this: any, p: any, options?: any): any {
  if (!(this instanceof WriteStream)) return new (WriteStream as any)(p, options);
  const o = { ...optionsOf(options, {}) };
  o.decodeStrings = true;
  o.autoDestroy = o.autoClose === undefined ? true : o.autoClose;
  if (o.emitClose === undefined) o.emitClose = true;
  if (o.encoding !== undefined && o.encoding !== null) encodingOf(o.encoding);
  importFd(this, o, ["open", "close", "write", "writev"]);
  this.path = this.fd === null || o.path !== undefined ? pathOf(this.fd === null ? p : o.path) : undefined;
  this.flags = o.flags === undefined ? "w" : o.flags;
  this.mode = o.mode === undefined ? 0o666 : o.mode;
  if (o.start !== undefined) validateInteger(o.start, "start", 0);
  this.start = o.start;
  this.pos = o.start;
  this.bytesWritten = 0;
  this[kIsPerformingIO] = false;
  (stream().Writable as any).call(this, o);
  if (o.encoding) this.setDefaultEncoding(o.encoding);
  if (!this[kFs].writev) this._writev = null;
  return this;
}
Object.setPrototypeOf(WriteStream.prototype, stream().Writable.prototype);
Object.setPrototypeOf(WriteStream, stream().Writable);
Object.defineProperty(WriteStream.prototype, "pending", { get(this: any) { return this.fd === null; }, configurable: true });
WriteStream.prototype._construct = function (this: any, cb: any) {
  openStream(this, this.flags, this.mode, cb);
};
// writeAll: the whole of the data, the rest again after a short write (the position kept as it was: undefined stays undefined)
function streamWriteAll(self: any, data: any, size: number, pos: any, cb: any, retries = 0): void {
  self[kFs].write(self.fd, data, 0, size, pos, (er: any, bytesWritten: number, buffer: any) => {
    if (er) {
      if (er.code === "EAGAIN" && retries < 1000) {
        setTimeout(() => streamWriteAll(self, data, size, pos, cb, retries + 1), 1);
        return;
      }
      return cb(er);
    }
    self.bytesWritten += bytesWritten;
    if (bytesWritten >= size || bytesWritten === undefined) return cb();
    streamWriteAll(self, data.subarray(bytesWritten), size - bytesWritten, pos !== undefined ? pos + bytesWritten : pos, cb);
    void buffer;
  });
}
WriteStream.prototype._write = function (this: any, data: any, _enc: any, cb: any) {
  this[kIsPerformingIO] = true;
  const pos = this.pos;
  if (this.pos !== undefined) this.pos += data.length;
  streamWriteAll(this, data, data.length, pos, (er: any) => {
    this[kIsPerformingIO] = false;
    if (this.destroyed) {
      cb(er);
      this.emit(kIoDone, er);
      return;
    }
    cb(er);
  });
};
WriteStream.prototype._writev = function (this: any, data: any, cb: any) {
  const len = data.length;
  const chunks = new Array(len);
  let size = 0;
  for (let i = 0; i < len; i++) {
    const chunk = data[i].chunk;
    chunks[i] = chunk;
    size += chunk.length;
  }
  this[kIsPerformingIO] = true;
  const pos = this.pos;
  if (this.pos !== undefined) this.pos += size;
  this[kFs].writev(this.fd, chunks, pos, (er: any, bytes: number) => {
    this[kIsPerformingIO] = false;
    if (this.destroyed) {
      cb(er);
      this.emit(kIoDone, er);
      return;
    }
    if (!er) this.bytesWritten += bytes;
    cb(er);
  });
};
WriteStream.prototype._destroy = function (this: any, err: any, cb: any) {
  if (this[kIsPerformingIO]) this.once(kIoDone, (er: any) => closeStream(this, err || er, cb));
  else closeStream(this, err, cb);
};
WriteStream.prototype.close = function (this: any, cb?: any) {
  if (cb) {
    if (this.closed) {
      later(cb);
      return;
    }
    this.on("close", cb);
  }
  if (!this.autoClose) this.on("finish", this.destroy);
  this.end();
};
WriteStream.prototype.destroySoon = WriteStream.prototype.end;
Object.defineProperty(WriteStream.prototype, "autoClose", {
  get(this: any) {
    return this._writableState.autoDestroy;
  },
  set(this: any, v: any) {
    this._writableState.autoDestroy = v;
  },
  configurable: true,
});

export function createReadStream(p: any, options?: any): any {
  return new (ReadStream as any)(p, options);
}

export function createWriteStream(p: any, options?: any): any {
  return new (WriteStream as any)(p, options);
}

const fs: any = {
  constants, F_OK, R_OK, W_OK, X_OK, Stats, Dirent, Dir, FileHandle,
  existsSync, accessSync, statSync, lstatSync, fstatSync, readFileSync, writeFileSync, appendFileSync, readdirSync,
  mkdirSync, rmSync, rmdirSync, unlinkSync, renameSync, copyFileSync, cpSync, realpathSync, readlinkSync, symlinkSync,
  chmodSync, chownSync, lchownSync, truncateSync, ftruncateSync, utimesSync, lutimesSync, futimesSync, mkdtempSync,
  openSync, closeSync, readSync, writeSync, linkSync, link, fsyncSync, fdatasyncSync, opendirSync, readvSync, writevSync,
  exists, access, stat, lstat, fstat, readFile, writeFile, appendFile, readdir, mkdir, rm, rmdir, unlink, rename,
  copyFile, cp, realpath, readlink, symlink, chmod, chown, lchown, truncate, ftruncate, utimes, lutimes, futimes,
  mkdtemp, open, close, fsync, fdatasync, opendir, read, write, readv, writev, watch, watchFile, unwatchFile, statfs, statfsSync, StatFs, openAsBlob, lchmodSync,
  createReadStream, createWriteStream, glob, globSync,
};
Object.defineProperty(fs, "promises", { get: () => promises, enumerable: true, configurable: true });
// every function an export of its own, named as its export (an alias of another is a function of its own)
for (const k of Object.keys(fs)) {
  const f = fs[k];
  if (typeof f !== "function" || f.name === k || k.startsWith("File")) continue;
  if (Object.getOwnPropertyDescriptor(f, "name")?.configurable !== false && !/^[A-Z]/.test(k)) {
    const w = function (this: any, ...a: any[]) {
      return f.apply(this, a);
    };
    for (const key of Reflect.ownKeys(f)) {
      if (key === "name" || key === "length" || key === "prototype") continue;
      Object.defineProperty(w, key, Object.getOwnPropertyDescriptor(f, key)!);
    }
    Object.defineProperty(w, "name", { value: k, configurable: true });
    fs[k] = w;
  }
}

// fs.Utf8Stream (Node's documentation, a port of SonicBoom): a buffered writer of UTF-8 text to a file or a descriptor, its
// writes batched into one fs.write at a time ('drain' once the buffer is empty again, 'ready' once the file is open, 'close',
// 'finish', 'error'); options dest or fd, minLength, maxLength, maxWrite, periodicFlush, sync, append, mkdir, mode, fsync,
// contentMode ("utf8" or "buffer") and fs (the functions it calls: open, write, close, mkdir, fsync and their sync forms).
class Utf8Stream extends EventEmitter {
  fd = -1;
  file: any;
  sync: boolean;
  append: boolean;
  mode: any;
  mkdir: boolean;
  fsyncOn: boolean;
  minLength: number;
  maxLength: number;
  maxWrite: number;
  writing = false;
  destroyed = false;
  contentMode: string;
  #fs: any;
  #buf: any = "";
  #len = 0;
  #pending: any = null;
  #ending = false;
  #reopening = false;
  #needDrain = false;
  #periodic: any = null;
  constructor(options: any = {}) {
    super();
    if (options === null || typeof options !== "object") throw argType("options", "of type object", options);
    const { fd, dest, minLength = 0, maxLength = 0, maxWrite = 16 * 1024, periodicFlush = 0, sync = false, append = true, mkdir = false, retryEAGAIN, fsync = false, contentMode = "utf8", mode } = options;
    void retryEAGAIN;
    if (contentMode !== "utf8" && contentMode !== "buffer") throw argValue("contentMode", contentMode, "must be one of: 'utf8', 'buffer'");
    if (fd === undefined && dest === undefined) throw nodeError(TypeError, "ERR_MISSING_ARGS", 'Either "fd" or "dest" must be specified');
    const custom = options.fs ?? {};
    this.#fs = {};
    for (const k of ["open", "openSync", "write", "writeSync", "close", "closeSync", "fsyncSync", "mkdirSync"]) this.#fs[k] = custom[k] ?? (fs as any)[k];
    this.sync = sync === true;
    this.append = append !== false;
    this.mode = mode;
    this.mkdir = mkdir === true;
    this.fsyncOn = fsync === true;
    this.minLength = minLength;
    this.maxLength = maxLength;
    this.maxWrite = maxWrite;
    this.contentMode = contentMode;
    if (contentMode === "buffer") this.#buf = [];
    this.file = dest;
    if (typeof fd === "number") {
      this.fd = fd;
      g.process.nextTick(() => this.emit("ready"));
    } else this.#open(dest);
    if (periodicFlush > 0) {
      this.#periodic = g.setInterval(() => this.flush(), periodicFlush);
      this.#periodic.unref();
    }
  }
  #open(file: any): void {
    const flags = this.append ? "a" : "w";
    const mode = this.mode ?? 0o666;
    const opened = (err: any, fd?: number) => {
      if (err) {
        this.writing = false;
        this.#reopening = false;
        if (err.code === "ENOENT" && this.mkdir && !this.#triedMkdir) {
          this.#triedMkdir = true;
          try {
            this.#fs.mkdirSync(dirnameOf(String(file)), { recursive: true });
          } catch (e) {
            this.emit("error", e);
            return;
          }
          this.#open(file);
          return;
        }
        this.emit("error", err);
        return;
      }
      const old = this.fd;
      this.fd = fd as number;
      this.file = file;
      if (this.#reopening) {
        this.#reopening = false;
        if (old >= 0 && old !== this.fd) {
          try {
            this.#fs.close(old, () => {});
          } catch {}
        }
      }
      this.emit("ready");
      if (this.destroyed) return;
      if (this.writing) return; // a write started by a 'ready' listener is in flight: its own completion announces the drain
      if (this.#len > 0 && this.#len >= this.minLength) this.#write();
      else if (this.#ending) this.#finish();
      else if (this.#needDrain || this.#len === 0) g.process.nextTick(() => {
        if (!this.writing && !this.destroyed) this.emit("drain");
      });
    };
    if (this.sync) {
      let fd: number;
      try {
        fd = this.#fs.openSync(file, flags, mode);
      } catch (e) {
        g.process.nextTick(() => opened(e));
        return;
      }
      g.process.nextTick(() => opened(null, fd));
    } else this.#fs.open(file, flags, mode, opened);
  }
  #triedMkdir = false;
  #take(): any {
    const b = this.#buf;
    if (this.contentMode === "buffer") return Buffer.concat(b as any[]);
    return b;
  }
  write(data: any): boolean {
    if (this.destroyed) throw nodeError(Error, "ERR_STREAM_DESTROYED", "Utf8Stream destroyed");
    if (this.#ending) throw nodeError(Error, "ERR_STREAM_WRITE_AFTER_END", "write after end");
    const bytes = this.contentMode === "buffer" ? (Buffer.isBuffer(data) ? data : Buffer.from(data)) : null;
    const add = bytes ? bytes.length : Buffer.byteLength(String(data));
    if (this.maxLength > 0 && this.#len + add > this.maxLength) {
      this.emit("drop", data);
      return this.#len < 16384;
    }
    if (bytes) (this.#buf as any[]).push(bytes);
    else this.#buf += String(data);
    this.#len += add;
    if (!this.writing && !this.#reopening && this.fd >= 0 && this.#len >= this.minLength) this.#write();
    const ok = this.#len < 16384;
    if (!ok) this.#needDrain = true;
    return ok;
  }
  #write(): void {
    if (this.writing || this.#len === 0 || this.fd < 0) return;
    const all = this.#take();
    let chunk: any = all;
    let rest: any = this.contentMode === "buffer" ? [] : "";
    if (this.contentMode === "buffer") {
      if (all.length > this.maxWrite) {
        chunk = all.subarray(0, this.maxWrite);
        rest = [all.subarray(this.maxWrite)];
      }
    } else if (Buffer.byteLength(all) > this.maxWrite) {
      const bb = Buffer.from(all);
      let cut = this.maxWrite;
      while (cut > 0 && (bb[cut] & 0xc0) === 0x80) cut--;
      chunk = bb.subarray(0, cut).toString();
      rest = bb.subarray(cut).toString();
    }
    this.#buf = rest;
    this.#len = this.contentMode === "buffer" ? (rest as any[]).reduce((n: number, x: any) => n + x.length, 0) : Buffer.byteLength(rest);
    this.writing = true;
    const done = (err: any, n?: number) => {
      this.writing = false;
      if (err) {
        this.#buf = this.contentMode === "buffer" ? [Buffer.from(chunk), ...(this.#buf as any[])] : chunk + this.#buf;
        this.#len = this.contentMode === "buffer" ? (this.#buf as any[]).reduce((m: number, x: any) => m + x.length, 0) : Buffer.byteLength(this.#buf);
        this.emit("error", err);
        return;
      }
      void n;
      if (this.fsyncOn) {
        try {
          this.#fs.fsyncSync(this.fd);
        } catch {}
      }
      if (this.#len > 0 && (this.#len >= this.minLength || this.#ending)) {
        this.#write();
        return;
      }
      if (this.#ending && this.#len === 0) {
        this.#finish();
        return;
      }
      if (this.#len === 0 || this.#needDrain) {
        this.#needDrain = false;
        this.emit("drain");
      }
      const p = this.#pending;
      if (p) {
        this.#pending = null;
        p();
      }
    };
    if (this.sync) {
      try {
        const n = this.#fs.writeSync(this.fd, chunk);
        done(null, n);
      } catch (e) {
        done(e);
      }
    } else this.#fs.write(this.fd, chunk, done);
  }
  flush(cb?: any): void {
    if (cb !== undefined) validateFunction(cb, "cb");
    if (this.destroyed) {
      if (cb) cb(nodeError(Error, "ERR_STREAM_DESTROYED", "Utf8Stream destroyed"));
      return;
    }
    if (this.#len === 0 && !this.writing) {
      if (cb) g.process.nextTick(cb);
      return;
    }
    if (cb) {
      const prev = this.#pending;
      this.#pending = () => {
        if (prev) prev();
        if (this.#len === 0) cb();
        else this.flush(cb);
      };
    }
    if (!this.writing) this.#write();
  }
  flushSync(): void {
    if (this.destroyed) throw nodeError(Error, "ERR_STREAM_DESTROYED", "Utf8Stream destroyed");
    if (this.fd < 0) throw nodeError(Error, "ERR_INVALID_STATE", "Invalid state: Utf8Stream is not ready");
    while (this.#len > 0) {
      const all = this.#take();
      this.#buf = this.contentMode === "buffer" ? [] : "";
      this.#len = 0;
      this.#fs.writeSync(this.fd, all);
    }
  }
  fsync(): void {
    if (this.destroyed) throw nodeError(Error, "ERR_STREAM_DESTROYED", "Utf8Stream destroyed");
    this.#fs.fsyncSync(this.fd);
  }
  reopen(file?: any): void {
    if (this.destroyed) throw nodeError(Error, "ERR_STREAM_DESTROYED", "Utf8Stream destroyed");
    if (this.#reopening || this.writing) {
      g.setTimeout(() => this.reopen(file), 20);
      return;
    }
    this.#reopening = true;
    this.#triedMkdir = false;
    this.#open(file ?? this.file);
  }
  end(): void {
    if (this.destroyed) throw nodeError(Error, "ERR_STREAM_DESTROYED", "Utf8Stream destroyed");
    if (this.#ending) return;
    this.#ending = true;
    if (this.writing) return;
    if (this.fd < 0) {
      this.once("ready", () => {});
      return;
    }
    if (this.#len > 0) this.#write();
    else this.#finish();
  }
  #finish(): void {
    if (this.#periodic) g.clearInterval(this.#periodic);
    this.emit("finish");
    this.#closeFd();
  }
  #closeFd(): void {
    const fd = this.fd;
    this.fd = -1;
    this.destroyed = true;
    const closed = () => g.process.nextTick(() => this.emit("close"));
    if (fd > 2) this.#fs.close(fd, closed);
    else closed();
  }
  destroy(): void {
    if (this.destroyed) return;
    if (this.#periodic) g.clearInterval(this.#periodic);
    this.#buf = this.contentMode === "buffer" ? [] : "";
    this.#len = 0;
    this.#closeFd();
  }
  [symDispose](): void {
    this.end();
  }
}

// The stream classes as Bun's node:fs gives them (JS11.4): accessors of the exports object, the class made on the first read
// and the accessor then replaced by it (a data property), so a require or an import that does not use one leaves it as it
// is (an import's binding reads it on its first link: the loader's lazy exports). A sealed or frozen object keeps the
// accessor, which still gives the class; an assignment then is ignored. FileReadStream and FileWriteStream are ReadStream
// and WriteStream.
for (const [k, make] of [
  ["ReadStream", () => ReadStream], ["WriteStream", () => WriteStream], ["FileReadStream", () => ReadStream],
  ["FileWriteStream", () => WriteStream], ["Utf8Stream", () => Utf8Stream],
] as [string, () => any][]) {
  const settle = (v: any) => Reflect.defineProperty(fs, k, { value: v, writable: true, enumerable: true, configurable: true });
  Object.defineProperty(fs, k, {
    enumerable: true,
    configurable: true,
    get() {
      const v = make();
      settle(v);
      return v;
    },
    set(v: any) {
      settle(v);
    },
  });
}
export default fs;
