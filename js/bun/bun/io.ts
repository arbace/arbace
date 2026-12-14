// Bun.file, Bun.write and the standard streams Bun.stdout and Bun.stderr (doc/js/SPEC.md §17.2's JS10.5; Bun.stdin is JS10.9's), as Bun's
// documentation states them (docs/runtime/file-io.mdx): a BunFile is a Blob (JS10.6's, through its seam $blob) whose bytes are
// the file's when they are asked, with text, json, bytes, arrayBuffer, stream, exists, size, type, name, lastModified, slice,
// stat, writer (a FileSink) and delete; Bun.write takes a path, a URL, a file descriptor or a BunFile, and a string, a buffer,
// a Blob, a BunFile, a Response or a Request, makes the destination's directories, and resolves to the bytes written. The file
// system is node:fs's over the mounts (JS10.4): a path outside them is refused, a write to a read-only mount is EROFS.
// Arbace's own, from the documentation.
import * as fs from "node:fs";
import { readFileBounded } from "arbace:layer/node/fs";
import * as pathMod from "node:path";
import { Buffer } from "node:buffer";
import web from "arbace:native/web";
import io from "arbace:native/bunio";
import fsn from "arbace:native/fs";

const $blob = web.get("$blob");
const BlobC = web.get("Blob");
const ResponseC = web.get("Response");
const RequestC = web.get("Request");
const ReadableStreamC = web.get("ReadableStream");
// the synthetic allocation limit (JS11.4p; the WHATWG layer's seam, bun:internal-for-testing's hook): text, json and bytes refuse a
// file past it as at the real limits, arrayBuffer does not
const allocationLimit = web.get("$syntheticAllocationLimit");
function checkLimit(bytes: Uint8Array, what: string): Uint8Array {
  if (bytes.length > allocationLimit(undefined)) {
    if (what === "bytes") throw new RangeError("Out of memory");
    const e: any = new Error(what === "json" ? "Cannot parse a JSON string longer than 2147483647 characters" : "Cannot create a string longer than 2147483647 characters");
    e.code = "ERR_STRING_TOO_LONG";
    throw e;
  }
  return bytes;
}

// the types by extension (a text type with its charset, as Bun gives them)
const mimeTypes: Record<string, string> = {
  txt: "text/plain;charset=utf-8", text: "text/plain;charset=utf-8", html: "text/html;charset=utf-8",
  htm: "text/html;charset=utf-8", css: "text/css;charset=utf-8", csv: "text/csv;charset=utf-8",
  md: "text/markdown;charset=utf-8", markdown: "text/markdown;charset=utf-8", xml: "text/xml;charset=utf-8",
  js: "text/javascript;charset=utf-8", mjs: "text/javascript;charset=utf-8", cjs: "text/javascript;charset=utf-8",
  jsx: "text/javascript;charset=utf-8", ts: "text/javascript;charset=utf-8", mts: "text/javascript;charset=utf-8",
  cts: "text/javascript;charset=utf-8", tsx: "text/javascript;charset=utf-8",
  json: "application/json;charset=utf-8", map: "application/json;charset=utf-8", toml: "application/toml",
  yaml: "text/yaml;charset=utf-8", yml: "text/yaml;charset=utf-8", wasm: "application/wasm", pdf: "application/pdf",
  zip: "application/zip", gz: "application/gzip", tar: "application/x-tar", png: "image/png", jpg: "image/jpeg",
  jpeg: "image/jpeg", gif: "image/gif", webp: "image/webp", svg: "image/svg+xml", ico: "image/vnd.microsoft.icon",
  avif: "image/avif", bmp: "image/bmp", mp3: "audio/mpeg", wav: "audio/wav", ogg: "audio/ogg", mp4: "video/mp4",
  webm: "video/webm", woff: "font/woff", woff2: "font/woff2", ttf: "font/ttf", otf: "font/otf", sh: "application/x-sh",
};

function typeOfPath(p: string): string {
  const base = p.slice(p.lastIndexOf("/") + 1);
  const dot = base.lastIndexOf(".");
  if (dot <= 0 && !(dot === 0 && base.length > 1)) return "application/octet-stream";
  return mimeTypes[base.slice(dot + 1).toLowerCase()] ?? "application/octet-stream";
}

function fileError(code: string, syscall: string, path: string): any {
  const messages: Record<string, string> = {
    ENOENT: "no such file or directory", EISDIR: "illegal operation on a directory", EACCES: "permission denied",
    EROFS: "read-only file system", ENOTDIR: "not a directory",
  };
  const e: any = new Error(code + ": " + (messages[code] ?? code) + ", " + syscall + " '" + path + "'");
  e.code = code;
  e.errno = -({ ENOENT: 2, EISDIR: 21, EACCES: 13, EROFS: 30, ENOTDIR: 20 } as any)[code] || -1;
  e.syscall = syscall;
  e.path = path;
  return e;
}

// toPath is a path given as a string, a file: URL or the bytes of a path (copied), resolved against the working directory
function toPath(p: any): string {
  if (typeof p === "string") {
    if (p.includes("\0")) {
      const e: any = new TypeError(
        "The argument 'path' must be a string, Uint8Array, or URL without null bytes. Received " + JSON.stringify(p),
      );
      e.code = "ERR_INVALID_ARG_VALUE";
      throw e;
    }
    return pathMod.resolve(p);
  }
  if (p instanceof URL || (p !== null && typeof p === "object" && typeof p.href === "string" && p.protocol === "file:")) {
    return decodeURIComponent(new URL(p.href).pathname);
  }
  if (ArrayBuffer.isView(p) || p instanceof ArrayBuffer) return pathMod.resolve(Buffer.from(p as any).toString());
  if (p !== null && typeof p === "object" && typeof (p as any).toString === "function") return pathMod.resolve(String(p));
  throw new TypeError("Expected path to be a string or URL");
}

type Rec = { kind: "path" | "fd"; path: string; fd: number; start: number; end: number; type: string; file: true; lastModified?: number };

// statToRead: a path's status as it is opened to be read: what keeps it from being opened is the open's error (JS11.4 STR), as Bun,
// which opens the file, has it
function statToRead(path: string): any {
  try {
    return fs.statSync(path);
  } catch (e: any) {
    if (e?.code === "ENOENT" || e?.code === "ENOTDIR" || e?.code === "EACCES") throw fileError(e.code, "open", path);
    throw e;
  }
}

// readWhole: the bytes of r's file (the standard input's are read through Bun.stdin, asynchronously: none here)
// Bun.file's whole read refuses what a file of 2^32 bytes or more is (ReadFileUV's ENOMEM), the synthetic limit not its bound: text,
// json and bytes judge the bytes by it after the read, arrayBuffer not at all
const bunReadLimit = 2 ** 32 - 1;
function readWhole(r: Rec): Uint8Array {
  let b: Uint8Array;
  if (r.kind === "fd") {
    if (r.fd === 0) b = new Uint8Array(0);
    else if (r.fd === 1 || r.fd === 2) b = new Uint8Array(0);
    else b = readFileBounded(r.fd, bunReadLimit, r.end);
  } else {
    if (statToRead(r.path).isDirectory()) throw fileError("EISDIR", "read", r.path);
    b = readFileBounded(r.path, bunReadLimit, r.end);
  }
  const n = b.length;
  const s = Math.min(r.start, n);
  const e = r.end === Infinity ? n : Math.min(r.end, n);
  return new Uint8Array(b.buffer, b.byteOffset + s, Math.max(0, e - s)).slice();
}

function sizeOf(r: Rec): number {
  if (r.kind === "fd") return r.fd === 0 ? (globalThis as any).Bun.stdin.size : 0;
  let n = 0;
  try {
    const st = fs.statSync(r.path);
    if (st.isDirectory()) return 0;
    n = st.size;
  } catch {
    return 0;
  }
  const s = Math.min(r.start, n);
  const e = r.end === Infinity ? n : Math.min(r.end, n);
  return Math.max(0, e - s);
}

const recs = new WeakMap<object, Rec>();

function recOf(o: any): Rec {
  const r = recs.get(o);
  if (!r) throw new TypeError("Expected a BunFile");
  return r;
}

// An error the work throws is rejected after an await with its stack taken again there (Bun rejects after its native work, so
// the error's stack holds the awaiting async functions: "at async level2"); the work itself runs at the call.
function rejectAsync(e: any): Promise<never> {
  return (async () => {
    await undefined;
    if (e !== null && typeof e === "object" && typeof (Error as any).captureStackTrace === "function") (Error as any).captureStackTrace(e);
    throw e;
  })();
}

function settle<T>(f: () => T): Promise<T> {
  try {
    return Promise.resolve(f());
  } catch (e) {
    return rejectAsync(e);
  }
}

function utf8(b: Uint8Array): string {
  return new TextDecoder().decode(b);
}

// FileSink (Bun.file(...).writer(), docs/runtime/file-io.mdx's "Incremental writing with FileSink"; JS11.4 QA): the bytes written
// are held until flush(), until they reach the high water mark (64 KiB by default) or until the end of the tick (Bun's
// auto-flush), and what is still held when the process exits is written then (after the "exit" listeners; bunio's atExit). A
// sink of a path opens its file at writer() (made with its directories) and closes it at end(); a sink of a descriptor leaves
// it open. end() and close() detach the sink: write() and flush() then throw "This FileSink has already been closed", end()
// answers undefined. A write the descriptor refuses fails the sink: flush() and end() throw that error once, and the sink is
// done (write() answers true, flush() 0, end() the bytes that reached the file). start({ path | fd | highWaterMark })
// re-points an open sink (what it holds goes to the new destination), its options checked as writer()'s: a path that is no
// path is EINVAL, a descriptor that is no number EBADF (syscall write). The class is not constructible from JS
// (ERR_ILLEGAL_CONSTRUCTOR). Arbace's own, from Bun's documentation and tests (test/js/bun/util/filesink.test.ts).
type SinkState = {
  rec: Rec; fd: number; owns: boolean; path: string; parts: Uint8Array[]; pending: number; hwm: number;
  detached: boolean; failed: any; done: boolean; written: number; scheduled: boolean; live: boolean;
  // a socket's sink (bun:internal-for-testing's createSocketPair): its writes never wait; what the socket does not take is
  // held, write() then answers the sink's one outstanding promise (wait) until a later writable turn drains it
  sock: boolean; wait: { promise: Promise<number>; resolve: (n: number) => void; reject: (e: any) => void; bytes: number } | null;
  polling: boolean; ending: boolean;
};
const sinkStates = new WeakMap<object, SinkState>();
// the sinks whose resources are held (not yet ended or closed): bun:internal-for-testing's fileSinkInternals.liveCount
let liveSinkCount = 0;
export function liveSinks(): number {
  return liveSinkCount;
}
// the sinks holding bytes, written at the process's exit; once it exits, every write goes to the file at once
const holding = new Set<SinkState>();
let exiting = false;
let exitHooked = false;
function hookExit() {
  if (exitHooked) return;
  exitHooked = true;
  io.atExit(() => {
    exiting = true;
    for (const st of [...holding]) {
      try {
        sinkFlush(st);
      } catch {}
    }
  });
}

function illegalConstructor(): any {
  const e: any = new TypeError("Illegal constructor");
  e.code = "ERR_ILLEGAL_CONSTRUCTOR";
  return e;
}
function sinkClosed(): any {
  return new TypeError('This FileSink has already been closed. A "direct" ReadableStream terminates its underlying socket once `async pull()` returns.');
}
function sysError(code: string, syscall: string): any {
  const desc: Record<string, string> = { EINVAL: "invalid argument", EBADF: "bad file descriptor" };
  const e: any = new Error(code + ": " + desc[code] + ", " + syscall);
  e.code = code;
  e.errno = -({ EINVAL: 22, EBADF: 9 } as any)[code];
  e.syscall = syscall;
  return e;
}

// sinkOptions: writer()'s and start()'s options, read once each (a getter's throw is the call's): the path (a string, a URL
// or a path's bytes; else EINVAL), the descriptor (a number; else EBADF) and the high water mark
function sinkOptions(opts: any): { path?: string; fd?: number; hwm?: number } {
  const out: { path?: string; fd?: number; hwm?: number } = {};
  if (opts === null || typeof opts !== "object") return out;
  const hwm = opts.highWaterMark;
  if (typeof hwm === "number" && hwm >= 0) out.hwm = hwm;
  const p = opts.path;
  if (p !== undefined && p !== null) {
    if (typeof p !== "string" && !(p instanceof URL) && !ArrayBuffer.isView(p)) throw sysError("EINVAL", "write");
    out.path = toPath(p);
  }
  if (out.path === undefined) {
    const fd = opts.fd;
    if (fd !== undefined && fd !== null) {
      if (typeof fd !== "number") throw sysError("EBADF", "write");
      out.fd = fd;
    }
  }
  return out;
}

function openSinkPath(p: string): number {
  fs.mkdirSync(pathMod.dirname(p), { recursive: true });
  return fs.openSync(p, "w");
}

function sinkWriteAll(st: SinkState, all: Uint8Array) {
  if (st.fd === 1 || st.fd === 2) io.write(st.fd, all);
  else {
    let off = 0;
    while (off < all.length) {
      const n = fs.writeSync(st.fd, all, off, all.length - off);
      if (n <= 0) break;
      off += n;
      st.written += n;
    }
    return;
  }
  st.written += all.length;
}

// sinkFlush: what the sink holds to its descriptor; the bytes; a refused write fails the sink and is thrown
function sinkFlush(st: SinkState): number {
  const n = st.pending;
  holding.delete(st);
  if (n === 0 || st.done) return 0;
  if (st.sock) {
    // a socket takes what it can; the rest waits for a writable turn
    const before = st.written;
    try {
      if (!sockDrain(st)) armPoll(st);
    } catch (e) {
      sinkFail(st, e);
      throw e;
    }
    return st.written - before;
  }
  const all = st.parts.length === 1 ? st.parts[0] : Buffer.concat(st.parts);
  st.parts = [];
  st.pending = 0;
  try {
    sinkWriteAll(st, all);
  } catch (e) {
    sinkFail(st, e);
    throw e;
  }
  return n;
}

// sinkWait: the sink's outstanding promise opened for BYTES, its held bytes written at the next writable turns
function sinkWait(st: SinkState, bytes: number): Promise<number> {
  let resolve!: (n: number) => void, reject!: (e: any) => void;
  const promise = new Promise<number>((y, n) => ((resolve = y), (reject = n)));
  st.wait = { promise, resolve, reject, bytes };
  armPoll(st);
  return promise;
}

function sinkFail(st: SinkState, e: any) {
  st.failed = e;
  st.done = true;
  st.parts = [];
  st.pending = 0;
  holding.delete(st);
  sinkLetGo(st);
}

// sinkLetGo: the sink's file closed (a path's) and its resources counted free
function sinkLetGo(st: SinkState) {
  holding.delete(st);
  if (st.owns && st.fd >= 0) {
    try {
      fs.closeSync(st.fd);
    } catch {}
  }
  st.owns = false;
  st.fd = -1;
  if (st.live) {
    st.live = false;
    liveSinkCount--;
  }
}

function sinkRelease(st: SinkState) {
  if (st.detached) return;
  st.detached = true;
  sinkLetGo(st);
}

// sockDrain: the held bytes written to the socket as far as it takes them; true when it took them all (a write that would
// wait, EAGAIN, leaves the rest held; any other error is thrown)
function sockDrain(st: SinkState): boolean {
  while (st.pending > 0) {
    const all = st.parts.length === 1 ? st.parts[0] : Buffer.concat(st.parts);
    let n: number;
    try {
      n = fsn.write(st.fd, all, -1);
    } catch (e: any) {
      if (e && e.code === "EAGAIN") {
        st.parts = [all];
        return false;
      }
      throw e;
    }
    st.written += n;
    st.pending -= n;
    st.parts = st.pending > 0 ? [all.subarray(n)] : [];
  }
  return true;
}

// armPoll: the sink's next writable turn (once at a time), which drains it and settles its promise
function armPoll(st: SinkState) {
  if (st.polling || st.fd < 0) return;
  st.polling = true;
  fsn.waitFd(st.fd, true, () => {
    st.polling = false;
    if (st.done || st.fd < 0) return;
    let all: boolean;
    try {
      all = sockDrain(st);
    } catch (e) {
      failWait(st, e);
      return;
    }
    if (!all) {
      armPoll(st);
      return;
    }
    const w = st.wait;
    st.wait = null;
    if (w !== null) w.resolve(w.bytes);
    if (st.ending) sinkRelease(st);
  });
}

// failWait: a socket's write failed (EPIPE: the reader left): the sink fails, its outstanding promise rejects with the error
// (once: the error is that promise's, no later call reports it again)
function failWait(st: SinkState, e: any) {
  const w = st.wait;
  st.wait = null;
  sinkFail(st, e);
  if (w !== null) {
    st.failed = undefined;
    w.reject(e);
  }
}

function stateOf(o: any): SinkState {
  const st = o !== null && typeof o === "object" ? sinkStates.get(o) : undefined;
  if (st === undefined) throw new TypeError("Expected FileSink");
  return st;
}

function FileSink(this: any): never {
  throw illegalConstructor();
}

function newFileSink(rec: Rec, opts: any): any {
  const o = sinkOptions(opts);
  const st: SinkState = {
    rec, fd: -1, owns: false, path: "", parts: [], pending: 0, hwm: o.hwm ?? 64 * 1024,
    detached: false, failed: undefined, done: false, written: 0, scheduled: false, live: true,
    sock: false, wait: null, polling: false, ending: false,
  };
  if (o.path !== undefined) {
    st.fd = openSinkPath(o.path);
    st.owns = true;
    st.path = o.path;
  } else if (o.fd !== undefined) st.fd = o.fd;
  else if (rec.kind === "fd") st.fd = rec.fd;
  else {
    st.fd = openSinkPath(rec.path);
    st.owns = true;
    st.path = rec.path;
  }
  st.sock = fsn.isSocket(st.fd);
  const sink = Object.create(FileSink.prototype);
  sinkStates.set(sink, st);
  liveSinkCount++;
  return sink;
}

function sinkMethod(name: string, fn: Function) {
  Object.defineProperty(fn, "name", { value: name });
  Object.defineProperty(FileSink.prototype, name, { value: fn, writable: true, enumerable: false, configurable: true });
}

sinkMethod("write", function (this: any, chunk: any) {
  const st = stateOf(this);
  if (st.detached) throw sinkClosed();
  const b = typeof chunk === "string" ? Buffer.from(chunk) : chunk instanceof ArrayBuffer ? new Uint8Array(chunk.slice(0)) : ArrayBuffer.isView(chunk) ? new Uint8Array(chunk.buffer.slice(chunk.byteOffset, chunk.byteOffset + chunk.byteLength)) : null;
  if (b === null) throw new TypeError("write() expects a string, ArrayBufferView, or ArrayBuffer");
  if (st.done) return true;
  if (b.length === 0) return 0;
  if (st.wait !== null) {
    // the sink is backed up: the chunk joins what it holds, and the answer is the outstanding promise
    st.parts.push(b);
    st.pending += b.length;
    st.wait.bytes += b.length;
    return st.wait.promise;
  }
  st.parts.push(b);
  st.pending += b.length;
  if (st.sock && st.pending >= st.hwm) {
    let all: boolean;
    try {
      all = sockDrain(st);
    } catch (e) {
      // a write that fails at once (the reader gone): the sink is done, the error the write's
      sinkFail(st, e);
      st.failed = undefined;
      return Promise.reject(e);
    }
    if (all) return b.length;
    return sinkWait(st, b.length);
  }
  holding.add(st);
  hookExit();
  if (st.pending >= st.hwm || exiting) {
    sinkFlush(st);
  } else if (!st.scheduled) {
    // the auto-flush at the end of the tick (Bun's deferred task); its error fails the sink, reported at end()
    st.scheduled = true;
    queueMicrotask(() => {
      st.scheduled = false;
      if (st.detached || st.done) return;
      try {
        sinkFlush(st);
      } catch {}
    });
  }
  return b.length;
});
sinkMethod("flush", function (this: any) {
  const st = stateOf(this);
  if (st.detached) throw sinkClosed();
  if (st.done) return 0;
  if (st.wait !== null) return st.wait.promise;
  let n: number;
  try {
    n = sinkFlush(st);
  } catch (e) {
    st.failed = undefined;
    throw e;
  }
  // a socket that did not take it all: the promise of the rest's writing, with the bytes this call pushed out
  return st.pending > 0 ? sinkWait(st, n) : n;
});
sinkMethod("end", function (this: any, _error?: any) {
  const st = stateOf(this);
  if (st.detached) return undefined;
  if (st.wait !== null) {
    // a backed-up socket's end answers the outstanding promise: settled once the held bytes are written (then the sink is
    // let go), or rejected with the write's error (EPIPE), which no later call reports again
    const w = st.wait;
    let all: boolean;
    try {
      all = sockDrain(st);
    } catch (e) {
      failWait(st, e);
      return w.promise;
    }
    if (all) {
      st.wait = null;
      w.resolve(w.bytes);
      sinkRelease(st);
    } else {
      st.ending = true;
      armPoll(st);
    }
    return w.promise;
  }
  if (st.done) {
    // a failure no call reported yet (the auto-flush's) is end()'s, once
    const failed = st.failed;
    st.failed = undefined;
    sinkRelease(st);
    if (failed !== undefined) throw failed;
    return st.written;
  }
  let n: number;
  try {
    n = sinkFlush(st);
  } catch (e) {
    // the failed sink stays attached and done (sinkFail let its file go): later calls behave as on a closed sink
    st.failed = undefined;
    throw e;
  }
  if (st.pending > 0) {
    // a socket that did not take it all: the sink ends once it has
    st.ending = true;
    return sinkWait(st, n);
  }
  sinkRelease(st);
  return n;
});
sinkMethod("close", function (this: any, _error?: any) {
  const st = stateOf(this);
  if (st.detached) return undefined;
  if (st.wait !== null) {
    // close() settles a backed-up socket's promise: rejected with the write's error, else with the bytes it was for
    const w = st.wait;
    try {
      sockDrain(st);
      st.wait = null;
      w.resolve(w.bytes);
    } catch (e) {
      failWait(st, e);
    }
    sinkRelease(st);
    return undefined;
  }
  try {
    if (!st.done) sinkFlush(st);
  } catch {}
  sinkRelease(st);
  return undefined;
});
sinkMethod("start", function (this: any, opts?: any) {
  const st = stateOf(this);
  if (st.detached) throw sinkClosed();
  const o = sinkOptions(opts);
  // an option's getter may have closed the sink
  if (st.detached) throw sinkClosed();
  if (o.hwm !== undefined) st.hwm = o.hwm;
  if (st.done) return undefined;
  if (o.path !== undefined) {
    // start() opens the new path as it is (no directories made: a missing one is the open's ENOENT)
    const fd = fs.openSync(o.path, "w");
    if (st.owns && st.fd >= 0) fs.closeSync(st.fd);
    st.fd = fd;
    st.owns = true;
    st.path = o.path;
  } else if (o.fd !== undefined) {
    if (st.owns && st.fd >= 0) fs.closeSync(st.fd);
    st.fd = o.fd;
    st.owns = false;
    st.path = "";
    st.sock = fsn.isSocket(st.fd);
  }
  return undefined;
});
sinkMethod("ref", function (this: any) {
  stateOf(this);
});
sinkMethod("unref", function (this: any) {
  stateOf(this);
});
Object.defineProperty(FileSink.prototype, Symbol.toStringTag, { value: "FileSink", configurable: true });

const BunFileProto: any = Object.create(BlobC.prototype);

function method(name: string, fn: Function) {
  Object.defineProperty(fn, "name", { value: name });
  Object.defineProperty(BunFileProto, name, { value: fn, writable: true, enumerable: false, configurable: true });
}

function getter(name: string, fn: Function) {
  Object.defineProperty(BunFileProto, name, { get: fn as any, enumerable: false, configurable: true });
}

// socketAll: a socket's bytes to its end, when REC is one of the guest's descriptors that is a socket (as its stream reads it),
// else undefined
function socketAll(rec: Rec, file: any): Promise<Uint8Array> | undefined {
  if (rec.kind !== "fd" || rec.fd <= 2 || !fsn.isSocket(rec.fd)) return undefined;
  return (async () => {
    const parts: Uint8Array[] = [];
    const reader = file.stream().getReader();
    for (;;) {
      const r = await reader.read();
      if (r.done) break;
      parts.push(r.value);
    }
    const all = Buffer.concat(parts);
    return new Uint8Array(all.buffer, all.byteOffset, all.byteLength);
  })();
}

function makeFile(rec: Rec): any {
  const o = Object.create(BunFileProto);
  recs.set(o, rec);
  $blob.define(o, {
    get bytes() {
      try {
        return readWhole(rec);
      } catch {
        return new Uint8Array(0);
      }
    },
    get type() {
      return rec.type;
    },
    // the name a structured clone keeps (JS11.4s): a path's, as Bun's File store serializes it
    get bunName() {
      return rec.kind === "fd" ? undefined : rec.path;
    },
    file: true,
  });
  return o;
}

getter("size", function (this: any) {
  return sizeOf(recOf(this));
});
getter("type", function (this: any) {
  return recOf(this).type;
});
getter("name", function (this: any) {
  const r = recOf(this);
  return r.kind === "fd" ? r.fd : r.path;
});
getter("lastModified", function (this: any) {
  const r = recOf(this);
  if (r.kind === "fd") return 0;
  try {
    return Math.trunc(fs.statSync(r.path).mtimeMs);
  } catch {
    return 0;
  }
});
method("text", function (this: any) {
  const r = recOf(this);
  if (r.kind === "fd" && r.fd === 0) return (globalThis as any).Bun.stdin.text();
  const sock = socketAll(r, this);
  if (sock !== undefined) return sock.then(b => utf8(checkLimit(b, "text")));
  return settle(() => utf8(checkLimit(readWhole(r), "text")));
});
method("json", function (this: any) {
  const r = recOf(this);
  if (r.kind === "fd" && r.fd === 0) return (globalThis as any).Bun.stdin.json();
  const parse = (b: Uint8Array) => {
    let s = utf8(checkLimit(b, "json"));
    if (s.charCodeAt(0) === 0xfeff) s = s.slice(1);
    // an empty file (or a BOM alone) is no JSON, in Bun's words (bun-file.test.ts)
    if (s === "") throw new SyntaxError("Unexpected end of JSON input");
    return JSON.parse(s);
  };
  const sock = socketAll(r, this);
  return sock !== undefined ? sock.then(parse) : settle(() => parse(readWhole(r)));
});
method("bytes", function (this: any) {
  const r = recOf(this);
  if (r.kind === "fd" && r.fd === 0) return (globalThis as any).Bun.stdin.bytes();
  return socketAll(r, this) ?? settle(() => checkLimit(readWhole(r), "bytes"));
});
method("arrayBuffer", function (this: any) {
  const r = recOf(this);
  if (r.kind === "fd" && r.fd === 0) return (globalThis as any).Bun.stdin.arrayBuffer();
  const sock = socketAll(r, this);
  return sock !== undefined ? sock.then(b => b.slice().buffer) : settle(() => readWhole(r).buffer);
});
method("stream", function (this: any) {
  const r = recOf(this);
  if (r.kind === "fd" && r.fd === 0) return (globalThis as any).Bun.stdin.stream();
  // a socket's stream reads it as its bytes arrive, to its end (a read that would wait waits for a readable turn)
  if (r.kind === "fd" && r.fd > 2 && fsn.isSocket(r.fd)) {
    const buf = new Uint8Array(64 * 1024);
    return new ReadableStreamC({
      pull(c: any) {
        return new Promise<void>((resolve, reject) => {
          const tryRead = () => {
            let n: number;
            try {
              n = fsn.read(r.fd, buf, -1);
            } catch (e: any) {
              if (e && e.code === "EAGAIN") return void fsn.waitFd(r.fd, false, tryRead);
              return void reject(e);
            }
            if (n === 0) c.close();
            else c.enqueue(buf.slice(0, n));
            resolve();
          };
          tryRead();
        });
      },
    });
  }
  // a file that is no regular one (a device, a pipe: /dev/zero has no end) is streamed in chunks as the reader asks, each pull one
  // chunk (the backpressure), the descriptor closed at the end or when the stream is cancelled; a window (slice) ends it
  if (r.kind === "path" || (r.kind === "fd" && r.fd > 2)) {
    let st: any;
    try {
      st = r.kind === "fd" ? fs.fstatSync(r.fd) : fs.statSync(r.path);
    } catch {}
    if (st !== undefined && !st.isFile() && !st.isDirectory()) {
      let sfd = -1;
      let skipped = 0;
      let given = 0;
      const buf = new Uint8Array(64 * 1024);
      const done = () => {
        if (sfd >= 0 && r.kind === "path") fs.closeSync(sfd);
        sfd = -1;
      };
      const dev = new ReadableStreamC({
        type: "bytes",
        pull(c: any) {
          if (sfd < 0) sfd = r.kind === "fd" ? r.fd : fs.openSync(r.path, "r");
          for (;;) {
            const want = Math.min(buf.length, r.end === Infinity ? buf.length : r.end - r.start - given);
            if (want <= 0) {
              done();
              c.close();
              return;
            }
            const k = fsn.read(sfd, skipped < r.start ? buf.subarray(0, Math.min(buf.length, r.start - skipped)) : buf.subarray(0, want), -1);
            if (k === 0) {
              done();
              c.close();
              return;
            }
            if (skipped < r.start) {
              skipped += k;
              continue;
            }
            given += k;
            c.enqueue(buf.slice(0, k));
            return;
          }
        },
        cancel() {
          done();
        },
      });
      $blob.fromStream(dev, this);
      return dev;
    }
  }
  let bytes: Uint8Array | null = null;
  let off = 0;
  const out = new ReadableStreamC({
    type: "bytes",
    pull(c: any) {
      if (bytes === null) bytes = readWhole(r);
      if (off >= bytes.length) {
        c.close();
        return;
      }
      const n = Math.min(65536, bytes.length - off);
      c.enqueue(bytes.slice(off, off + n));
      off += n;
    },
  });
  // a path that cannot be opened is getReader()'s error (streams.test.js, "ReadableStream for File errors")
  if (r.kind === "path") streamOpens(out, () => void statToRead(r.path));
  // the stream is this file's: a body over it keeps the file's type (fetch's bodies, the server's Content-Type)
  $blob.fromStream(out, this);
  return out;
});
method("exists", function (this: any) {
  const r = recOf(this);
  return settle(() => {
    if (r.kind === "fd") return true;
    try {
      return !fs.statSync(r.path).isDirectory();
    } catch {
      return false;
    }
  });
});
method("stat", function (this: any) {
  const r = recOf(this);
  return settle(() => (r.kind === "fd" ? fs.fstatSync(r.fd) : fs.statSync(r.path)));
});
method("delete", function (this: any) {
  const r = recOf(this);
  return settle(() => {
    if (r.kind === "fd") throw new TypeError("Cannot delete a file descriptor");
    fs.unlinkSync(r.path);
    return undefined;
  });
});
method("unlink", BunFileProto.delete);
method("writer", function (this: any, opts?: any) {
  return newFileSink(recOf(this), opts);
});
method("write", function (this: any, data: any, opts?: any) {
  // JS11.4o: options.type, a string, becomes the file's type lowercased (one with a character outside printable ASCII ignored)
  const t = opts !== null && typeof opts === "object" ? opts.type : undefined;
  if (t !== undefined) {
    if (typeof t !== "string") {
      const e: any = new TypeError("Expected options.type to be a string for 'write'.");
      e.code = "ERR_INVALID_ARG_TYPE";
      return Promise.reject(e);
    }
    const n = blobType(t);
    if (n !== undefined) recOf(this).type = n;
  }
  return write(this, data, opts);
});
// blobType: a Blob's type as the File API normalizes it (lowercased), undefined for one with a character outside 0x20-0x7E
function blobType(t: string): string | undefined {
  for (let i = 0; i < t.length; i++) {
    const c = t.charCodeAt(i);
    if (c < 0x20 || c > 0x7e) return undefined;
  }
  return t.toLowerCase();
}
method("slice", function (this: any, begin?: any, end?: any, type?: any) {
  const r = recOf(this);
  if (typeof begin === "string") {
    type = begin;
    begin = undefined;
  } else if (typeof end === "string") {
    type = end;
    end = undefined;
  }
  // JS11.4o: a bound that is not a number is no bound (a symbol, an object, null), as Bun's slice takes it
  if (typeof begin !== "number") begin = undefined;
  if (typeof end !== "number") end = undefined;
  const len = r.end === Infinity ? Infinity : r.end - r.start;
  const rel = (v: any, d: number) => {
    if (v === undefined) return d;
    let x = Math.trunc(Number(v)) || 0;
    if (x < 0) {
      if (len === Infinity) {
        const n = sizeOf({ ...r, start: 0, end: Infinity });
        x = Math.max(n - r.start + x, 0);
      } else x = Math.max(len + x, 0);
    }
    return Math.min(x, len);
  };
  const s = rel(begin, 0);
  const e = rel(end, len);
  return makeFile({ ...r, start: r.start + s, end: e === Infinity ? Infinity : r.start + Math.max(s, e), type: typeof type === "string" ? (blobType(type) ?? "") : r.type });
});
Object.defineProperty(BunFileProto, Symbol.toStringTag, { value: "Blob", configurable: true });
// JS11.4 INSPECT: whether the BunFile has a size to print in an inspected Response or Request: not a file that is not there, nor
// a directory
Object.defineProperty(BunFileProto, Symbol.for("arbace.bunfile.sized"), {
  value: function (this: any) {
    const r = recs.get(this);
    if (!r || r.kind !== "path") return true;
    try {
      return !fs.statSync(r.path).isDirectory();
    } catch {
      return false;
    }
  },
  configurable: true,
});
// JS10.15: fetch's check of a BunFile body (the serve glue's bunFileCheck): the ENOENT a missing file's open gives, else null,
// so that fetch rejects before the request and the network, as Bun's does
Object.defineProperty(BunFileProto, Symbol.for("arbace.bunfile.check"), {
  value: function (this: any) {
    const r = recs.get(this);
    if (!r || r.kind !== "path") return null;
    try {
      fs.statSync(r.path);
      return null;
    } catch (e: any) {
      return e && e.code === "ENOENT" ? fileError("ENOENT", "open", r.path) : null;
    }
  },
  configurable: true,
});

// JS11.4 K2: fetch's body over a BunFile reads the file when the body is read (arbace.bunfile.read): its bytes, an error for what
// it cannot read (a directory, a descriptor not open), null for a standard stream (which the body reads as it does)
Object.defineProperty(BunFileProto, Symbol.for("arbace.bunfile.read"), {
  value: function (this: any) {
    const r = recs.get(this);
    if (!r || (r.kind === "fd" && r.fd >= 0 && r.fd <= 2)) return null;
    return readWhole(r);
  },
  configurable: true,
});

// JS11.4 QB1: Bun.serve's answer from a path's file (the serve glue's bunFileServe): the file open for reading, {size, offset, length
// (the slice held to it), mtime in milliseconds, whole (no slice), read(at, n), close()}; null for what cannot be opened and for a
// directory, false for any other that is no regular file (a FIFO, a device), undefined for a descriptor's file
Object.defineProperty(BunFileProto, Symbol.for("arbace.bunfile.serve"), {
  value: function (this: any) {
    const r = recs.get(this);
    if (!r || r.kind !== "path") return undefined;
    let fd = -1, st: any;
    try {
      st = fs.statSync(r.path);
      if (st.isDirectory()) return null;
      if (!st.isFile()) return false;
      fd = fs.openSync(r.path, "r");
      st = fs.fstatSync(fd);
    } catch {
      if (fd >= 0) fs.closeSync(fd);
      return null;
    }
    const size = st.size;
    const offset = Math.min(r.start, size);
    const length = Math.max(0, Math.min(r.end, size) - offset);
    let open = true;
    return {
      size, offset, length, mtime: st.mtimeMs, whole: r.start === 0 && (r.end === Infinity || r.end === size),
      read(at: number, n: number): Uint8Array {
        const b = new Uint8Array(n);
        let got = 0;
        while (got < n) {
          const k = fs.readSync(fd, b, got, n - got, at + got);
          if (k === 0) return b.subarray(0, got);
          got += k;
        }
        return b;
      },
      close() {
        if (open) fs.closeSync(fd);
        open = false;
      },
    };
  },
  configurable: true,
});

// JS11.4h: Bun.serve's directory routes (docs/runtime/http/routing.mdx, routes: { "/static/*": { dir } }), the serve glue's two
// hooks on the BunFile of the route's directory. dirCheck: the directory must exist (its stat's error, ENOENT, else ENOTDIR).
Object.defineProperty(BunFileProto, Symbol.for("arbace.bunfile.dirCheck"), {
  value: function (this: any) {
    const r = recOf(this);
    if (!fs.statSync(r.path).isDirectory()) throw fileError("ENOTDIR", "open", r.path);
  },
  configurable: true,
});
// dirServe: a GET's or a HEAD's answer from the directory. PATH is the request-target's path as it came (not decoded),
// PREFIX the route's path less its "*" ("/static/"), QUERY the target's query (or ""), OWNS(decoded path) whether the router
// would give that path to this route. A segment that is empty, "." or "..", that encodes "/", "\" or NUL, or that decodes to one
// of those, is a 404: the path served is the one routed. A directory without its trailing slash is a 301 to the slash form (the
// query kept), with one its index.html; a regular file with a trailing slash is a 404, as is a target outside the directory
// once its links are resolved. The answer carries Last-Modified, a weak ETag (W/"SIZE-MTIME" in hex) and Accept-Ranges: bytes;
// If-None-Match (weak comparison) and else If-Modified-Since give a 304 (RFC 9110 §13.1.2, §13.1.3); a single Range "bytes=A-B",
// "A-" or "-N" a 206 or a 416 (§14), If-Range taking the date alone, since a weak tag never matches it (§13.1.5).
Object.defineProperty(BunFileProto, Symbol.for("arbace.bunfile.dirServe"), {
  value: function (this: any, rawPath: string, prefix: string, query: string, method: string, headers: any, owns: (p: string) => boolean) {
    const root = recOf(this).path;
    const answer = (status: number, h?: Record<string, string>, body?: any) => new ResponseC(body === undefined ? null : body, { status, headers: h });
    const notFound = () => answer(404);
    if (method !== "GET" && method !== "HEAD") return answer(405, { allow: "GET, HEAD" });
    const q = query === "" ? "" : "?" + query;
    if (rawPath + "/" === prefix) return answer(301, { location: prefix + q });
    if (!rawPath.startsWith(prefix)) return notFound();
    const rest = rawPath.slice(prefix.length);
    const trailing = rest === "" || rest.endsWith("/");
    const raw = rest === "" ? [] : (trailing ? rest.slice(0, -1) : rest).split("/");
    const segs: string[] = [];
    for (const s of raw) {
      if (s === "" || s === "." || s === ".." || /%(2f|5c|00)/i.test(s)) return notFound();
      let d: string;
      try {
        d = decodeURIComponent(s);
      } catch {
        return notFound();
      }
      if (d === "" || d === "." || d === ".." || /[\/\\\0]/.test(d)) return notFound();
      segs.push(d);
    }
    if (segs.length > 0 && !owns(prefix + segs.join("/") + (trailing ? "/" : ""))) return notFound();
    let full = pathMod.join(root, ...segs);
    let st: any;
    try {
      st = fs.statSync(full);
      const top = fs.realpathSync(root);
      const real = fs.realpathSync(full);
      if (real !== top && !real.startsWith(top.endsWith("/") ? top : top + "/")) return notFound();
      if (st.isDirectory()) {
        if (!trailing) return answer(301, { location: rawPath + "/" + q });
        full = pathMod.join(full, "index.html");
        st = fs.statSync(full);
      } else if (trailing) return notFound();
      if (!st.isFile()) return notFound();
    } catch {
      return notFound();
    }
    const size = st.size;
    const mtime = Math.floor(st.mtimeMs / 1000) * 1000;
    const lastModified = new Date(mtime).toUTCString();
    const etag = 'W/"' + size.toString(16) + "-" + Math.floor(st.mtimeMs).toString(16) + '"';
    const h: Record<string, string> = { "content-type": typeOfPath(full), "last-modified": lastModified, etag, "accept-ranges": "bytes" };
    const inm = headers.get("if-none-match");
    const opaque = (t: string) => t.trim().replace(/^W\//, "");
    if (inm !== null) {
      if (inm.trim() === "*" || inm.split(",").some((t: string) => opaque(t) === opaque(etag))) return answer(304, { "last-modified": lastModified, etag });
    } else {
      const ims = Date.parse(headers.get("if-modified-since") ?? "");
      if (!Number.isNaN(ims) && mtime <= ims) return answer(304, { "last-modified": lastModified, etag });
    }
    let bytes: Uint8Array;
    try {
      bytes = fs.readFileSync(full);
    } catch {
      return notFound();
    }
    const range = headers.get("range");
    const ifRange = headers.get("if-range");
    const rangeOK = ifRange === null || (!/^\s*(W\/)?"/.test(ifRange) && Date.parse(ifRange) === mtime);
    const m = range === null || !rangeOK ? null : /^\s*bytes\s*=\s*(\d*)\s*-\s*(\d*)\s*$/.exec(range);
    if (m && (m[1] !== "" || m[2] !== "")) {
      let start: number, end: number;
      if (m[1] === "") {
        const n = Number(m[2]);
        start = Math.max(0, size - n);
        end = size - 1;
        if (n === 0) start = size;
      } else {
        start = Number(m[1]);
        end = m[2] === "" ? size - 1 : Math.min(Number(m[2]), size - 1);
        if (m[2] !== "" && Number(m[2]) < start) return answer(200, h, bytes);
      }
      if (start >= size) return answer(416, { "content-range": "bytes */" + size });
      return answer(206, { ...h, "content-range": "bytes " + start + "-" + end + "/" + size }, bytes.slice(start, end + 1));
    }
    return answer(200, h, bytes);
  },
  configurable: true,
});

export function file(path: any, options?: any): any {
  if (arguments.length === 0) throw new TypeError("Expected file path string or file descriptor");
  if (path !== null && typeof path === "object" && recs.has(path)) path = recs.get(path)!.kind === "fd" ? recs.get(path)!.fd : recs.get(path)!.path;
  let rec: Rec;
  if (typeof path === "number") {
    rec = { kind: "fd", path: "", fd: path, start: 0, end: Infinity, type: "application/octet-stream", file: true };
  } else {
    const p = toPath(path);
    rec = { kind: "path", path: p, fd: -1, start: 0, end: Infinity, type: typeOfPath(p), file: true };
  }
  if (options && options.type !== undefined) rec.type = String(options.type);
  return makeFile(rec);
}

async function bytesOfInput(data: any): Promise<Uint8Array> {
  if (typeof data === "string") return Buffer.from(data);
  if (data instanceof ArrayBuffer || (typeof SharedArrayBuffer !== "undefined" && data instanceof SharedArrayBuffer)) return new Uint8Array(data.slice(0));
  if (ArrayBuffer.isView(data)) return new Uint8Array(data.buffer.slice(data.byteOffset, data.byteOffset + data.byteLength));
  if (data !== null && typeof data === "object") {
    const r = recs.get(data);
    if (r) return readWhole(r);
    if ($blob.record(data)) return $blob.bytes(data).slice();
    if (data instanceof ResponseC || data instanceof RequestC) return new Uint8Array(await data.arrayBuffer());
    // a ReadableStream (JS11.4d): its bytes as a body'"'"'s, its error (a Bun.file stream'"'"'s ENOENT) the write'"'"'s
    if (data instanceof ReadableStreamC) return new Uint8Array(await new ResponseC(data).arrayBuffer());
    if (Array.isArray(data)) return $blob.bytes(new BlobC(data)).slice();
  }
  if (data === undefined || data === null) throw new TypeError("Bun.write(pathOrFdOrBlob, blob) expects a Blob-y thing to write");
  return Buffer.from(String(data));
}

export function write(dest: any, data: any, options?: any): Promise<number> {
  // JS11.4o: a Blob of bytes as the destination is refused first, before the data is looked at, as Bun's is
  if (dest !== null && typeof dest === "object" && !recs.get(dest) && $blob.record(dest)) throw readOnlyBlob();
  // the arguments' count is checked before any promise (Blob.rs's write_file: the destination, then the data, each a
  // TypeError thrown, ERR_INVALID_ARG_TYPE)
  if (arguments.length < 2) {
    const e: any = new TypeError(arguments.length === 0
      ? 'The "destination" argument must be of type path, file descriptor, or Blob. Received undefined'
      : "Bun.write(pathOrFdOrBlob, blob) expects a Blob-y thing to write");
    e.code = "ERR_INVALID_ARG_TYPE";
    throw e;
  }
  let rec: Rec;
  try {
    const r = dest !== null && typeof dest === "object" ? recs.get(dest) : undefined;
    if (r) rec = r;
    else if (typeof dest === "number") rec = { kind: "fd", path: "", fd: dest, start: 0, end: Infinity, type: "", file: true };
    else rec = { kind: "path", path: toPath(dest), fd: -1, start: 0, end: Infinity, type: "", file: true };
  } catch (e) {
    return Promise.reject(e);
  }
  const createPath = !(options && options.createPath === false);
  // a descriptor has no directory to make (Blob.rs's write_file refuses createPath: true for one)
  if (rec.kind === "fd" && options && options.createPath === true) {
    return rejectAsync(new TypeError("Cannot create a directory for a file descriptor"));
  }
  const mode = options && options.mode !== undefined ? options.mode : undefined;
  // JS11.4 QA: a sliced destination takes at most its window's bytes, at its start: a descriptor's other bytes stay (pwrite),
  // a path's file ends where the write ends (Bun.file(p).slice(0, n) as a destination)
  const limit = rec.end === Infinity ? Infinity : Math.max(0, rec.end - rec.start);
  const put = (b: Uint8Array) => {
    if (b.length > limit) b = b.subarray(0, limit);
    if (rec.kind === "fd") {
      if (rec.fd === 1 || rec.fd === 2) io.write(rec.fd, b);
      else if (rec.start > 0 || limit !== Infinity) fs.writeSync(rec.fd, b, 0, b.length, rec.start);
      else fs.writeSync(rec.fd, b);
      return b.length;
    }
    destDir(rec.path, createPath);
    if (rec.start > 0) {
      const fd = fs.openSync(rec.path, fs.existsSync(rec.path) ? "r+" : "w", mode);
      try {
        fs.writeSync(fd, b, 0, b.length, rec.start);
        fs.ftruncateSync(fd, rec.start + b.length);
      } finally {
        fs.closeSync(fd);
      }
      return b.length;
    }
    fs.writeFileSync(rec.path, b, mode !== undefined ? { mode } : undefined);
    return b.length;
  };
  // JS11.4o: bytes at hand (a string, a buffer, a Blob, a file) are written at once, so a read right after the call sees them,
  // as Bun's are; the rest (a body, a stream) when they have arrived
  let now: Uint8Array | undefined;
  try {
    now = bytesAtHand(data);
    if (now !== undefined) return Promise.resolve(put(now));
  } catch (e) {
    return rejectAsync(e);
  }
  // JS11.4 QA: a body (a Response's, a Request's) or a ReadableStream is written to the file as it arrives (Bun's
  // FileSink pump): a body already used or locked is refused (ERR_BODY_ALREADY_USED) before the file is opened, a destination
  // that does not open leaves the body unread, a write the file refuses cancels the body (an async iterable closed by its
  // return()) and is the rejection
  if (data instanceof ResponseC || data instanceof RequestC || data instanceof ReadableStreamC) {
    try {
      return pumpBody(rec, data, createPath, mode, limit);
    } catch (e) {
      return rejectAsync(e);
    }
  }
  return bytesOfInput(data).then(put);
}

// destDir: the directory of a path to write, made when createPath (unless the path already is there: a device as /dev/full),
// else its absence the open's ENOENT
function destDir(p: string, createPath: boolean) {
  if (fs.existsSync(p)) return;
  const dir = pathMod.dirname(p);
  if (createPath) {
    if (!fs.existsSync(dir)) fs.mkdirSync(dir, { recursive: true });
  } else if (!fs.existsSync(dir)) {
    throw fileError("ENOENT", "open", p);
  }
}

function bodyUsed(): any {
  const e: any = new TypeError("Body already used");
  e.code = "ERR_BODY_ALREADY_USED";
  return e;
}

const directSink = web.get("$directSink");
const streamOpens = web.get("$streamOpens");

// socketPut: BYTES written to the socket FD, a write that would wait resumed at its next writable turn
function socketPut(fd: number, bytes: Uint8Array): Promise<void> {
  return new Promise((resolve, reject) => {
    let off = 0;
    const turn = () => {
      try {
        while (off < bytes.length) off += fsn.write(fd, off === 0 ? bytes : bytes.subarray(off), -1);
      } catch (e: any) {
        if (e && e.code === "EAGAIN") return void fsn.waitFd(fd, true, turn);
        return void reject(e);
      }
      resolve();
    };
    turn();
  });
}

// pumpBody: data's body written to rec's file as it arrives; the bytes written
function pumpBody(rec: Rec, data: any, createPath: boolean, mode: any, limit: number): Promise<number> {
  let stream: any = null;
  if (data instanceof ReadableStreamC) {
    if (data.locked) throw bodyUsed();
    stream = data;
  } else {
    if (data.bodyUsed) throw bodyUsed();
    stream = data.body;
    if (stream !== null && stream.locked) throw bodyUsed();
  }
  // the pump holds the stream alone: a Response nothing else refers to may be collected while its body is written
  data = undefined;
  // the destination opened first: a path's file (made with its directory), a descriptor as it is
  let fd: number;
  let owns = false;
  if (rec.kind === "fd") fd = rec.fd;
  else {
    destDir(rec.path, createPath);
    fd = fs.openSync(rec.path, rec.start > 0 && fs.existsSync(rec.path) ? "r+" : "w", mode);
    owns = true;
  }
  let pos = rec.start;
  let n = 0;
  // a socket's writes follow one another: the last one's end (the promise an async writeOut answers)
  const sock = rec.kind === "fd" && fsn.isSocket(fd);
  let tail: Promise<void> | undefined;
  const writeOut = (b: Uint8Array): Promise<void> | undefined => {
    if (n + b.length > limit) b = b.subarray(0, Math.max(0, limit - n));
    if (b.length === 0) return tail;
    if (sock) {
      n += b.length;
      tail = tail === undefined ? socketPut(fd, b) : tail.then(() => socketPut(fd, b));
      tail.catch(() => {});
      return tail;
    }
    if (fd === 1 || fd === 2) io.write(fd, b);
    else {
      let off = 0;
      while (off < b.length) {
        const k = rec.kind === "fd" && limit === Infinity && rec.start === 0
          ? fs.writeSync(fd, b, off, b.length - off)
          : fs.writeSync(fd, b, off, b.length - off, pos);
        if (k <= 0) break;
        off += k;
        pos += k;
      }
    }
    n += b.length;
  };
  const finish = () => {
    if (owns) {
      owns = false;
      if (rec.kind === "path" && rec.start > 0) fs.ftruncateSync(fd, pos);
      fs.closeSync(fd);
    }
  };
  if (stream === null) {
    finish();
    return Promise.resolve(0);
  }
  // a file's stream that cannot be opened fails in the first read here, not in getReader() (web-stream-state.test.ts: errored, locked)
  streamOpens(stream, undefined);
  // a direct stream's controller is the file's sink (Bun's FileSink): its writes go to the file, a write after it ended throws
  let failed: any = undefined;
  if (typeof directSink === "function") {
    const detach = directSink(stream, "FileSink", {
      write(b: Uint8Array) {
        if (failed === undefined) {
          try {
            writeOut(b);
          } catch (e) {
            failed = e;
          }
        }
        return true;
      },
      drain(cb: () => void) {
        cb();
      },
      end(b: Uint8Array | null) {
        if (b !== null && failed === undefined) {
          try {
            writeOut(b);
          } catch (e) {
            failed = e;
          }
        }
        return true;
      },
    });
    if (detach !== undefined && detach.sink) {
      return (async () => {
        try {
          const reader = stream.getReader();
          for (;;) {
            const r = await reader.read();
            if (r.done) break;
            if (failed === undefined) {
              const w = writeOut(chunkBytes(r.value));
              if (w !== undefined) await w;
            }
          }
          if (tail !== undefined) await tail;
          if (failed !== undefined) throw failed;
          return n;
        } finally {
          finish();
        }
      })();
    }
  }
  const reader = stream.getReader();
  return (async () => {
    try {
      for (;;) {
        const r = await reader.read();
        if (r.done) break;
        try {
          const w = writeOut(chunkBytes(r.value));
          if (w !== undefined) await w;
        } catch (e) {
          reader.cancel(e).catch(() => {});
          throw e;
        }
      }
      return n;
    } finally {
      finish();
    }
  })();
}

function chunkBytes(v: any): Uint8Array {
  if (typeof v === "string") return Buffer.from(v);
  if (v instanceof ArrayBuffer) return new Uint8Array(v);
  if (ArrayBuffer.isView(v)) return new Uint8Array(v.buffer, v.byteOffset, v.byteLength);
  throw new TypeError("Expected a string, an ArrayBuffer or an ArrayBufferView chunk");
}

function bytesAtHand(data: any): Uint8Array | undefined {
  if (typeof data === "string" || data instanceof ArrayBuffer || ArrayBuffer.isView(data)) return syncBytes(data);
  if (data !== null && typeof data === "object" && (recs.get(data) || $blob.record(data) || Array.isArray(data))) return syncBytes(data);
  return undefined;
}
function syncBytes(data: any): Uint8Array {
  if (typeof data === "string") return Buffer.from(data);
  if (data instanceof ArrayBuffer) return new Uint8Array(data.slice(0));
  if (ArrayBuffer.isView(data)) return new Uint8Array(data.buffer.slice(data.byteOffset, data.byteOffset + data.byteLength));
  const r = recs.get(data);
  if (r) return readWhole(r);
  if ($blob.record(data)) return $blob.bytes(data).slice();
  return $blob.bytes(new BlobC(data)).slice();
}
function readOnlyBlob(): any {
  return new TypeError("Cannot write to a Blob backed by bytes, which are always read-only");
}

export const stdout = makeFile({ kind: "fd", path: "", fd: 1, start: 0, end: Infinity, type: "application/octet-stream", file: true });
export const stderr = makeFile({ kind: "fd", path: "", fd: 2, start: 0, end: Infinity, type: "application/octet-stream", file: true });

// isBunFile: v is a BunFile (the hashers refuse one: "File blob cannot be used here")
export function isBunFile(v: any): boolean {
  return v !== null && typeof v === "object" && recs.has(v);
}

export default { file, write, stdout, stderr, isBunFile };
