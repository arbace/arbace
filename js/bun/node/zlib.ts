// the streams' machinery below (ZlibBase, Zlib, Brotli, Zstd, processChunk and its callback, the one-shot forms) is ported from
// Node's lib/zlib.js (nodejs/node), whose notice follows (LICENSE.md, "Node.js").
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
// node:zlib (doc/js/SPEC.md §17.2's JS10.4, JS11.4's zlib bucket) as Node's documentation and lib/zlib.js state it: the Transform
// streams (ZlibBase over a native handle: init, write, writeSync, params, reset, close, onerror, with the write state
// array and the avail_in/avail_out protocol of zlib's z_stream), the one-shot functions over them (synchronous, callback
// and promisified forms), crc32 and the constants. The handles of zlib are the host's (node_zlib.go: zlib 1.3's deflate and
// inflate ported, their bytes and messages zlib's); the handles of brotli and zstd are the libraries themselves (google/brotli
// 1.1.0 and facebook/zstd 1.5.7, built by ci's builder and run through clib: go/arbace/js/bun/ccomp, their bytes and errors the
// libraries'). A write runs when it is made and completes on a later turn of the loop (the threadpool of Node's).
import zn from "arbace:native/zlib";
import fsn from "arbace:native/fs";
import { Buffer } from "node:buffer";
import bufferModule from "node:buffer";
import { Transform, finished } from "node:stream";
import { argType, nodeError, outOfRange, validateFunction } from "arbace:layer/internal/errors";
import cc from "arbace:native/ccomp";

// captured when the module is first loaded, as Node's is
const kMaxLength: number = (bufferModule as any).kMaxLength;

export const constants: any = Object.freeze({
  Z_NO_FLUSH: 0, Z_PARTIAL_FLUSH: 1, Z_SYNC_FLUSH: 2, Z_FULL_FLUSH: 3, Z_FINISH: 4, Z_BLOCK: 5, Z_OK: 0,
  Z_STREAM_END: 1, Z_NEED_DICT: 2, Z_ERRNO: -1, Z_STREAM_ERROR: -2, Z_DATA_ERROR: -3, Z_MEM_ERROR: -4, Z_BUF_ERROR: -5,
  Z_VERSION_ERROR: -6, Z_NO_COMPRESSION: 0, Z_BEST_SPEED: 1, Z_BEST_COMPRESSION: 9, Z_DEFAULT_COMPRESSION: -1,
  Z_FILTERED: 1, Z_HUFFMAN_ONLY: 2, Z_RLE: 3, Z_FIXED: 4, Z_DEFAULT_STRATEGY: 0, ZLIB_VERNUM: 4865,
  DEFLATE: 1, INFLATE: 2, GZIP: 3, GUNZIP: 4, DEFLATERAW: 5, INFLATERAW: 6, UNZIP: 7, BROTLI_DECODE: 8, BROTLI_ENCODE: 9,
  ZSTD_COMPRESS: 10, ZSTD_DECOMPRESS: 11,
  Z_MIN_WINDOWBITS: 8, Z_MAX_WINDOWBITS: 15, Z_DEFAULT_WINDOWBITS: 15, Z_MIN_CHUNK: 64, Z_MAX_CHUNK: Infinity,
  Z_DEFAULT_CHUNK: 16384, Z_MIN_MEMLEVEL: 1, Z_MAX_MEMLEVEL: 9, Z_DEFAULT_MEMLEVEL: 8, Z_MIN_LEVEL: -1, Z_MAX_LEVEL: 9,
  Z_DEFAULT_LEVEL: -1,
  BROTLI_OPERATION_PROCESS: 0, BROTLI_OPERATION_FLUSH: 1, BROTLI_OPERATION_FINISH: 2, BROTLI_OPERATION_EMIT_METADATA: 3,
  BROTLI_PARAM_MODE: 0, BROTLI_MODE_GENERIC: 0, BROTLI_MODE_TEXT: 1, BROTLI_MODE_FONT: 2, BROTLI_DEFAULT_MODE: 0,
  BROTLI_PARAM_QUALITY: 1, BROTLI_MIN_QUALITY: 0, BROTLI_MAX_QUALITY: 11, BROTLI_DEFAULT_QUALITY: 11, BROTLI_PARAM_LGWIN: 2,
  BROTLI_MIN_WINDOW_BITS: 10, BROTLI_MAX_WINDOW_BITS: 24, BROTLI_LARGE_MAX_WINDOW_BITS: 30, BROTLI_DEFAULT_WINDOW: 22,
  BROTLI_PARAM_LGBLOCK: 3, BROTLI_MIN_INPUT_BLOCK_BITS: 16, BROTLI_MAX_INPUT_BLOCK_BITS: 24,
  BROTLI_PARAM_DISABLE_LITERAL_CONTEXT_MODELING: 4, BROTLI_PARAM_SIZE_HINT: 5, BROTLI_PARAM_LARGE_WINDOW: 6,
  BROTLI_PARAM_NPOSTFIX: 7, BROTLI_PARAM_NDIRECT: 8, BROTLI_DECODER_RESULT_ERROR: 0, BROTLI_DECODER_RESULT_SUCCESS: 1,
  BROTLI_DECODER_RESULT_NEEDS_MORE_INPUT: 2, BROTLI_DECODER_RESULT_NEEDS_MORE_OUTPUT: 3,
  BROTLI_DECODER_PARAM_DISABLE_RING_BUFFER_REALLOCATION: 0, BROTLI_DECODER_PARAM_LARGE_WINDOW: 1,
  ZSTD_e_continue: 0, ZSTD_e_flush: 1, ZSTD_e_end: 2, ZSTD_fast: 1, ZSTD_dfast: 2, ZSTD_greedy: 3, ZSTD_lazy: 4,
  ZSTD_lazy2: 5, ZSTD_btlazy2: 6, ZSTD_btopt: 7, ZSTD_btultra: 8, ZSTD_btultra2: 9, ZSTD_c_compressionLevel: 100,
  ZSTD_c_windowLog: 101, ZSTD_c_hashLog: 102, ZSTD_c_chainLog: 103, ZSTD_c_searchLog: 104, ZSTD_c_minMatch: 105,
  ZSTD_c_targetLength: 106, ZSTD_c_strategy: 107, ZSTD_c_enableLongDistanceMatching: 160, ZSTD_c_ldmHashLog: 161,
  ZSTD_c_ldmMinMatch: 162, ZSTD_c_ldmBucketSizeLog: 163, ZSTD_c_ldmHashRateLog: 164, ZSTD_c_contentSizeFlag: 200,
  ZSTD_c_checksumFlag: 201, ZSTD_c_dictIDFlag: 202, ZSTD_c_nbWorkers: 400, ZSTD_c_jobSize: 401, ZSTD_c_overlapLog: 402,
  ZSTD_d_windowLogMax: 100, ZSTD_CLEVEL_DEFAULT: 3, ZSTD_error_no_error: 0, ZSTD_error_GENERIC: 1,
  ZSTD_error_prefix_unknown: 10, ZSTD_error_version_unsupported: 12, ZSTD_error_frameParameter_unsupported: 14,
  ZSTD_error_frameParameter_windowTooLarge: 16, ZSTD_error_corruption_detected: 20, ZSTD_error_checksum_wrong: 22,
  ZSTD_error_literals_headerWrong: 24, ZSTD_error_dictionary_corrupted: 30, ZSTD_error_dictionary_wrong: 32,
  ZSTD_error_dictionaryCreation_failed: 34, ZSTD_error_parameter_unsupported: 40, ZSTD_error_parameter_combination_unsupported: 41,
  ZSTD_error_parameter_outOfBound: 42, ZSTD_error_tableLog_tooLarge: 44, ZSTD_error_maxSymbolValue_tooLarge: 46,
  ZSTD_error_maxSymbolValue_tooSmall: 48, ZSTD_error_stabilityCondition_notRespected: 50, ZSTD_error_stage_wrong: 60,
  ZSTD_error_init_missing: 62, ZSTD_error_memory_allocation: 64, ZSTD_error_workSpace_tooSmall: 66,
  ZSTD_error_dstSize_tooSmall: 70, ZSTD_error_srcSize_wrong: 72, ZSTD_error_dstBuffer_null: 74,
  ZSTD_error_noForwardProgress_destFull: 80, ZSTD_error_noForwardProgress_inputEmpty: 82,
});

const { DEFLATE, INFLATE, GZIP, GUNZIP, DEFLATERAW, INFLATERAW, UNZIP, BROTLI_DECODE, BROTLI_ENCODE, ZSTD_COMPRESS,
  ZSTD_DECOMPRESS, Z_NO_FLUSH, Z_SYNC_FLUSH, Z_FULL_FLUSH, Z_FINISH, Z_BLOCK, Z_MIN_CHUNK, Z_DEFAULT_CHUNK, Z_MIN_WINDOWBITS,
  Z_MAX_WINDOWBITS, Z_DEFAULT_WINDOWBITS, Z_MIN_LEVEL, Z_MAX_LEVEL, Z_DEFAULT_LEVEL, Z_MIN_MEMLEVEL, Z_MAX_MEMLEVEL,
  Z_DEFAULT_MEMLEVEL, Z_DEFAULT_STRATEGY, Z_FIXED, BROTLI_OPERATION_PROCESS, BROTLI_OPERATION_FLUSH, BROTLI_OPERATION_FINISH,
  BROTLI_OPERATION_EMIT_METADATA, ZSTD_e_continue, ZSTD_e_flush, ZSTD_e_end } = constants;

const kOwner = Symbol("owner_symbol");
const kFlushFlag = Symbol("kFlushFlag");
const kError = Symbol("kError");
const kFlushBound = Symbol("kFlushBound");

const FLUSH_BOUND = [
  [Z_NO_FLUSH, Z_BLOCK],
  [BROTLI_OPERATION_PROCESS, BROTLI_OPERATION_EMIT_METADATA],
  [ZSTD_e_continue, ZSTD_e_end],
];

const codeNames: Record<string, number> = {
  Z_OK: 0, Z_STREAM_END: 1, Z_NEED_DICT: 2, Z_ERRNO: -1, Z_STREAM_ERROR: -2, Z_DATA_ERROR: -3, Z_MEM_ERROR: -4,
  Z_BUF_ERROR: -5, Z_VERSION_ERROR: -6,
};
export const codes: any = {};
for (const [k, v] of Object.entries(codeNames)) {
  codes[k] = v;
  codes[v] = k;
}
Object.freeze(codes);

// ---- the argument checks of lib/zlib.js

function validateFiniteNumber(n: any, name: string): boolean {
  if (n === undefined) return false;
  if (Number.isFinite(n)) return true;
  if (Number.isNaN(n)) return false;
  if (typeof n !== "number") throw argType(name, "of type number", n);
  throw outOfRange(name, "a finite number", n);
}

function checkRangesOrGetDefault(n: any, name: string, lower: number, upper: number, def?: number): any {
  if (!validateFiniteNumber(n, name)) return def;
  if (n < lower || n > upper) throw outOfRange(name, ">= " + lower + " and <= " + upper, n);
  return n;
}

// memLevel and strategy are whole numbers, and NaN is refused
function checkWholeOrGetDefault(n: any, name: string, lower: number, upper: number, def: number): number {
  if (n === undefined) return def;
  if (typeof n === "number" && Number.isNaN(n)) throw outOfRange(name, ">= " + lower + " and <= " + upper, n);
  if (typeof n === "number" && Number.isFinite(n) && !Number.isInteger(n) && n >= lower && n <= upper) {
    throw outOfRange(name, "an integer", n);
  }
  return checkRangesOrGetDefault(n, name, lower, upper, def);
}

function isAnyArrayBuffer(v: any): boolean {
  return v instanceof ArrayBuffer || (typeof SharedArrayBuffer !== "undefined" && v instanceof SharedArrayBuffer);
}

function uint8(v: any): Uint8Array {
  return v instanceof Uint8Array ? v : new Uint8Array(v.buffer, v.byteOffset, v.byteLength);
}

// a Buffer over its own storage, exactly its size (nothing of a larger chunk is kept alive)
function exact(parts: Uint8Array[], total: number): any {
  const u = new Uint8Array(total);
  let o = 0;
  for (const p of parts) {
    u.set(p, o);
    o += p.length;
  }
  return Buffer.from(u.buffer, 0, total);
}

function invalidState(msg: string): any {
  return nodeError(Error, "ERR_INVALID_STATE", msg);
}

const CLOSED = "zlib binding closed";
const IN_PROGRESS = "Write already in progress";

function resizableBacked(v: any): boolean {
  const b = v && v.buffer;
  if (!b) return false;
  if (typeof SharedArrayBuffer !== "undefined" && b instanceof SharedArrayBuffer) return false; // grows in place, never shrinks
  return b.resizable === true;
}

// ---- the native handles

// the shared part of the handles: the lifecycle (init, close deferred past a write in flight), the arguments of write
// and writeSync checked, an asynchronous write completing on a later turn, errors given to onerror
class Handle {
  onerror: any = undefined;
  closed = false;
  pendingClose = false;
  inProgress = false;
  inited = false;
  ws: Uint32Array | null = null;
  pcb: any = null;
  kind = 0; // 0 zlib, 1 brotli, 2 zstd
  mode: number;
  [kOwner]: any;
  constructor(mode: number) {
    this.mode = mode;
  }
  // engine hooks
  work(_flush: number, _in: Uint8Array | null, _inOff: number, _inLen: number, _out: Uint8Array, _outOff: number,
    _outLen: number): any[] {
    return [_outLen, _inLen, null, "", 0];
  }
  release(): void {}
  doReset(): string {
    return "";
  }
  protected usable(): void {
    if (this.closed) throw invalidState(CLOSED);
    if (this.inProgress) throw invalidState(IN_PROGRESS);
  }
  protected failInit(): false {
    this.closed = true;
    this.release();
    return false;
  }
  close(): void {
    if (this.closed) return;
    if (this.inProgress) {
      this.pendingClose = true;
      return;
    }
    this.closeNow();
  }
  protected closeNow(): void {
    this.closed = true;
    this.pendingClose = false;
    this.release();
  }
  reset(): void {
    if (this.closed) throw invalidState(CLOSED);
    if (this.inProgress) throw invalidState("Cannot reset zlib stream while a write is in progress");
    const err = this.doReset();
    if (err) this.emitError(err, -2, "Z_STREAM_ERROR");
  }
  protected emitError(msg: string, errno: number, code: string): void {
    const f = this.onerror;
    if (typeof f === "function") f.call(this, msg, errno, code);
  }
  private check(flush: any, inBuf: any, inOff: any, inLen: any, out: any, outOff: any, outLen: any, isAsync: boolean): any[] {
    this.usable();
    flush = Number(flush);
    const bound = FLUSH_BOUND[this.kind];
    if (!(Number.isInteger(flush) && flush >= bound[0] && flush <= bound[1])) {
      throw nodeError(TypeError, "ERR_INVALID_ARG_VALUE", "Invalid flush value");
    }
    if (inBuf !== null && inBuf !== undefined) {
      if (!ArrayBuffer.isView(inBuf)) throw argType("in", "an instance of Buffer, TypedArray, or DataView", inBuf);
      if (isAsync && resizableBacked(inBuf)) {
        throw nodeError(TypeError, "ERR_INVALID_ARG_VALUE", 'The "in" argument must not be backed by a resizable ArrayBuffer');
      }
    } else {
      inBuf = null;
    }
    if (!ArrayBuffer.isView(out)) throw argType("out", "an instance of Buffer, TypedArray, or DataView", out);
    if (isAsync && resizableBacked(out)) {
      throw nodeError(TypeError, "ERR_INVALID_ARG_VALUE",
        'The "out" argument must not be backed by a resizable ArrayBuffer or a WebAssembly.Memory');
    }
    inOff = Math.trunc(Number(inOff)) || 0;
    inLen = Math.trunc(Number(inLen)) || 0;
    outOff = Math.trunc(Number(outOff)) || 0;
    outLen = Math.trunc(Number(outLen)) || 0;
    if (inBuf === null) {
      inOff = 0;
      inLen = 0;
    } else if (inOff < 0 || inLen < 0 || inOff + inLen > inBuf.byteLength) {
      throw nodeError(RangeError, "ERR_OUT_OF_RANGE", "in_off + in_len exceeds input buffer length");
    }
    if (outOff < 0 || outLen < 0 || outOff + outLen > out.byteLength) {
      throw nodeError(RangeError, "ERR_OUT_OF_RANGE", "out_off + out_len exceeds output buffer length");
    }
    return [flush, inBuf === null ? null : uint8(inBuf), inOff, inLen, uint8(out), outOff, outLen];
  }
  private updateState(r: any[]): void {
    const ws = this.ws;
    if (ws) {
      ws[0] = r[0];
      ws[1] = r[1];
    }
  }
  writeSync(flush: any, inBuf: any, inOff: any, inLen: any, out: any, outOff: any, outLen: any): void {
    const a = this.check(flush, inBuf, inOff, inLen, out, outOff, outLen, false);
    const r = this.work(a[0], a[1], a[2], a[3], a[4], a[5], a[6]);
    if (r[2] !== null) {
      this.emitError(r[2], r[4], r[3]);
      return;
    }
    this.updateState(r);
  }
  write(flush: any, inBuf: any, inOff: any, inLen: any, out: any, outOff: any, outLen: any): void {
    const a = this.check(flush, inBuf, inOff, inLen, out, outOff, outLen, true);
    // the input as it is at the call (Bun copies it for the worker: a WebAssembly.Memory that grows, a buffer transferred, after the
    // call does not change what is compressed)
    if (a[1] !== null) {
      a[1] = a[1].slice(a[2], a[2] + a[3]);
      a[2] = 0;
    }
    this.inProgress = true;
    // the buffers held while the work is in flight, pinned (rt's ArrayBuffer.Pin: a transfer copies them and keeps them attached,
    // as Bun's does while its worker thread reads and writes them), released before the callback runs
    const pinned = [inBuf, out].filter((b: any) => b !== null && b !== undefined && ArrayBuffer.isView(b));
    for (const b of pinned) fsn.pin(b);
    const release = () => {
      for (const b of pinned) fsn.unpin(b);
    };
    // the work runs on a later turn of the loop (Node's threadpool): a params() or a close() made meanwhile comes first
    (globalThis as any).setImmediate(() => {
      let r: any[];
      try {
        r = this.work(a[0], a[1], a[2], a[3], a[4], a[5], a[6]);
      } catch (e) {
        this.inProgress = false;
        release();
        throw e;
      }
      this.inProgress = false;
      release();
      if (r[2] !== null) {
        this.emitError(r[2], r[4], r[3]);
      } else {
        this.updateState(r);
        const cb = this.pcb;
        if (typeof cb === "function") cb.call(this);
      }
      if (this.pendingClose && !this.inProgress) this.closeNow();
    });
  }
  getAsyncId(): number {
    return 0;
  }
}

// zlib's: a context of the host (zn.open), its zlib's own errors given as zlib gives them
class NativeZlib extends Handle {
  id = 0;
  constructor(mode: number) {
    super(mode);
    this.kind = 0;
  }
  init(windowBits: number, level: number, memLevel: number, strategy: number, writeState: Uint32Array, processCallback: any,
    dictionary: any): boolean {
    this.usable();
    this.release();
    let dict: Uint8Array | undefined;
    if (dictionary !== undefined && dictionary !== null) {
      const d = ArrayBuffer.isView(dictionary) ? uint8(dictionary) : new Uint8Array(dictionary);
      if (d.byteLength > 4294967295) {
        throw nodeError(RangeError, "ERR_OUT_OF_RANGE",
          'The value of "dictionary.byteLength" is out of range. It must be <= 4294967295. Received ' + d.byteLength);
      }
      dict = d;
    }
    const id = zn.open(this.mode, windowBits, level, memLevel, strategy, dict);
    if (!id) return this.failInit();
    this.id = id;
    this.ws = writeState;
    this.pcb = processCallback;
    this.inited = true;
    return true;
  }
  params(level: number, strategy: number, fromStream?: boolean): void {
    // Bun's Params: refused while a write is in flight; the stream's own params() (after its flush calls back, the next
    // queued write possibly started already, its work still to run) passes fromStream and so takes effect before it
    if (fromStream) {
      if (this.closed) throw invalidState(CLOSED);
    } else this.usable();
    if (!this.id) return;
    const err = zn.params(this.id, level, strategy);
    if (err) this.onerror?.call(this, err, -2, "Z_STREAM_ERROR");
  }
  work(flush: number, inBuf: Uint8Array | null, inOff: number, inLen: number, out: Uint8Array, outOff: number,
    outLen: number): any[] {
    if (!this.id) return [outLen, inLen, null, "Z_OK", 0];
    return zn.process(this.id, flush, inBuf, inOff, inLen, out, outOff, outLen);
  }
  doReset(): string {
    return this.id ? zn.reset(this.id) : "";
  }
  release(): void {
    if (this.id) zn.free(this.id);
    this.id = 0;
  }
}

// brotli's and zstd's: the libraries themselves (google/brotli 1.1.0, facebook/zstd 1.5.7: the C built by ci's builder and run by
// clib, arbace/js/bun/ccomp), a context of NativeBrotli.rs's and NativeZstd.rs's: the state, its parameters and one step of work
// over the windows of the caller's buffers, the errors the libraries' own
const zstdCKeys = new Set([100, 101, 102, 103, 104, 105, 106, 107, 160, 161, 162, 163, 164, 200, 201, 202, 400, 401, 402]);

class NativeCStream extends Handle {
  id = 0;
  protected open(_dict: any): any[] {
    return [0, "", ""];
  }
  protected setParam(_key: number, _value: number): boolean {
    return false;
  }
  protected setup(params: any, writeState: Uint32Array, cb: any, dictionary: any, zstdFail: boolean): boolean {
    this.usable();
    this.release();
    let dict: Uint8Array | undefined;
    if (dictionary !== undefined && dictionary !== null) dict = ArrayBuffer.isView(dictionary) ? uint8(dictionary) : new Uint8Array(dictionary);
    const [id, msg, code] = this.open(dict);
    if (!id) {
      this.closed = true;
      this.emitError(msg, -1, code);
      return false;
    }
    this.id = id;
    this.ws = writeState;
    this.pcb = cb;
    this.inited = true;
    for (let i = 0; i < (params?.length ?? 0); i++) {
      if (params[i] === 0xffffffff) continue;
      if (!this.setParam(i, params[i])) {
        this.closed = true;
        this.release();
        if (zstdFail) throw nodeError(Error, "ERR_ZLIB_INITIALIZATION_FAILED", "Setting parameter failed");
        return false;
      }
    }
    return true;
  }
}

class NativeBrotli extends NativeCStream {
  constructor(mode: number) {
    super(mode);
    this.kind = 1;
  }
  protected open(dict: any): any[] {
    return cc.brotliOpen(this.mode, dict);
  }
  protected setParam(key: number, value: number): boolean {
    return cc.brotliSet(this.id, key, value);
  }
  init(params: any, writeState: Uint32Array, processCallback: any, dictionary?: any): boolean {
    return this.setup(params, writeState, processCallback, dictionary, false);
  }
  work(flush: number, inBuf: Uint8Array | null, inOff: number, inLen: number, out: Uint8Array, outOff: number,
    outLen: number): any[] {
    if (!this.id) return [outLen, inLen, null, "Z_OK", 0];
    return cc.brotliWork(this.id, flush, inBuf, inOff, inLen, out, outOff, outLen);
  }
  doReset(): string {
    return this.id ? cc.brotliReset(this.id) : "";
  }
  release(): void {
    if (this.id) cc.brotliFree(this.id);
    this.id = 0;
  }
}

class NativeZstd extends NativeCStream {
  pledged: number | undefined = undefined;
  constructor(mode: number) {
    super(mode);
    this.kind = 2;
  }
  protected open(dict: any): any[] {
    return cc.zstdOpen(this.mode, this.pledged, dict);
  }
  protected setParam(key: number, value: number): boolean {
    return cc.zstdSet(this.id, key, value);
  }
  init(params: any, pledgedSrcSize: any, writeState: Uint32Array, processCallback: any, dictionary?: any): boolean {
    this.pledged = typeof pledgedSrcSize === "number" ? pledgedSrcSize : undefined;
    return this.setup(params, writeState, processCallback, dictionary, true);
  }
  work(flush: number, inBuf: Uint8Array | null, inOff: number, inLen: number, out: Uint8Array, outOff: number,
    outLen: number): any[] {
    if (!this.id) return [outLen, inLen, null, "Z_OK", 0];
    return cc.zstdWork(this.id, flush, inBuf, inOff, inLen, out, outOff, outLen);
  }
  doReset(): string {
    return this.id ? cc.zstdReset(this.id) : "";
  }
  release(): void {
    if (this.id) cc.zstdFree(this.id);
    this.id = 0;
  }
}

// ---- ZlibBase and the classes of lib/zlib.js

function maxFlush(a: number, b: number): number {
  return a > b ? a : b;
}

function zlibOnError(this: any, message: string, errno: number, code: string): void {
  const self = this[kOwner];
  const error: any = new Error(message);
  error.errno = errno;
  error.code = code;
  self.destroy(error);
  self[kError] = error;
}

function _close(engine: any): void {
  if (!engine._handle) return;
  engine._handle.close();
  engine._handle = null;
}

function processChunkSync(self: any, chunk: any, flushFlag: number): any {
  let availInBefore = chunk.byteLength;
  let availOutBefore = self._chunkSize - self._outOffset;
  let inOff = 0;
  let availOutAfter: number, availInAfter: number;
  let buffers: Uint8Array[] | null = null;
  let nread = 0;
  let inputRead = 0;
  const state = self._writeState;
  const handle = self._handle;
  let buffer = self._outBuffer;
  let offset = self._outOffset;
  const chunkSize = self._chunkSize;
  let error: any;
  self.on("error", function onError(er: any) {
    error = er;
  });
  for (;;) {
    handle.writeSync(flushFlag, chunk, inOff, availInBefore, buffer, offset, availOutBefore);
    if (error) throw error;
    else if (self[kError]) throw self[kError];
    availOutAfter = state[0];
    availInAfter = state[1];
    const inDelta = availInBefore - availInAfter;
    inputRead += inDelta;
    const have = availOutBefore - availOutAfter;
    if (have > 0) {
      const out = Buffer.from(uint8(buffer).slice(Math.trunc(offset), Math.trunc(offset + have)));
      offset += have;
      if (!buffers) buffers = [out];
      else buffers.push(out);
      nread += out.byteLength;
      if (nread > self._maxOutputLength) {
        _close(self);
        throw nodeError(RangeError, "ERR_BUFFER_TOO_LARGE",
          "Cannot create a Buffer larger than " + self._maxOutputLength + " bytes");
      }
    }
    if (availOutAfter === 0 || offset >= chunkSize) {
      availOutBefore = chunkSize;
      offset = 0;
      buffer = Buffer.allocUnsafe(chunkSize);
    }
    if (availOutAfter === 0) {
      inOff += inDelta;
      availInBefore = availInAfter;
    } else {
      break;
    }
  }
  self.bytesWritten = inputRead;
  _close(self);
  if (nread === 0) return Buffer.alloc(0);
  return exact(buffers as Uint8Array[], nread);
}

function processChunk(self: any, chunk: any, flushFlag: number, cb: any): any {
  const handle = self._handle;
  if (!handle) return (globalThis as any).process.nextTick(cb);
  // the chunk as it is at the call, owned by the write for as long as it takes (Bun's input copy: a WebAssembly.Memory that
  // grows, an ArrayBuffer transferred, between the writes of one chunk does not change what is compressed)
  if (chunk.byteLength > 0) chunk = Buffer.from(chunk);
  handle.buffer = chunk;
  handle.cb = cb;
  handle.availOutBefore = self._chunkSize - self._outOffset;
  handle.availInBefore = chunk.byteLength;
  handle.inOff = 0;
  handle.flushFlag = flushFlag;
  handle.write(flushFlag, chunk, 0, handle.availInBefore, self._outBuffer, self._outOffset, handle.availOutBefore);
}

function processCallback(this: any): void {
  const handle = this;
  const self = this[kOwner];
  const state = self._writeState;
  if (self.destroyed) {
    this.buffer = null;
    this.cb();
    return;
  }
  const availOutAfter = state[0];
  const availInAfter = state[1];
  const inDelta = handle.availInBefore - availInAfter;
  self.bytesWritten += inDelta;
  const have = handle.availOutBefore - availOutAfter;
  let streamBufferIsFull = false;
  if (have > 0) {
    const out = uint8(self._outBuffer).subarray(Math.trunc(self._outOffset), Math.trunc(self._outOffset + have));
    self._outOffset += have;
    streamBufferIsFull = !self.push(Buffer.from(out.buffer, out.byteOffset, out.byteLength));
  }
  if (self.destroyed) {
    this.cb();
    return;
  }
  if (availOutAfter === 0 || self._outOffset >= self._chunkSize) {
    handle.availOutBefore = self._chunkSize;
    self._outOffset = 0;
    self._outBuffer = Buffer.allocUnsafe(self._chunkSize);
  }
  if (availOutAfter === 0) {
    handle.inOff += inDelta;
    handle.availInBefore = availInAfter;
    if (!streamBufferIsFull) {
      this.write(handle.flushFlag, this.buffer, handle.inOff, handle.availInBefore, self._outBuffer, self._outOffset,
        self._chunkSize);
    } else {
      const oldRead = self._read;
      self._read = (n: number) => {
        self._read = oldRead;
        this.write(handle.flushFlag, this.buffer, handle.inOff, handle.availInBefore, self._outBuffer, self._outOffset,
          self._chunkSize);
        self._read(n);
      };
    }
    return;
  }
  if (availInAfter > 0) {
    // the library was not interested in more input: the stream has ended
    self.push(null);
  }
  this.buffer = null;
  this.cb();
}

const kFlushBuffers: any[] = [];
for (let i = 0; i <= 5; i++) {
  const b: any = Buffer.alloc(0);
  b[kFlushFlag] = i;
  kFlushBuffers[i] = b;
}

function ZlibBase(this: any, opts: any, mode: number, handle: any, { flush, finishFlush, fullFlush }: any): void {
  let chunkSize = Z_DEFAULT_CHUNK;
  let maxOutputLength = kMaxLength;
  const flushBoundIdx = mode === BROTLI_ENCODE || mode === BROTLI_DECODE ? 1 : mode === ZSTD_COMPRESS || mode === ZSTD_DECOMPRESS ? 2 : 0;
  if (opts) {
    chunkSize = opts.chunkSize;
    if (!validateFiniteNumber(chunkSize, "options.chunkSize")) {
      chunkSize = Z_DEFAULT_CHUNK;
    } else if (chunkSize < Z_MIN_CHUNK) {
      throw outOfRange("options.chunkSize", ">= " + Z_MIN_CHUNK, chunkSize);
    }
    flush = checkRangesOrGetDefault(opts.flush, "options.flush", FLUSH_BOUND[flushBoundIdx][0], FLUSH_BOUND[flushBoundIdx][1], flush);
    finishFlush = checkRangesOrGetDefault(opts.finishFlush, "options.finishFlush", FLUSH_BOUND[flushBoundIdx][0],
      FLUSH_BOUND[flushBoundIdx][1], finishFlush);
    maxOutputLength = checkRangesOrGetDefault(opts.maxOutputLength, "options.maxOutputLength", 1, kMaxLength, kMaxLength);
    if (opts.encoding || opts.objectMode || opts.writableObjectMode) {
      opts = { ...opts };
      opts.encoding = null;
      opts.objectMode = false;
      opts.writableObjectMode = false;
    }
  }
  Reflect.apply(Transform, this, [{ autoDestroy: true, ...opts }]);
  this[kError] = null;
  this.bytesWritten = 0;
  this._handle = handle;
  handle[kOwner] = this;
  handle.onerror = zlibOnError;
  this._outBuffer = Buffer.allocUnsafe(chunkSize);
  this._outOffset = 0;
  this._chunkSize = chunkSize;
  this._defaultFlushFlag = flush;
  this._finishFlushFlag = finishFlush;
  this._defaultFullFlushFlag = fullFlush;
  this._info = opts && opts.info;
  this._maxOutputLength = maxOutputLength;
  Object.defineProperty(this, kFlushBound, { value: flushBoundIdx, enumerable: false });
}
Object.setPrototypeOf(ZlibBase.prototype, Transform.prototype);
Object.setPrototypeOf(ZlibBase, Transform);

Object.defineProperty(ZlibBase.prototype, "_closed", {
  configurable: true,
  enumerable: true,
  get() {
    return !this._handle;
  },
});

Object.defineProperty(ZlibBase.prototype, "bytesRead", {
  configurable: true,
  get() {
    return this.bytesWritten;
  },
  set(value: number) {
    this.bytesWritten = value;
  },
});

ZlibBase.prototype.reset = function reset(this: any): any {
  if (!this._handle) throw invalidState(CLOSED);
  return this._handle.reset();
};

// Force Transform compat behavior.
ZlibBase.prototype._final = function _final(callback: any): void {
  callback();
};

ZlibBase.prototype._flush = function _flush(this: any, callback: any): void {
  this._transform(Buffer.alloc(0), "", callback);
};

ZlibBase.prototype._processChunk = function _processChunk(this: any, chunk: any, flushFlag: number, cb?: any): any {
  if (typeof cb === "function") processChunk(this, chunk, flushFlag, cb);
  else return processChunkSync(this, chunk, flushFlag);
};

ZlibBase.prototype.flush = function flush(this: any, kind?: any, callback?: any): void {
  if (typeof kind === "function" || (kind === undefined && !callback)) {
    callback = kind;
    kind = this._defaultFullFlushFlag;
  }
  if (this.writableFinished) {
    if (callback) (globalThis as any).process.nextTick(callback);
  } else if (this.writableEnded) {
    if (callback) this.once("end", callback);
  } else {
    const n = typeof kind === "bigint" ? Number(kind) : typeof kind === "string" && kind.trim() !== "" ? Number(kind) : kind;
    const b = FLUSH_BOUND[this[kFlushBound]];
    if (!(typeof n === "number" && Number.isInteger(n) && n >= b[0] && n <= b[1])) {
      throw outOfRange("kind", ">= " + b[0] + " and <= " + b[1], kind);
    }
    this.write(kFlushBuffers[n], "", callback);
  }
};

ZlibBase.prototype.close = function close(this: any, callback?: any): void {
  if (callback) finished(this, callback);
  this.destroy();
};

ZlibBase.prototype._destroy = function _destroy(this: any, err: any, callback: any): void {
  _close(this);
  callback(err);
};

ZlibBase.prototype._transform = function _transform(this: any, chunk: any, _encoding: any, cb: any): void {
  let flushFlag = this._defaultFlushFlag;
  if (typeof chunk[kFlushFlag] === "number") flushFlag = chunk[kFlushFlag];
  if (this.writableEnded && this.writableLength === chunk.byteLength) {
    flushFlag = maxFlush(flushFlag, this._finishFlushFlag);
  }
  processChunk(this, chunk, flushFlag, cb);
};

const zlibDefaultOpts = { flush: Z_NO_FLUSH, finishFlush: Z_FINISH, fullFlush: Z_FULL_FLUSH };
const brotliDefaultOpts = { flush: BROTLI_OPERATION_PROCESS, finishFlush: BROTLI_OPERATION_FINISH, fullFlush: BROTLI_OPERATION_FLUSH };
const zstdDefaultOpts = { flush: ZSTD_e_continue, finishFlush: ZSTD_e_end, fullFlush: ZSTD_e_flush };

function Zlib(this: any, opts: any, mode: number): void {
  let windowBits = Z_DEFAULT_WINDOWBITS;
  let level = Z_DEFAULT_LEVEL;
  let memLevel = Z_DEFAULT_MEMLEVEL;
  let strategy = Z_DEFAULT_STRATEGY;
  let dictionary: any;
  if (opts) {
    if ((opts.windowBits == null || opts.windowBits === 0) && (mode === INFLATE || mode === GUNZIP || mode === UNZIP)) {
      windowBits = 0;
    } else {
      const min = Z_MIN_WINDOWBITS + (mode === GZIP ? 1 : 0);
      windowBits = checkRangesOrGetDefault(opts.windowBits, "options.windowBits", min, Z_MAX_WINDOWBITS, Z_DEFAULT_WINDOWBITS);
    }
    level = checkRangesOrGetDefault(opts.level, "options.level", Z_MIN_LEVEL, Z_MAX_LEVEL, Z_DEFAULT_LEVEL);
    memLevel = checkWholeOrGetDefault(opts.memLevel, "options.memLevel", Z_MIN_MEMLEVEL, Z_MAX_MEMLEVEL, Z_DEFAULT_MEMLEVEL);
    strategy = checkWholeOrGetDefault(opts.strategy, "options.strategy", Z_DEFAULT_STRATEGY, Z_FIXED, Z_DEFAULT_STRATEGY);
    dictionary = opts.dictionary;
    if (dictionary !== undefined && !ArrayBuffer.isView(dictionary)) {
      if (isAnyArrayBuffer(dictionary)) dictionary = Buffer.from(dictionary);
      else throw argType("options.dictionary", "an instance of Buffer, TypedArray, DataView, or ArrayBuffer", dictionary);
    }
  }
  const handle = new NativeZlib(mode);
  this._writeState = new Uint32Array(2);
  handle.init(windowBits, level, memLevel, strategy, this._writeState, processCallback, dictionary);
  Reflect.apply(ZlibBase, this, [opts, mode, handle, zlibDefaultOpts]);
  this._level = level;
  this._strategy = strategy;
}
Object.setPrototypeOf(Zlib.prototype, ZlibBase.prototype);
Object.setPrototypeOf(Zlib, ZlibBase);

Zlib.prototype.params = function params(this: any, level: any, strategy: any, callback?: any): void {
  checkRangesOrGetDefault(level, "level", Z_MIN_LEVEL, Z_MAX_LEVEL);
  checkRangesOrGetDefault(strategy, "strategy", Z_DEFAULT_STRATEGY, Z_FIXED);
  if (this._level !== level || this._strategy !== strategy) {
    this.flush(Z_SYNC_FLUSH, paramsAfterFlushCallback.bind(this, level, strategy, callback));
  } else if (callback) {
    (globalThis as any).process.nextTick(callback);
  }
};

function paramsAfterFlushCallback(this: any, level: number, strategy: number, callback: any): void {
  if (!this._handle) throw invalidState(CLOSED);
  this._handle.params(level, strategy, true);
  if (!this.destroyed) {
    this._level = level;
    this._strategy = strategy;
    if (callback) callback();
  }
}

function defineClass(name: string, base: any, mode: number, extra?: (this: any, opts: any) => void): any {
  const C: any = function (this: any, opts?: any) {
    if (!(this instanceof C)) return new C(opts);
    Reflect.apply(base, this, [opts, mode]);
    if (extra) extra.call(this, opts);
  };
  Object.defineProperty(C, "name", { value: name });
  Object.setPrototypeOf(C.prototype, base.prototype);
  Object.setPrototypeOf(C, base);
  return C;
}

export const Deflate = defineClass("Deflate", Zlib, DEFLATE);
export const Inflate = defineClass("Inflate", Zlib, INFLATE);
export const Gzip = defineClass("Gzip", Zlib, GZIP);
export const Gunzip = defineClass("Gunzip", Zlib, GUNZIP);
export const DeflateRaw = defineClass("DeflateRaw", Zlib, DEFLATERAW);
export const InflateRaw = defineClass("InflateRaw", Zlib, INFLATERAW);
export const Unzip = defineClass("Unzip", Zlib, UNZIP);

const kMaxBrotliParam = 8;
const kMaxZstdCParam = 402;

function Brotli(this: any, opts: any, mode: number): void {
  const params = new Uint32Array(kMaxBrotliParam + 1).fill(0xffffffff);
  if (opts?.params) {
    Object.keys(opts.params).forEach(origKey => {
      const key = +origKey;
      if (Number.isNaN(key) || key < 0 || key > kMaxBrotliParam || params[key] !== 0xffffffff) {
        throw nodeError(RangeError, "ERR_BROTLI_INVALID_PARAM", origKey + " is not a valid Brotli parameter");
      }
      const value = opts.params[origKey];
      if (typeof value !== "number" && typeof value !== "boolean") throw argType("options.params[key]", "of type number", value);
      params[key] = Number(value);
    });
  }
  const handle = new NativeBrotli(mode);
  this._writeState = new Uint32Array(2);
  if (!handle.init(params, this._writeState, processCallback)) {
    throw nodeError(Error, "ERR_ZLIB_INITIALIZATION_FAILED", "Initialization failed");
  }
  Reflect.apply(ZlibBase, this, [opts, mode, handle, brotliDefaultOpts]);
}
Object.setPrototypeOf(Brotli.prototype, ZlibBase.prototype);
Object.setPrototypeOf(Brotli, ZlibBase);

export const BrotliCompress = defineClass("BrotliCompress", Brotli, BROTLI_ENCODE);
export const BrotliDecompress = defineClass("BrotliDecompress", Brotli, BROTLI_DECODE);

function Zstd(this: any, opts: any, mode: number): void {
  const params = new Uint32Array(kMaxZstdCParam + 1).fill(0xffffffff);
  let pledgedSrcSize: any;
  if (opts?.params) {
    Object.keys(opts.params).forEach(origKey => {
      const key = +origKey;
      const ok = Number.isNaN(key) ? false : mode === ZSTD_COMPRESS ? zstdCKeys.has(key) : key === 100;
      if (!ok || params[key] !== 0xffffffff) {
        throw nodeError(RangeError, "ERR_ZSTD_INVALID_PARAM", origKey + " is not a valid zstd parameter");
      }
      const value = opts.params[origKey];
      if (typeof value !== "number" && typeof value !== "boolean") throw argType("options.params[key]", "of type number", value);
      params[key] = Number(value);
    });
  }
  if (opts?.pledgedSrcSize !== undefined) {
    const n = opts.pledgedSrcSize;
    if (typeof n !== "number") throw argType("options.pledgedSrcSize", "of type number", n);
    if (!Number.isInteger(n) || n < 0 || n > 4294967295) throw outOfRange("options.pledgedSrcSize", ">= 0 && <= 4294967295", n);
    pledgedSrcSize = n;
  }
  const handle = new NativeZstd(mode);
  this._writeState = new Uint32Array(2);
  if (!handle.init(params, pledgedSrcSize, this._writeState, processCallback)) {
    throw nodeError(Error, "ERR_ZLIB_INITIALIZATION_FAILED", "Initialization failed");
  }
  Reflect.apply(ZlibBase, this, [opts, mode, handle, zstdDefaultOpts]);
}
Object.setPrototypeOf(Zstd.prototype, ZlibBase.prototype);
Object.setPrototypeOf(Zstd, ZlibBase);

export const ZstdCompress = defineClass("ZstdCompress", Zstd, ZSTD_COMPRESS);
export const ZstdDecompress = defineClass("ZstdDecompress", Zstd, ZSTD_DECOMPRESS);

// the classes the stream classes' prototypes lead to are named as Node's are
Object.defineProperty(Zlib, "name", { value: "Zlib" });
Object.defineProperty(Brotli, "name", { value: "Brotli" });
Object.defineProperty(Zstd, "name", { value: "Zstd" });
Object.defineProperty(ZlibBase, "name", { value: "ZlibBase" });

// ---- the one-shot functions

function zlibBuffer(engine: any, buffer: any, callback: any): void {
  validateFunction(callback, "callback");
  if (ArrayBuffer.isView(buffer) && !(buffer instanceof Uint8Array)) {
    buffer = Buffer.from(buffer.buffer, buffer.byteOffset, buffer.byteLength);
  } else if (isAnyArrayBuffer(buffer)) {
    buffer = Buffer.from(buffer);
  }
  engine.buffers = null;
  engine.nread = 0;
  engine.cb = callback;
  engine.on("data", zlibBufferOnData);
  engine.on("error", zlibBufferOnError);
  engine.on("end", zlibBufferOnEnd);
  engine.end(buffer);
}

function zlibBufferOnData(this: any, chunk: any): void {
  if (!this.buffers) this.buffers = [chunk];
  else this.buffers.push(chunk);
  this.nread += chunk.length;
  if (this.nread > this._maxOutputLength) {
    this.close();
    this._ended = true;
    this.cb(nodeError(RangeError, "ERR_BUFFER_TOO_LARGE", "Cannot create a Buffer larger than " + this._maxOutputLength + " bytes"));
  }
}

function zlibBufferOnError(this: any, err: any): void {
  this.removeAllListeners("end");
  this.cb(err);
}

function zlibBufferOnEnd(this: any): void {
  if (this._ended) return;
  let buf: any;
  if (this.nread === 0) buf = Buffer.alloc(0);
  else buf = exact(this.buffers.map(uint8), this.nread);
  this.close();
  if (this._info) this.cb(null, { buffer: buf, engine: this });
  else this.cb(null, buf);
}

function zlibBufferSync(engine: any, buffer: any): any {
  if (typeof buffer === "string") {
    buffer = Buffer.from(buffer);
  } else if (!ArrayBuffer.isView(buffer)) {
    if (isAnyArrayBuffer(buffer)) buffer = Buffer.from(buffer);
    else throw argType("buffer", "of type string or an instance of Buffer, TypedArray, DataView, or ArrayBuffer", buffer);
  }
  buffer = processChunkSync(engine, buffer, engine._finishFlushFlag);
  if (engine._info) return { buffer, engine };
  return buffer;
}

function wrap(Cls: any): [any, any] {
  const sync = (buffer: any, opts?: any) => zlibBufferSync(new Cls(opts), buffer);
  const async_ = (buffer: any, opts: any, callback?: any) => {
    if (typeof opts === "function") {
      callback = opts;
      opts = {};
    }
    // Bun's convenience method of zstd compression: the pledged source size is the buffer's, so that the frame header holds the
    // content size (as the synchronous form's single write does)
    if (Cls === ZstdCompress) {
      let size = 0;
      if (typeof buffer === "string") size = Buffer.byteLength(buffer);
      else if (ArrayBuffer.isView(buffer) || buffer instanceof ArrayBuffer || (typeof SharedArrayBuffer !== "undefined" && buffer instanceof SharedArrayBuffer)) size = buffer.byteLength;
      if (!opts?.pledgedSrcSize && size > 0) opts = { ...opts, pledgedSrcSize: size };
    }
    return zlibBuffer(new Cls(opts), buffer, callback);
  };
  return [sync, async_];
}

const exportsObj: any = { codes, constants, Deflate, Inflate, Gzip, Gunzip, DeflateRaw, InflateRaw, Unzip, BrotliCompress,
  BrotliDecompress, ZstdCompress, ZstdDecompress };

const factories: [string, any][] = [
  ["Deflate", Deflate], ["Inflate", Inflate], ["Gzip", Gzip], ["Gunzip", Gunzip], ["DeflateRaw", DeflateRaw],
  ["InflateRaw", InflateRaw], ["Unzip", Unzip], ["BrotliCompress", BrotliCompress], ["BrotliDecompress", BrotliDecompress],
  ["ZstdCompress", ZstdCompress], ["ZstdDecompress", ZstdDecompress],
];
const fnNames: Record<string, string> = {
  Deflate: "deflate", Inflate: "inflate", Gzip: "gzip", Gunzip: "gunzip", DeflateRaw: "deflateRaw", InflateRaw: "inflateRaw",
  Unzip: "unzip", BrotliCompress: "brotliCompress", BrotliDecompress: "brotliDecompress", ZstdCompress: "zstdCompress",
  ZstdDecompress: "zstdDecompress",
};
for (const [name, Cls] of factories) {
  const [sync, async_] = wrap(Cls);
  const fn = fnNames[name];
  Object.defineProperty(sync, "name", { value: fn + "Sync" });
  Object.defineProperty(async_, "name", { value: fn });
  exportsObj[fn] = async_;
  exportsObj[fn + "Sync"] = sync;
  exportsObj["create" + name] = function (opts?: any) {
    return new Cls(opts);
  };
  Object.defineProperty(exportsObj["create" + name], "name", { value: "create" + name });
}

// crc32(data, value): the CRC-32 of a string (its UTF-8) or of the bytes, continued from value
export function crc32(data: any, value: any = 0): number {
  if (typeof data !== "string" && !ArrayBuffer.isView(data)) {
    throw argType("data", "of type string or an instance of Buffer, TypedArray, or DataView", data);
  }
  if (typeof value !== "number") throw argType("value", "of type number", value);
  if (!Number.isInteger(value) || value < 0 || value > 4294967295) outOfRangeValue(value);
  const bytes = typeof data === "string" ? Buffer.from(data) : uint8(data);
  return zn.crc32(bytes, value);
}

function outOfRangeValue(v: any): never {
  throw outOfRange("value", ">= 0 and <= 4294967295", v);
}
exportsObj.crc32 = crc32;

// the deprecated constants Node still exports on the module
for (const [k, v] of Object.entries(constants)) {
  if (k.startsWith("BROTLI") || k.startsWith("ZSTD")) continue;
  Object.defineProperty(exportsObj, k, { enumerable: false, value: v, writable: false });
}

export const {
  deflate, deflateSync, deflateRaw, deflateRawSync, gzip, gzipSync, inflate, inflateSync, inflateRaw, inflateRawSync,
  gunzip, gunzipSync, unzip, unzipSync, createDeflate, createDeflateRaw, createGzip, createInflate, createInflateRaw,
  createGunzip, createUnzip, brotliCompress, brotliCompressSync, brotliDecompress, brotliDecompressSync,
  createBrotliCompress, createBrotliDecompress, zstdCompress, zstdCompressSync, zstdDecompress, zstdDecompressSync,
  createZstdCompress, createZstdDecompress,
} = exportsObj;
export default exportsObj;
