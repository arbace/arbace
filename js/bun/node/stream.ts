// the streams below follow Node's lib/internal/streams/{legacy,readable,writable,duplex,transform,from,end-of-stream,pipeline,
// destroy}.js function for function (nodejs/node), whose notice follows (LICENSE.md, "Node.js").
// destroyImpl, construct and the scheduling are Arbace's own.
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
// node:stream (doc/js/SPEC.md §17.2's JS10.4) as Node's documentation states it (stream.md): Stream (the legacy
// EventEmitter with pipe), Readable (paused and flowing modes, 'readable' and 'data', push, unshift, read(n),
// setEncoding, pipe and unpipe with backpressure, async iteration, Readable.from), Writable (write's callback and
// 'drain', cork and uncork, writev, end, 'finish'), Duplex, Transform, PassThrough; construct and destroy with
// 'close' and 'error'; finished, pipeline, compose, duplexPair, the operators (internal/stream/), addAbortSignal, the promises
// of node:stream/promises; the adapters to and from WHATWG streams; objectMode and highWaterMark (64 KiB, 16 objects). The order of its events in a tick follows
// the documentation's, and where it is silent this layer's own scheduling (process.nextTick as a microtask).
import EventEmitter from "node:events";
import { Buffer } from "node:buffer";
import { StringDecoder } from "node:string_decoder";
import { argType, argValue, nodeError, nextTick, AbortError, validateBoolean, validateFunction, validateInteger, validateObject } from "arbace:layer/internal/errors";
import { makeDuplexPair } from "arbace:layer/internal/stream/duplexpair";
import { makeCompose, makeDuplexFrom } from "arbace:layer/internal/stream/duplexify";
import { installOperators, validateAbortSignal } from "arbace:layer/internal/stream/operators";
import web from "arbace:native/web";

// a WHATWG ReadableStream's state (JS10.16: isReadable, isErrored and isDisturbed report it as Node does)
const webStreamState = web.get("$readableStreamState");
const webStreamWatch = web.get("$readableStreamWatch");
const webStreamError = web.get("$readableStreamError");
const webWritableError = web.get("$writableStreamError");
const webWritableWatch = web.get("$writableStreamWatch");

const kDestroyed = Symbol("destroyed");

function errStreamDestroyed(op: string): any {
  return nodeError(Error, "ERR_STREAM_DESTROYED", "Cannot call " + op + " after a stream was destroyed");
}

export function Stream(this: any, opts?: any): any {
  (EventEmitter as any).call(this, opts);
}
Object.setPrototypeOf(Stream.prototype, EventEmitter.prototype);
Object.setPrototypeOf(Stream, EventEmitter);

(Stream.prototype as any).pipe = function (dest: any, options?: any) {
  const source = this;
  const ondata = (chunk: any) => {
    if (dest.writable && dest.write(chunk) === false && source.pause) source.pause();
  };
  source.on("data", ondata);
  const ondrain = () => {
    if (source.readable && source.resume) source.resume();
  };
  dest.on("drain", ondrain);
  if (!options || options.end !== false) source.on("end", () => dest.end());
  dest.emit("pipe", source);
  return dest;
};

let defaultHighWaterMark = 64 * 1024;
let defaultObjectHighWaterMark = 16;
export function getDefaultHighWaterMark(objectMode: boolean): number {
  return objectMode ? defaultObjectHighWaterMark : defaultHighWaterMark;
}
export function setDefaultHighWaterMark(objectMode: boolean, value: number): void {
  validateInteger(value, "value", 0);
  if (objectMode) defaultObjectHighWaterMark = value;
  else defaultHighWaterMark = value;
}

function hwmOf(opts: any, key: string, objectMode: boolean): number {
  // highWaterMark, when given, is both sides' (stream.md's "new stream.Duplex(options)")
  const v = opts?.highWaterMark ?? opts?.[key];
  if (v === undefined || v === null) return getDefaultHighWaterMark(objectMode);
  if (typeof v !== "number" || !(v >= 0) || !Number.isFinite(v) && v !== Infinity) {
    if (opts.highWaterMark === v) key = "highWaterMark";
    throw nodeError(TypeError, "ERR_INVALID_ARG_VALUE", "The property 'options." + key + "' is invalid. Received " + v);
  }
  return Math.floor(v);
}

function chunkLen(state: any, chunk: any): number {
  return state.objectMode ? 1 : chunk.length;
}

// destroy's common work: once, the _destroy hook, then 'error' (unless none) and 'close' on the next tick.
function destroyImpl(this: any, err: any, cb?: any): any {
  const r = this._readableState, w = this._writableState;
  const s = r || w;
  if (s[kDestroyed]) {
    if (typeof cb === "function") cb(err);
    return this;
  }
  if (err && !(err instanceof Error) && typeof err !== "object") err = new Error(String(err));
  for (const x of [r, w]) {
    if (!x) continue;
    x[kDestroyed] = true;
    x.destroyed = true;
    // the error is the stream's from here on, before _destroy has run
    if (err) x.errored ??= err;
  }
  const go = () => {
    let called = false;
    const over = (e: any) => {
      if (called) return;
      called = true;
      const er = e ?? err;
      if (er) {
        if (r) r.errored = er;
        if (w) w.errored = er;
      }
      nextTick(() => {
        if (er && !(r?.errorEmitted || w?.errorEmitted)) {
          if (r) r.errorEmitted = true;
          if (w) w.errorEmitted = true;
          this.emit("error", er);
        }
        if ((r?.emitClose ?? w?.emitClose) !== false) {
          if (r) r.closeEmitted = true;
          if (w) w.closeEmitted = true;
          this.emit("close");
        } else {
          if (r) r.closeEmitted = true;
          if (w) w.closeEmitted = true;
        }
        if (typeof cb === "function") cb(er);
      });
    };
    try {
      this._destroy(err ?? null, over);
    } catch (e) {
      over(e);
    }
  };
  if (s.constructing) this.once(kConstructed, go);
  else go();
  return this;
}

const kConstructed = Symbol("constructed");

// giveUp destroys a stream someone else still holds (a consumer that leaves early, a pipeline that failed): an AbortError when it
// was not over and no error is given
function giveUp(stream: any, err?: any): void {
  if (!stream || stream.destroyed) return;
  if (!err && (stream.readable || stream.writable)) err = new AbortError();
  if (typeof stream.destroy === "function") stream.destroy(err);
  else if (typeof stream.close === "function") stream.close();
}

// [Symbol.asyncDispose]: the stream destroyed (with an AbortError when its data was not through), done when it is closed
function dispose(stream: any, over: boolean): Promise<void> {
  let error: any;
  if (!stream.destroyed) {
    error = over ? null : new AbortError();
    stream.destroy(error);
  }
  return new Promise((resolve, reject) => eos(stream, {}, (e: any) => (e && e !== error ? reject(e) : resolve())));
}

function construct(stream: any): void {
  if (typeof stream._construct !== "function") return;
  const r = stream._readableState, w = stream._writableState;
  if (r) r.constructing = true;
  if (w) w.constructing = true;
  nextTick(() => {
    let called = false;
    stream._construct((err: any) => {
      if (called) return;
      called = true;
      if (r) r.constructing = false;
      if (w) w.constructing = false;
      if (err) {
        if (r) r.destroyed = false, r[kDestroyed] = false;
        stream.destroy(err);
      } else {
        stream.emit(kConstructed);
        if (r && r.needReadable !== false && !r.ended) maybeReadMore(stream, r);
        if (r && r.flowing) flow(stream);
        if (w) {
          clearBuffer(stream, w);
          finishMaybe(stream, w);
        }
      }
      if (err) stream.emit(kConstructed);
    });
  });
}

// Readable

class ReadableState {
  objectMode: boolean;
  highWaterMark: number;
  buffer: any[] = [];
  length = 0;
  pipes: any[] = [];
  flowing: boolean | null = null;
  ended = false;
  endEmitted = false;
  reading = false;
  constructing = false;
  sync = true;
  needReadable = false;
  emittedReadable = false;
  readableListening = false;
  resumeScheduled = false;
  errorEmitted = false;
  emitClose: boolean;
  autoDestroy: boolean;
  destroyed = false;
  errored: any = null;
  closed = false;
  closeEmitted = false;
  defaultEncoding: string;
  awaitDrainWriters: any = null;
  multiAwaitDrain = false;
  readingMore = false;
  dataEmitted = false;
  decoder: any = null;
  encoding: string | null = null;
  paused: boolean | null = null;
  [kDestroyed] = false;
  constructor(opts: any, isDuplex: boolean) {
    this.objectMode = !!(opts?.objectMode || (isDuplex && opts?.readableObjectMode));
    this.highWaterMark = hwmOf(opts, isDuplex ? "readableHighWaterMark" : "highWaterMark", this.objectMode);
    this.emitClose = opts?.emitClose !== false;
    this.autoDestroy = opts?.autoDestroy !== false;
    this.defaultEncoding = opts?.defaultEncoding || "utf8";
    if (opts?.encoding) {
      this.decoder = new StringDecoder(opts.encoding);
      this.encoding = this.decoder.encoding;
    }
  }
}

export function Readable(this: any, opts?: any): any {
  if (!(this instanceof Readable)) return new (Readable as any)(opts);
  const isDuplex = this instanceof Duplex;
  this._readableState = new ReadableState(opts, isDuplex);
  if (opts) {
    if (typeof opts.read === "function") this._read = opts.read;
    if (typeof opts.destroy === "function") this._destroy = opts.destroy;
    if (typeof opts.construct === "function") this._construct = opts.construct;
    if (opts.signal && !isDuplex) addAbortSignal(opts.signal, this);
  }
  (Stream as any).call(this, opts);
  construct(this);
}
Object.setPrototypeOf(Readable.prototype, Stream.prototype);
Object.setPrototypeOf(Readable, Stream);

const RP: any = Readable.prototype;

RP.destroy = destroyImpl;
RP._undestroy = function () {
  const r = this._readableState;
  r.destroyed = r[kDestroyed] = false;
  r.ended = r.endEmitted = r.errorEmitted = r.closeEmitted = false;
  r.errored = null;
};
RP._destroy = function (err: any, cb: any) {
  cb(err);
};
RP[EventEmitter.captureRejectionSymbol] = function (err: any) {
  this.destroy(err);
};

RP[Symbol.asyncDispose] = function () {
  return dispose(this, this.readableEnded);
};

RP.push = function (chunk: any, encoding?: string) {
  return addChunk(this, chunk, encoding, false);
};
RP.unshift = function (chunk: any, encoding?: string) {
  return addChunk(this, chunk, encoding, true);
};

function addChunk(stream: any, chunk: any, encoding: any, front: boolean): boolean {
  const state = stream._readableState;
  if (chunk === null) {
    state.reading = false;
    onEofChunk(stream, state);
    return false;
  }
  if (!state.objectMode) {
    if (typeof chunk === "string") {
      encoding = encoding || state.defaultEncoding;
      if (state.encoding !== encoding) {
        if (front && state.encoding) chunk = Buffer.from(chunk, encoding).toString(state.encoding);
        else {
          chunk = Buffer.from(chunk, encoding);
          encoding = "";
        }
      }
    } else if (chunk instanceof Uint8Array) {
      if (!(chunk instanceof Buffer)) chunk = Buffer.from(chunk.buffer, chunk.byteOffset, chunk.byteLength);
      encoding = "";
    } else if (chunk !== undefined) {
      const e = argType("chunk", "of type string or an instance of Buffer or Uint8Array", chunk);
      stream.destroy(e);
      return false;
    }
  }
  if (state.destroyed) return false;
  if (front) {
    if (state.endEmitted) {
      stream.destroy(nodeError(Error, "ERR_STREAM_UNSHIFT_AFTER_END_EVENT", "stream.unshift() after end event"));
      return false;
    }
  } else if (state.ended) {
    stream.destroy(nodeError(Error, "ERR_STREAM_PUSH_AFTER_EOF", "stream.push() after EOF"));
    return false;
  }
  if (!front) state.reading = false;
  if (chunk === undefined || (!state.objectMode && chunk.length === 0)) {
    if (!front) maybeReadMore(stream, state);
    return state.length < state.highWaterMark || state.length === 0;
  }
  if (state.decoder && !encoding && !front) {
    chunk = state.decoder.write(chunk);
    if (chunk.length === 0) {
      maybeReadMore(stream, state);
      return state.length < state.highWaterMark;
    }
  }
  if (state.flowing && state.length === 0 && !state.sync && stream.listenerCount("data") > 0) {
    state.dataEmitted = true;
    stream.emit("data", chunk);
  } else {
    state.length += chunkLen(state, chunk);
    if (front) state.buffer.unshift(chunk);
    else state.buffer.push(chunk);
    if (state.needReadable) emitReadable(stream);
  }
  maybeReadMore(stream, state);
  return !state.ended && (state.length < state.highWaterMark || state.length === 0);
}

function onEofChunk(stream: any, state: any): void {
  if (state.ended) return;
  if (state.decoder) {
    const tail = state.decoder.end();
    if (tail && tail.length) {
      state.buffer.push(tail);
      state.length += state.objectMode ? 1 : tail.length;
    }
  }
  state.ended = true;
  if (state.sync) emitReadable(stream);
  else {
    state.needReadable = false;
    state.emittedReadable = true;
    emitReadable_(stream);
  }
}

function emitReadable(stream: any): void {
  const state = stream._readableState;
  state.needReadable = false;
  if (!state.emittedReadable) {
    state.emittedReadable = true;
    nextTick(() => emitReadable_(stream));
  }
}

function emitReadable_(stream: any): void {
  const state = stream._readableState;
  if (!state.destroyed && !state.errored && (state.length || state.ended)) {
    stream.emit("readable");
    state.emittedReadable = false;
  }
  state.needReadable = !state.flowing && !state.ended && state.length <= state.highWaterMark;
  flow(stream);
}

function maybeReadMore(stream: any, state: any): void {
  // not while a read is under way: its push schedules it
  if (!state.readingMore && !state.reading && !state.constructing) {
    state.readingMore = true;
    nextTick(() => {
      while (!state.reading && !state.ended && (state.length < state.highWaterMark || (state.flowing && state.length === 0))) {
        const len = state.length;
        stream.read(0);
        if (len === state.length) break;
      }
      state.readingMore = false;
    });
  }
}

function howMuchToRead(n: number, state: any): number {
  if (n <= 0 || (state.length === 0 && state.ended)) return 0;
  if (state.objectMode) return 1;
  if (Number.isNaN(n)) {
    // one buffered chunk a read() (nodejs/node#60441), flowing or not; with a decoder the whole text, but for a flowing stream
    if (state.length && (!state.decoder || state.flowing)) return chunkLen(state, state.buffer[0]);
    return state.length;
  }
  if (n <= state.length) return n;
  return state.ended ? state.length : 0;
}

function fromList(n: number, state: any): any {
  if (state.length === 0) return null;
  let ret: any;
  if (state.objectMode) ret = state.buffer.shift();
  else if (!n || n >= state.length) {
    if (state.decoder) ret = state.buffer.join("");
    else if (state.buffer.length === 1) ret = state.buffer[0];
    else ret = Buffer.concat(state.buffer, state.length);
    state.buffer = [];
  } else {
    const first = state.buffer[0];
    if (n < first.length) {
      ret = first.slice(0, n);
      state.buffer[0] = first.slice(n);
    } else if (n === first.length) ret = state.buffer.shift();
    else if (state.decoder) {
      ret = "";
      while (ret.length < n) {
        const c = state.buffer[0];
        const need = n - ret.length;
        if (c.length <= need) {
          ret += c;
          state.buffer.shift();
        } else {
          ret += c.slice(0, need);
          state.buffer[0] = c.slice(need);
        }
      }
    } else {
      ret = Buffer.allocUnsafe(n);
      let at = 0;
      while (at < n) {
        const c = state.buffer[0];
        const need = n - at;
        if (c.length <= need) {
          ret.set(c, at);
          at += c.length;
          state.buffer.shift();
        } else {
          ret.set(c.subarray(0, need), at);
          state.buffer[0] = c.subarray(need);
          at += need;
        }
      }
    }
  }
  return ret;
}

RP.read = function (n?: number) {
  const state = this._readableState;
  if (n === undefined) n = NaN;
  else if (typeof n !== "number") n = parseInt(n as any, 10);
  const nOrig = n;
  if (n > state.highWaterMark) {
    let h = 1;
    while (h < n) h *= 2;
    state.highWaterMark = h;
  }
  if (n !== 0) state.emittedReadable = false;
  if (n === 0 && state.needReadable && ((state.highWaterMark !== 0 ? state.length >= state.highWaterMark : state.length > 0) || state.ended)) {
    if (state.length === 0 && state.ended) endReadable(this);
    else emitReadable(this);
    return null;
  }
  n = howMuchToRead(n as number, state);
  if (n === 0 && state.ended) {
    if (state.length === 0) endReadable(this);
    return null;
  }
  let doRead = state.needReadable;
  if (state.length === 0 || state.length - (n as number) < state.highWaterMark) doRead = true;
  if (state.ended || state.reading || state.destroyed || state.errored || state.constructing) doRead = false;
  else if (doRead) {
    state.reading = true;
    state.sync = true;
    if (state.length === 0) state.needReadable = true;
    try {
      this._read(state.highWaterMark);
    } catch (e) {
      this.destroy(e);
    }
    state.sync = false;
    if (!state.reading) n = howMuchToRead(nOrig, state);
  }
  let ret = (n as number) > 0 ? fromList(n as number, state) : null;
  if (ret === null) {
    state.needReadable = state.length <= state.highWaterMark;
    n = 0;
  } else {
    state.length -= state.objectMode ? 1 : ret.length;
    if (state.multiAwaitDrain) state.awaitDrainWriters.clear();
    else state.awaitDrainWriters = null;
  }
  if (state.length === 0) {
    if (!state.ended) state.needReadable = true;
    if (nOrig !== n && state.ended) endReadable(this);
  }
  if (ret !== null && !state.errorEmitted && !state.closeEmitted) {
    state.dataEmitted = true;
    this.emit("data", ret);
  }
  return ret;
};

RP._read = function () {
  throw nodeError(Error, "ERR_METHOD_NOT_IMPLEMENTED", "The _read() method is not implemented");
};

function endReadable(stream: any): void {
  const state = stream._readableState;
  if (!state.endEmitted) {
    state.ended = true;
    nextTick(() => endReadableNT(state, stream));
  }
}

function endReadableNT(state: any, stream: any): void {
  if (!state.errored && !state.closeEmitted && !state.endEmitted && state.length === 0) {
    state.endEmitted = true;
    stream.emit("end");
    const w = stream._writableState;
    const autoDestroy = !w || (w.autoDestroy && (w.finished || w.writable === false));
    if (state.autoDestroy && autoDestroy) stream.destroy();
  }
}

RP.setEncoding = function (enc: string) {
  const state = this._readableState;
  const dec = new StringDecoder(enc);
  state.decoder = dec;
  state.encoding = dec.encoding;
  let content = "";
  for (const c of state.buffer) content += dec.write(c);
  state.buffer = content ? [content] : [];
  state.length = content.length;
  return this;
};

RP.on = function (ev: any, fn: any) {
  const res = Stream.prototype.on.call(this, ev, fn);
  const state = this._readableState;
  if (ev === "data") {
    state.readableListening = this.listenerCount("readable") > 0;
    if (state.flowing !== false) this.resume();
  } else if (ev === "readable") {
    if (!state.endEmitted && !state.readableListening) {
      state.readableListening = state.needReadable = true;
      state.flowing = false;
      state.emittedReadable = false;
      if (state.length) emitReadable(this);
      else if (!state.reading) nextTick(() => this.read(0));
    }
  }
  return res;
};
RP.addListener = RP.on;

RP.removeListener = function (ev: any, fn: any) {
  const res = Stream.prototype.removeListener.call(this, ev, fn);
  if (ev === "readable") nextTick(() => updateReadableListening(this));
  return res;
};
RP.off = RP.removeListener;
RP.removeAllListeners = function (ev?: any) {
  const res = (Stream.prototype as any).removeAllListeners.apply(this, arguments);
  if (ev === "readable" || ev === undefined) nextTick(() => updateReadableListening(this));
  return res;
};

function updateReadableListening(self: any): void {
  const state = self._readableState;
  state.readableListening = self.listenerCount("readable") > 0;
  if (state.resumeScheduled && state.paused === false) state.flowing = true;
  else if (self.listenerCount("data") > 0) self.resume();
  else if (!state.readableListening) state.flowing = null;
}

RP.resume = function () {
  const state = this._readableState;
  // over and destroyed: nothing is left to flow (Node 26 stops at destroyed alone, which strands the last chunks of a stream that
  // sets its own destroyed before push(null), as Bun notes; its tests state both)
  if (state.destroyed && state.endEmitted) return this;
  if (!state.flowing) {
    state.flowing = !state.readableListening;
    if (!state.resumeScheduled) {
      state.resumeScheduled = true;
      nextTick(() => {
        if (!state.reading) this.read(0);
        state.resumeScheduled = false;
        this.emit("resume");
        flow(this);
        if (state.flowing && !state.reading) this.read(0);
      });
    }
  }
  state.paused = false;
  return this;
};

RP.pause = function () {
  const state = this._readableState;
  if (state.destroyed) return this;
  if (state.flowing !== false) {
    state.flowing = false;
    this.emit("pause");
  }
  state.paused = true;
  return this;
};

RP.isPaused = function () {
  const state = this._readableState;
  return state.paused === true || state.flowing === false;
};

function flow(stream: any): void {
  const state = stream._readableState;
  while (state.flowing && stream.read() !== null);
}

RP.pipe = function (dest: any, opts?: any) {
  const src = this;
  const state = this._readableState;
  state.pipes.push(dest);
  const doEnd = (!opts || opts.end !== false) && !dest._isStdio;
  const endFn = doEnd ? onend : unpipe;
  if (state.endEmitted) nextTick(endFn);
  else src.once("end", endFn);
  dest.on("unpipe", onunpipe);
  function onunpipe(readable: any, info: any) {
    if (readable === src && info && info.hasUnpiped === false) {
      info.hasUnpiped = true;
      cleanup();
    }
  }
  function onend() {
    dest.end();
  }
  let ondrain: any;
  let cleanedUp = false;
  function cleanup() {
    dest.removeListener("close", onclose);
    dest.removeListener("finish", onfinish);
    if (ondrain) dest.removeListener("drain", ondrain);
    dest.removeListener("error", onerror);
    dest.removeListener("unpipe", onunpipe);
    src.removeListener("end", onend);
    src.removeListener("end", unpipe);
    src.removeListener("data", ondata);
    cleanedUp = true;
    if (ondrain && state.awaitDrainWriters && (!dest._writableState || dest._writableState.needDrain)) ondrain();
  }
  function pause() {
    if (!cleanedUp) {
      if (state.pipes.length === 1 && state.pipes[0] === dest) {
        state.awaitDrainWriters = dest;
        state.multiAwaitDrain = false;
      } else if (state.pipes.length > 1 && state.pipes.includes(dest)) {
        if (!state.multiAwaitDrain) {
          state.multiAwaitDrain = true;
          state.awaitDrainWriters = new Set(state.awaitDrainWriters ? [state.awaitDrainWriters] : []);
        }
        state.awaitDrainWriters.add(dest);
      }
      src.pause();
    }
    if (!ondrain) {
      ondrain = () => {
        if (state.awaitDrainWriters === dest) state.awaitDrainWriters = null;
        else if (state.multiAwaitDrain) state.awaitDrainWriters.delete(dest);
        if ((!state.awaitDrainWriters || state.awaitDrainWriters.size === 0) && src.listenerCount("data")) {
          src.resume();
        }
      };
      dest.on("drain", ondrain);
    }
  }
  src.on("data", ondata);
  function ondata(chunk: any) {
    if (dest.write(chunk) === false) pause();
  }
  function onerror(er: any) {
    unpipe();
    dest.removeListener("error", onerror);
    if (dest.listenerCount("error") === 0) {
      const s = dest._writableState || dest._readableState;
      if (s && !s.errorEmitted) dest.destroy(er);
      else dest.emit("error", er);
    }
  }
  dest.prependListener("error", onerror);
  function onclose() {
    dest.removeListener("finish", onfinish);
    unpipe();
  }
  dest.once("close", onclose);
  function onfinish() {
    dest.removeListener("close", onclose);
    unpipe();
  }
  dest.once("finish", onfinish);
  function unpipe() {
    src.unpipe(dest);
  }
  dest.emit("pipe", src);
  if (dest.writableNeedDrain === true) pause();
  else if (!state.flowing) src.resume();
  return dest;
};

RP.unpipe = function (dest?: any) {
  const state = this._readableState;
  if (state.pipes.length === 0) return this;
  if (!dest) {
    const dests = state.pipes;
    state.pipes = [];
    this.pause();
    for (const d of dests) d.emit("unpipe", this, { hasUnpiped: false });
    return this;
  }
  const i = state.pipes.indexOf(dest);
  if (i === -1) return this;
  state.pipes.splice(i, 1);
  if (state.pipes.length === 0) this.pause();
  dest.emit("unpipe", this, { hasUnpiped: false });
  return this;
};

RP.wrap = function (stream: any) {
  let paused = false;
  stream.on("data", (chunk: any) => {
    if (!this.push(chunk) && stream.pause) {
      paused = true;
      stream.pause();
    }
  });
  stream.on("end", () => this.push(null));
  stream.on("error", (err: any) => this.destroy(err));
  stream.on("close", () => this.destroy());
  stream.on("destroy", () => this.destroy());
  this._read = () => {
    if (paused && stream.resume) {
      paused = false;
      stream.resume();
    }
  };
  return this;
};

// Readable.wrap: a Readable over an old-style stream, which it destroys with itself
(Readable as any).wrap = function (src: any, options?: any) {
  return new (Readable as any)({
    objectMode: src.readableObjectMode ?? src.objectMode ?? true,
    ...options,
    destroy(err: any, cb: any) {
      giveUp(src, err);
      cb(err);
    },
  }).wrap(src);
};

// Readable.prototype.compose: the stream and STREAM as one Duplex
RP.compose = function compose(stream: any, options?: any) {
  if (options !== undefined && options !== null) {
    validateObject(options, "options");
    validateAbortSignal(options.signal, "options.signal");
  }
  const d = composeStreams(this, stream);
  if (options?.signal) addAbortSignal(options.signal, d);
  return d;
};

RP[Symbol.asyncIterator] = function () {
  return iterate(this, { destroyOnReturn: true });
};
RP.iterator = function (options?: any) {
  if (options !== undefined) validateObject(options, "options");
  return iterate(this, { destroyOnReturn: options?.destroyOnReturn !== false });
};

async function* iterate(stream: any, opts: any): AsyncGenerator<any> {
  let wake: any = null;
  const next = () => {
    if (wake) {
      const w = wake;
      wake = null;
      w();
    }
  };
  stream.on("readable", next);
  let error: any;
  let done = false;
  const cleanup = eos(stream, { writable: false }, (err: any) => {
    error = err ? aggregate(error, err) : null;
    done = true;
    next();
  });
  try {
    for (;;) {
      const chunk = stream.destroyed ? null : stream.read();
      if (chunk !== null) yield chunk;
      else if (error) throw error;
      else if (error === null || done) return;
      else await new Promise((r) => (wake = r));
    }
  } catch (e) {
    error = aggregate(error, e);
    throw error;
  } finally {
    if ((error || opts.destroyOnReturn !== false) && (error === undefined || stream._readableState.autoDestroy)) {
      giveUp(stream);
    } else {
      stream.off("readable", next);
      cleanup();
    }
  }
}

function aggregate(a: any, b: any): any {
  return a ?? b;
}

for (const [name, get] of Object.entries({
  readable: function (this: any) {
    const r = this._readableState;
    return !!r && r.readable !== false && !r.destroyed && !r.errorEmitted && !r.endEmitted;
  },
  readableDidRead: function (this: any) {
    return this._readableState.dataEmitted;
  },
  readableAborted: function (this: any) {
    const r = this._readableState;
    return !!(r.readable !== false && (r.destroyed || r.errored) && !r.endEmitted);
  },
  readableHighWaterMark: function (this: any) {
    return this._readableState.highWaterMark;
  },
  readableBuffer: function (this: any) {
    return this._readableState.buffer;
  },
  readableFlowing: function (this: any) {
    return this._readableState.flowing;
  },
  readableLength: function (this: any) {
    return this._readableState.length;
  },
  readableObjectMode: function (this: any) {
    return this._readableState.objectMode;
  },
  readableEncoding: function (this: any) {
    return this._readableState.encoding;
  },
  errored: function (this: any) {
    return (this._readableState || this._writableState).errored;
  },
  closed: function (this: any) {
    return (this._readableState || this._writableState).closeEmitted;
  },
  destroyed: function (this: any) {
    return !!(this._readableState || this._writableState)?.destroyed;
  },
  readableEnded: function (this: any) {
    return this._readableState.endEmitted;
  },
})) {
  const desc: any = { get, configurable: true, enumerable: false };
  if (name === "readable") {
    desc.set = function (this: any, v: boolean) {
      if (this._readableState) this._readableState.readable = !!v;
    };
  }
  if (name === "readableFlowing") {
    desc.set = function (this: any, v: any) {
      this._readableState.flowing = v;
    };
  }
  if (name === "destroyed") {
    desc.set = function (this: any, v: boolean) {
      for (const s of [this._readableState, this._writableState]) if (s) s.destroyed = s[kDestroyed] = v;
    };
  }
  Object.defineProperty(RP, name, desc);
}

(Readable as any).from = (iterable: any, opts?: any) => fromIterable(Readable, iterable, opts);

// fromIterable: a CTOR (Readable, or Duplex for Duplex.from's) that reads ITERABLE, one item a turn of its reader; destroyed, it
// closes the iterator: throw with the error, then return unless that ended it
function fromIterable(Ctor: any, iterable: any, opts?: any): any {
  if (typeof iterable === "string" || iterable instanceof Uint8Array) {
    return new Ctor({
      objectMode: true,
      ...opts,
      read() {
        this.push(iterable);
        this.push(null);
      },
    });
  }
  let it: any;
  let isAsync = false;
  if (iterable && typeof iterable[Symbol.asyncIterator] === "function") {
    it = iterable[Symbol.asyncIterator]();
    isAsync = true;
  } else if (iterable && typeof iterable[Symbol.iterator] === "function") it = iterable[Symbol.iterator]();
  else throw argType("iterable", "an instance of Iterable", iterable);
  let reading = false;
  const r = new Ctor({
    objectMode: true,
    highWaterMark: 1,
    ...opts,
    read() {
      if (reading) return;
      reading = true;
      (async () => {
        try {
          for (;;) {
            const { value, done } = isAsync ? await it.next() : it.next();
            if (done) {
              r.push(null);
              break;
            }
            const v = value && typeof value.then === "function" ? await value : value;
            if (v === null) {
              reading = false;
              throw nodeError(TypeError, "ERR_STREAM_NULL_VALUES", "May not write null values to stream");
            }
            if (!r.push(v)) break;
          }
        } catch (e) {
          r.destroy(e);
        }
        reading = false;
      })();
    },
    destroy(err: any, cb: any) {
      const close = async (e: any) => {
        if (e !== null && e !== undefined && typeof it.throw === "function") {
          const { value, done } = await it.throw(e);
          await value;
          if (done) return;
        }
        if (typeof it.return === "function") {
          const { value } = await it.return();
          await value;
        }
      };
      // the options' own destroy first: it is what lets go of a source the iterator waits for (Duplex.from's function)
      const own = typeof opts?.destroy === "function" ? opts.destroy : (e: any, f: any) => f(e);
      own.call(this, err, (e: any) => {
        e = e || err;
        close(e).then(() => nextTick(cb, e), (f: any) => nextTick(cb, e ?? f));
      });
    },
  });
  return r;
}

// Readable.fromWeb (JS11.4o; webstreams.md's "stream.Readable.fromWeb"): a Readable over a ReadableStream's reader, each read one
// read of the reader, destroy the reader's cancel with the error (the source's cancel), the reader's error the Readable's
(Readable as any).fromWeb = function fromWeb(readableStream: any, options: any = {}) {
  if (webStreamState(readableStream) === undefined) throw argType("readableStream", "an instance of ReadableStream", readableStream);
  validateObject(options, "options");
  const { highWaterMark, encoding, objectMode = false, signal } = options;
  if (encoding !== undefined && !Buffer.isEncoding(encoding)) throw argValue("options.encoding", encoding);
  validateBoolean(objectMode, "options.objectMode");
  const half = webReadHalf(readableStream, () => r);
  const r = new (Readable as any)({
    highWaterMark, encoding, objectMode, signal,
    read: half.read,
    destroy(err: any, cb: any) {
      // a cancel() that rejects is no error of the Readable's
      half.leave(err).then(() => cb(err), () => cb(err));
    },
  });
  return r;
};

// webReadHalf, webWriteHalf: a Node stream's readable side over a ReadableStream's reader, its writable side over a WritableStream's
// writer; GET is the Node stream, destroyed by an error of the web stream; leave(ERR) gives the web stream up (cancel, or abort
// with ERR, else close), a promise
function webReadHalf(stream: any, get: () => any) {
  const reader = stream.getReader();
  let closed = false;
  reader.closed.then(() => {
    closed = true;
  }, (e: any) => {
    closed = true;
    get().destroy(e);
  });
  return {
    read() {
      reader.read().then(({ done, value }: any) => {
        if (done) get().push(null);
        else get().push(value);
      }, (e: any) => get().destroy(e));
    },
    leave: (err: any): Promise<any> => (closed ? Promise.resolve() : reader.cancel(err)),
  };
}

function webWriteHalf(stream: any, get: () => any) {
  const writer = stream.getWriter();
  let closed = false, closing = false;
  writer.closed.then(() => {
    closed = true;
    // closed by another than the Node stream's end()
    if (!closing && !get().writableEnded) giveUp(get(), prematureClose());
  }, (e: any) => {
    closed = true;
    get().destroy(e);
  });
  const close = () => {
    if (closed || closing) return Promise.resolve();
    closing = true;
    return writer.close();
  };
  // a string that comes as it was written (a _write of its own) is its bytes, unless the stream takes objects or strings
  const bytesOf = (chunk: any, encoding: any) => {
    const w = get()._writableState;
    if (typeof chunk !== "string" || w.objectMode || !w.decodeStrings) return chunk;
    const b = Buffer.from(chunk, encoding);
    return new Uint8Array(b.buffer, b.byteOffset, b.byteLength);
  };
  return {
    write(chunk: any, encoding: any, cb: any) {
      writer.ready.then(() => writer.write(bytesOf(chunk, encoding))).then(() => cb(), (e: any) => cb(e));
    },
    writev(chunks: any[], cb: any) {
      writer.ready.then(() => Promise.all(chunks.map((c) => writer.write(bytesOf(c.chunk, c.encoding))))).then(() => cb(), (e: any) => cb(e));
    },
    final(cb: any) {
      close().then(() => cb(), (e: any) => cb(e));
    },
    leave: (err: any): Promise<any> => (closed ? Promise.resolve() : err !== null && err !== undefined ? writer.abort(err) : close()),
  };
}

function prematureClose(): any {
  return nodeError(Error, "ERR_STREAM_PREMATURE_CLOSE", "Premature close");
}

// a Node stream's error as a WHATWG stream gives it: a premature close is an AbortError, a decompressor's failure a TypeError, the
// error each's cause
function webError(e: any): any {
  const code = e?.code;
  if (code === "ERR_STREAM_PREMATURE_CLOSE") return new AbortError(undefined, { cause: e });
  if (typeof code === "string" && (/^Z_([A-Z]+_ERROR|NEED_DICT)$/.test(code) || code.startsWith("ERR__ERROR_"))) {
    const t: any = new TypeError("", { cause: e });
    t.code = code;
    return t;
  }
  return e;
}

const byteSize = (chunk: any): number => chunk?.byteLength ?? chunk?.length ?? 1;
const ignoreErrors = () => {};

// Readable.toWeb (webstreams.md's "stream.Readable.toWeb"): a ReadableStream over a Readable, its chunks enqueued as they are read
// (a Buffer as a Uint8Array of its own), the Readable paused while the stream's queue is full and resumed by its pull, the
// stream's cancel the Readable's destroy, the Readable's error the stream's; options.type "bytes": a byte stream
(Readable as any).toWeb = function toWeb(readable: any, options: any = {}) {
  if (typeof readable?._readableState !== "object") throw argType("streamReadable", "an instance of stream.Readable", readable);
  validateObject(options, "options");
  const { type } = options;
  if (type !== undefined && type !== "bytes") {
    throw nodeError(TypeError, "ERR_INVALID_ARG_VALUE", "The property 'options.type' must be one of: 'bytes', undefined. Received " + (typeof type === "string" ? "'" + type + "'" : String(type)));
  }
  const G: any = globalThis;
  const objectMode = !!readable.readableObjectMode, open = readable.readable === true;
  let c: any, over = false;
  const source: any = {
    type,
    start(controller: any) {
      c = controller;
    },
    cancel(reason: any) {
      over = true;
      giveUp(readable, reason);
    },
  };
  let strategy: any;
  if (open) {
    source.pull = () => {
      readable.resume();
    };
    const highWaterMark = readable.readableHighWaterMark;
    strategy = type === "bytes" ? { highWaterMark }
      : options.strategy ?? (objectMode ? new G.CountQueuingStrategy({ highWaterMark }) : { highWaterMark, size: byteSize });
  }
  const stream = new G.ReadableStream(source, strategy);
  eos(readable, { writable: false, [kAtOnce]: true }, (e: any) => {
    readable.on("error", ignoreErrors);
    if (over) return;
    over = true;
    if (e) {
      c.error(webError(e));
      return;
    }
    c.close();
    if (type === "bytes") c.byobRequest?.respond(0);
  });
  if (!over && open) {
    readable.pause();
    readable.on("data", (chunk: any) => {
      if (over) return; // what was buffered when it was cancelled
      c.enqueue(chunk instanceof Uint8Array && !objectMode ? new Uint8Array(chunk) : chunk);
      if (c.desiredSize <= 0) readable.pause();
    });
  }
  return stream;
};

(Readable as any).isDisturbed = function (s: any) {
  const w = webStreamState(s);
  if (w) return w.disturbed;
  return !!(s?._readableState?.dataEmitted || s?._readableState?.endEmitted || s?.destroyed);
};
(Readable as any).ReadableState = ReadableState;

// Writable.fromWeb, Writable.toWeb, Duplex.fromWeb and Duplex.toWeb (JS11.4 STR; webstreams.md's and stream.md's), defined once the
// classes are: a Writable over a WritableStream's writer, each write waiting for the writer; a WritableStream over a Writable,
// a write that fills it waiting for its "drain", close its end() to "finish", abort its destroy; a Duplex over a pair {readable,
// writable}, and a pair over a Duplex, a side it does not have closed
function webAdapters() {
  const g: any = globalThis;
  (Writable as any).fromWeb = function fromWeb(writableStream: any, options: any = {}) {
    if (!(writableStream instanceof g.WritableStream)) throw argType("writableStream", "an instance of WritableStream", writableStream);
    validateObject(options, "options");
    const { highWaterMark, decodeStrings = true, objectMode = false, signal } = options;
    validateBoolean(objectMode, "options.objectMode");
    validateBoolean(decodeStrings, "options.decodeStrings");
    const half = webWriteHalf(writableStream, () => w);
    const w = new (Writable as any)({
      highWaterMark, objectMode, decodeStrings, signal,
      write: half.write,
      writev: half.writev,
      final: half.final,
      destroy(err: any, cb: any) {
        half.leave(err).then(() => cb(err), () => cb(err));
      },
    });
    return w;
  };
  (Writable as any).toWeb = function toWeb(writable: any) {
    if (typeof writable?.write !== "function" || typeof writable?.on !== "function") throw argType("streamWritable", "an instance of stream.Writable", writable);
    if (writable.destroyed || writable.writable === false) {
      const s = new g.WritableStream();
      s.close();
      return s;
    }
    const highWaterMark = writable.writableHighWaterMark;
    const strategy = writable.writableObjectMode ? new g.CountQueuingStrategy({ highWaterMark }) : { highWaterMark, size: byteSize };
    let controller: any, room: any, end: any, over = false;
    eos(writable, { readable: false }, (e: any) => {
      over = true;
      writable.on("error", ignoreErrors);
      const err = e ? webError(e) : end === undefined ? new AbortError() : undefined;
      if (err === undefined) {
        end.resolve();
        return;
      }
      room?.reject(err);
      if (end !== undefined) end.reject(err);
      else controller.error(err);
    });
    writable.on("drain", () => room?.resolve());
    const drained = async () => {
      room ??= Promise.withResolvers();
      try {
        await room.promise;
      } finally {
        room = undefined;
      }
    };
    return new g.WritableStream({
      start(c: any) {
        controller = c;
      },
      async write(chunk: any) {
        if (!writable.writableObjectMode && (chunk instanceof ArrayBuffer || (typeof SharedArrayBuffer === "function" && chunk instanceof SharedArrayBuffer))) {
          chunk = new Uint8Array(chunk);
        }
        if (writable.writableNeedDrain) await drained();
        // a "drain" within write() itself leaves nothing to wait for
        if (!writable.write(chunk) && !over && writable.writableNeedDrain) await drained();
      },
      abort(reason: any) {
        giveUp(writable, reason);
      },
      close() {
        if (over || writable.writableEnded) return;
        end = Promise.withResolvers();
        writable.end();
        return end.promise;
      },
    }, strategy);
  };
  (Duplex as any).fromWeb = function fromWeb(pair: any, options: any = {}) {
    if (pair === null || typeof pair !== "object") throw argType("pair", "of type object", pair);
    if (webStreamState(pair.readable) === undefined || !(pair.readable instanceof g.ReadableStream)) throw argType("pair.readable", "an instance of ReadableStream", pair.readable);
    if (!(pair.writable instanceof g.WritableStream)) throw argType("pair.writable", "an instance of WritableStream", pair.writable);
    validateObject(options, "options");
    const { allowHalfOpen = false, objectMode = false, encoding, decodeStrings = true, highWaterMark, signal } = options;
    validateBoolean(objectMode, "options.objectMode");
    if (encoding !== undefined && !Buffer.isEncoding(encoding)) throw argValue("options.encoding", encoding);
    const out = webWriteHalf(pair.writable, () => d), from = webReadHalf(pair.readable, () => d);
    const d = new (Duplex as any)({
      allowHalfOpen, highWaterMark, objectMode, encoding, decodeStrings, signal,
      read: from.read,
      write: out.write,
      writev: out.writev,
      final: out.final,
      destroy(err: any, cb: any) {
        Promise.allSettled([out.leave(err), from.leave(err)]).then(() => cb(err));
      },
    });
    return d;
  };
  let typeWarned = false;
  (Duplex as any).toWeb = function toWeb(duplex: any, options: any = {}) {
    if (typeof duplex?._writableState !== "object" || typeof duplex?._readableState !== "object") throw argType("duplex", "an instance of stream.Duplex", duplex);
    validateObject(options, "options");
    let type = options.readableType;
    if ((type === undefined || type === null) && options.type !== undefined && options.type !== null) {
      type = options.type;
      if (!typeWarned) {
        typeWarned = true;
        process.emitWarning("Passing 'options.type' to Duplex.toWeb() is deprecated. To specify the ReadableStream type, use 'options.readableType'.",
          "DeprecationWarning", "DEP0201");
      }
    }
    const shut = duplex.destroyed;
    let writable: any;
    if (!shut && duplex.writable) writable = (Writable as any).toWeb(duplex);
    else {
      writable = new g.WritableStream();
      writable.close();
    }
    let readable: any;
    if (!shut && duplex.readable) readable = (Readable as any).toWeb(duplex, { type });
    else {
      readable = new g.ReadableStream({ type });
      readable.cancel();
    }
    return { readable, writable };
  };
}

// Writable

class WritableState {
  objectMode: boolean;
  highWaterMark: number;
  finalCalled = false;
  needDrain = false;
  ending = false;
  ended = false;
  finished = false;
  destroyed = false;
  decodeStrings: boolean;
  defaultEncoding: string;
  length = 0;
  writing = false;
  corked = 0;
  sync = true;
  bufferProcessing = false;
  writecb: any = null;
  writelen = 0;
  buffered: any[] = [];
  pendingcb = 0;
  constructing = false;
  prefinished = false;
  errorEmitted = false;
  emitClose: boolean;
  autoDestroy: boolean;
  errored: any = null;
  closed = false;
  closeEmitted = false;
  allBuffers = true;
  allNoop = true;
  afterWriteTickInfo: any = null;
  writable: any = undefined;
  [kDestroyed] = false;
  constructor(opts: any, isDuplex: boolean) {
    this.objectMode = !!(opts?.objectMode || (isDuplex && opts?.writableObjectMode));
    this.highWaterMark = hwmOf(opts, isDuplex ? "writableHighWaterMark" : "highWaterMark", this.objectMode);
    this.decodeStrings = opts?.decodeStrings !== false;
    this.defaultEncoding = opts?.defaultEncoding || "utf8";
    this.emitClose = opts?.emitClose !== false;
    this.autoDestroy = opts?.autoDestroy !== false;
  }
}

export function Writable(this: any, opts?: any): any {
  const isDuplex = this instanceof Duplex;
  if (!isDuplex && !(this instanceof Writable)) return new (Writable as any)(opts);
  this._writableState = new WritableState(opts, isDuplex);
  if (opts) {
    if (typeof opts.write === "function") this._write = opts.write;
    if (typeof opts.writev === "function") this._writev = opts.writev;
    if (typeof opts.destroy === "function") this._destroy = opts.destroy;
    if (typeof opts.final === "function") this._final = opts.final;
    if (typeof opts.construct === "function") this._construct = opts.construct;
    if (opts.signal) addAbortSignal(opts.signal, this);
  }
  (Stream as any).call(this, opts);
  if (!isDuplex) construct(this);
}
Object.setPrototypeOf(Writable.prototype, Stream.prototype);
Object.setPrototypeOf(Writable, Stream);
Object.defineProperty(Writable, Symbol.hasInstance, {
  value: function (this: any, object: any) {
    if (Function.prototype[Symbol.hasInstance].call(this, object)) return true;
    if (this !== Writable) return false;
    return !!(object && object._writableState instanceof WritableState);
  },
});

const WP: any = Writable.prototype;
WP.destroy = function (err: any, cb?: any) {
  const state = this._writableState;
  if (!state.destroyed && (state.buffered.length || state.writing)) {
    const pending = state.buffered.splice(0);
    nextTick(() => {
      for (const p of pending) p.callback(state.errored ?? errStreamDestroyed("write"));
    });
  }
  return destroyImpl.call(this, err, cb);
};
WP._undestroy = function () {
  const w = this._writableState;
  w.destroyed = w[kDestroyed] = false;
  w.ended = w.ending = w.finished = w.errorEmitted = w.closeEmitted = false;
  w.errored = null;
};
WP._destroy = function (err: any, cb: any) {
  cb(err);
};
WP[EventEmitter.captureRejectionSymbol] = function (err: any) {
  this.destroy(err);
};
WP[Symbol.asyncDispose] = function () {
  return dispose(this, this.writableFinished);
};
WP.pipe = function () {
  this.destroy(nodeError(Error, "ERR_STREAM_CANNOT_PIPE", "Cannot pipe, not readable"));
};

function nop(): void {}

WP.write = function (chunk: any, encoding?: any, cb?: any) {
  const state = this._writableState;
  // an object-mode write given no encoding passes none on (JS11.4d: Node 26 and Bun, a Uint8Array in object mode)
  if (typeof encoding === "function") {
    cb = encoding;
    encoding = state.objectMode ? undefined : state.defaultEncoding;
  } else {
    if (!encoding) encoding = state.objectMode ? undefined : state.defaultEncoding;
    else if ((encoding !== "buffer" || (typeof chunk === "string" && !state.objectMode)) && !Buffer.isEncoding(encoding)) {
      throw nodeError(TypeError, "ERR_UNKNOWN_ENCODING", "Unknown encoding: " + encoding);
    }
    if (typeof cb !== "function") cb = nop;
  }
  if (chunk === null) throw nodeError(TypeError, "ERR_STREAM_NULL_VALUES", "May not write null values to stream");
  if (!state.objectMode) {
    if (typeof chunk === "string") {
      if (state.decodeStrings !== false) {
        chunk = Buffer.from(chunk, encoding);
        encoding = "buffer";
      }
    } else if (chunk instanceof Uint8Array) {
      if (!(chunk instanceof Buffer)) chunk = Buffer.from(chunk.buffer, chunk.byteOffset, chunk.byteLength);
      encoding = "buffer";
    } else {
      throw argType("chunk", "of type string or an instance of Buffer or Uint8Array", chunk);
    }
  }
  let err: any;
  if (state.ending) err = nodeError(Error, "ERR_STREAM_WRITE_AFTER_END", "write after end");
  else if (state.destroyed) err = errStreamDestroyed("write");
  if (err) {
    nextTick(() => cb(err));
    errorOrDestroy(this, err, true);
    return err;
  }
  state.pendingcb++;
  return writeOrBuffer(this, state, chunk, encoding, cb);
};

function errorOrDestroy(stream: any, err: any, sync: boolean): void {
  const r = stream._readableState, w = stream._writableState;
  if (w?.destroyed || r?.destroyed) return;
  if (r?.autoDestroy || w?.autoDestroy) stream.destroy(err);
  else if (err) {
    if (w) w.errored = err;
    if (r) r.errored = err;
    const emit = () => {
      if (!(w?.errorEmitted || r?.errorEmitted)) {
        if (w) w.errorEmitted = true;
        if (r) r.errorEmitted = true;
        stream.emit("error", err);
      }
    };
    if (sync) nextTick(emit);
    else emit();
  }
}

function writeOrBuffer(stream: any, state: any, chunk: any, encoding: any, callback: any): boolean {
  const len = state.objectMode ? 1 : chunk.length;
  state.length += len;
  const ret = state.length < state.highWaterMark;
  if (!ret) state.needDrain = true;
  if (state.writing || state.corked || state.errored || state.constructing) {
    state.buffered.push({ chunk, encoding, callback });
    if (state.allBuffers && encoding !== "buffer") state.allBuffers = false;
    if (state.allNoop && callback !== nop) state.allNoop = false;
  } else {
    state.writelen = len;
    state.writecb = callback;
    state.writing = true;
    state.sync = true;
    stream._write(chunk, encoding, (er: any) => onwrite(stream, er));
    state.sync = false;
  }
  return ret && !state.errored && !state.destroyed;
}

function doWrite(stream: any, state: any, writev: boolean, len: number, chunk: any, encoding: any, cb: any): void {
  state.writelen = len;
  state.writecb = cb;
  state.writing = true;
  state.sync = true;
  if (state.destroyed) state.onwrite?.(errStreamDestroyed("write"));
  else if (writev) stream._writev(chunk, (er: any) => onwrite(stream, er));
  else stream._write(chunk, encoding, (er: any) => onwrite(stream, er));
  state.sync = false;
}

function onwrite(stream: any, er: any): void {
  const state = stream._writableState;
  const sync = state.sync;
  const cb = state.writecb;
  if (typeof cb !== "function") {
    errorOrDestroy(stream, nodeError(Error, "ERR_MULTIPLE_CALLBACK", "Callback called multiple times"), false);
    return;
  }
  state.writing = false;
  state.writecb = null;
  state.length -= state.writelen;
  state.writelen = 0;
  if (er) {
    if (!state.errored) state.errored = er;
    if (stream._readableState && !stream._readableState.errored) stream._readableState.errored = er;
    if (sync) nextTick(() => onwriteError(stream, state, er, cb));
    else onwriteError(stream, state, er, cb);
  } else {
    if (state.buffered.length > 0) clearBuffer(stream, state);
    if (sync) {
      if (state.afterWriteTickInfo !== null && state.afterWriteTickInfo.cb === cb) state.afterWriteTickInfo.count++;
      else {
        // each run of writes with the same callback its own tick (one begun after another leaves the first's as it is)
        const info = { count: 1, cb, stream, state };
        state.afterWriteTickInfo = info;
        nextTick(() => afterWriteTick(info));
      }
    } else afterWrite(stream, state, 1, cb);
  }
}

function onwriteError(stream: any, state: any, er: any, cb: any): void {
  --state.pendingcb;
  cb(er);
  errorBuffer(state);
  errorOrDestroy(stream, er, false);
}

function afterWriteTick(info: any): void {
  if (info.state.afterWriteTickInfo === info) info.state.afterWriteTickInfo = null;
  afterWrite(info.stream, info.state, info.count, info.cb);
}

function afterWrite(stream: any, state: any, count: number, cb: any): void {
  const needDrain = !state.ending && !stream.destroyed && state.length === 0 && state.needDrain;
  if (needDrain) {
    state.needDrain = false;
    stream.emit("drain");
  }
  while (count-- > 0) {
    state.pendingcb--;
    cb(null);
  }
  if (state.destroyed) errorBuffer(state);
  finishMaybe(stream, state);
}

function errorBuffer(state: any): void {
  if (state.writing) return;
  const pending = state.buffered.splice(0);
  for (const { chunk, callback } of pending) {
    state.length -= state.objectMode ? 1 : chunk.length;
    callback(state.errored ?? errStreamDestroyed("write"));
  }
}

function clearBuffer(stream: any, state: any): void {
  if (state.corked || state.bufferProcessing || state.destroyed || state.constructing) return;
  if (state.buffered.length === 0) return;
  state.bufferProcessing = true;
  if (state.buffered.length > 1 && stream._writev) {
    state.pendingcb -= state.buffered.length - 1;
    const buffered = state.buffered.splice(0);
    const callback = state.allNoop
      ? nop
      : (err: any) => {
          for (const b of buffered) b.callback(err);
        };
    const chunks = state.allNoop && state.allBuffers ? buffered : buffered;
    const len = state.objectMode ? buffered.length : buffered.reduce((n: number, b: any) => n + b.chunk.length, 0);
    state.allBuffers = true;
    state.allNoop = true;
    doWrite(stream, state, true, len, chunks, "", callback);
  } else {
    while (state.buffered.length > 0) {
      const { chunk, encoding, callback } = state.buffered.shift();
      const len = state.objectMode ? 1 : chunk.length;
      doWrite(stream, state, false, len, chunk, encoding, callback);
      if (state.writing) break;
    }
    if (state.buffered.length === 0) {
      state.allBuffers = true;
      state.allNoop = true;
    }
  }
  state.bufferProcessing = false;
}

WP._write = function (chunk: any, encoding: any, cb: any) {
  if (this._writev) this._writev([{ chunk, encoding }], cb);
  else throw nodeError(Error, "ERR_METHOD_NOT_IMPLEMENTED", "The _write() method is not implemented");
};
WP._writev = null;

WP.cork = function () {
  this._writableState.corked++;
};
WP.uncork = function () {
  const state = this._writableState;
  if (state.corked) {
    state.corked--;
    if (!state.writing) clearBuffer(this, state);
  }
};
WP.setDefaultEncoding = function (enc: string) {
  if (typeof enc === "string") enc = enc.toLowerCase();
  if (!Buffer.isEncoding(enc)) throw nodeError(TypeError, "ERR_UNKNOWN_ENCODING", "Unknown encoding: " + enc);
  this._writableState.defaultEncoding = enc;
  return this;
};

WP.end = function (chunk?: any, encoding?: any, cb?: any) {
  const state = this._writableState;
  if (typeof chunk === "function") {
    cb = chunk;
    chunk = null;
    encoding = null;
  } else if (typeof encoding === "function") {
    cb = encoding;
    encoding = null;
  }
  let err: any;
  if (chunk !== null && chunk !== undefined) {
    const ret = this.write(chunk, encoding);
    if (ret instanceof Error) err = ret;
  }
  if (state.corked) {
    state.corked = 1;
    this.uncork();
  }
  if (err) {
    // the write's error
  } else if (!state.errored && !state.ending) {
    state.ending = true;
    finishMaybe(this, state, true);
    state.ended = true;
  } else if (state.finished) err = nodeError(Error, "ERR_STREAM_ALREADY_FINISHED", "Cannot call end after a stream was finished");
  else if (state.destroyed) err = errStreamDestroyed("end");
  if (typeof cb === "function") {
    if (err || state.finished) nextTick(() => cb(err));
    else this.once("finish", () => cb()), this.once("error", (e: any) => cb(e));
  }
  return this;
};

function needFinish(state: any): boolean {
  return state.ending && !state.destroyed && state.constructing === false && state.length === 0 && !state.errored &&
    state.buffered.length === 0 && !state.finished && !state.writing && !state.errorEmitted && !state.closeEmitted;
}

function callFinal(stream: any, state: any): void {
  let called = false;
  const onFinish = (err: any) => {
    if (called) {
      errorOrDestroy(stream, nodeError(Error, "ERR_MULTIPLE_CALLBACK", "Callback called multiple times"), false);
      return;
    }
    called = true;
    state.pendingcb--;
    if (err) {
      errorOrDestroy(stream, err, true);
    } else if (needFinish(state)) {
      state.prefinished = true;
      stream.emit("prefinish");
      state.pendingcb++;
      nextTick(() => finish(stream, state));
    }
  };
  state.sync = true;
  state.pendingcb++;
  try {
    stream._final(onFinish);
  } catch (e) {
    onFinish(e);
  }
  state.sync = false;
}

function prefinish(stream: any, state: any): void {
  if (!state.prefinished && !state.finalCalled) {
    if (typeof stream._final === "function" && !state.destroyed) {
      state.finalCalled = true;
      callFinal(stream, state);
    } else {
      state.prefinished = true;
      stream.emit("prefinish");
    }
  }
}

function finishMaybe(stream: any, state: any, sync?: boolean): void {
  if (needFinish(state)) {
    prefinish(stream, state);
    if (state.pendingcb === 0) {
      if (sync) {
        state.pendingcb++;
        nextTick(() => {
          if (needFinish(state)) finish(stream, state);
          else state.pendingcb--;
        });
      } else if (needFinish(state)) {
        state.pendingcb++;
        finish(stream, state);
      }
    }
  }
}

function finish(stream: any, state: any): void {
  state.pendingcb--;
  state.finished = true;
  stream.emit("finish");
  if (state.autoDestroy) {
    const r = stream._readableState;
    const autoDestroy = !r || (r.autoDestroy && (r.endEmitted || r.readable === false));
    if (autoDestroy) stream.destroy();
  }
}

for (const [name, get] of Object.entries({
  writable: function (this: any) {
    const w = this._writableState;
    return !!w && w.writable !== false && !w.destroyed && !w.errored && !w.ending && !w.ended;
  },
  writableFinished: function (this: any) {
    return this._writableState ? this._writableState.finished : false;
  },
  writableObjectMode: function (this: any) {
    return this._writableState ? this._writableState.objectMode : false;
  },
  writableBuffer: function (this: any) {
    return this._writableState && this._writableState.buffered.map((b: any) => b);
  },
  writableEnded: function (this: any) {
    return this._writableState ? this._writableState.ending : false;
  },
  writableNeedDrain: function (this: any) {
    const w = this._writableState;
    return w ? !w.destroyed && !w.ending && w.needDrain : false;
  },
  writableHighWaterMark: function (this: any) {
    return this._writableState && this._writableState.highWaterMark;
  },
  writableCorked: function (this: any) {
    return this._writableState ? this._writableState.corked : 0;
  },
  writableLength: function (this: any) {
    return this._writableState && this._writableState.length;
  },
  writableAborted: function (this: any) {
    const w = this._writableState;
    return !!(w.writable !== false && (w.destroyed || w.errored) && !w.finished);
  },
  errored: function (this: any) {
    return (this._writableState || this._readableState)?.errored ?? null;
  },
  closed: function (this: any) {
    return (this._writableState || this._readableState)?.closeEmitted ?? false;
  },
  destroyed: function (this: any) {
    return !!this._writableState?.destroyed;
  },
})) {
  const desc: any = { get, configurable: true, enumerable: false };
  if (name === "writable") {
    desc.set = function (this: any, v: boolean) {
      if (this._writableState) this._writableState.writable = !!v;
    };
  }
  if (name === "destroyed") {
    desc.set = function (this: any, v: boolean) {
      if (this._writableState) this._writableState.destroyed = this._writableState[kDestroyed] = v;
    };
  }
  Object.defineProperty(WP, name, desc);
}
(Writable as any).WritableState = WritableState;

// Duplex

export function Duplex(this: any, opts?: any): any {
  if (!(this instanceof Duplex)) return new (Duplex as any)(opts);
  this._events ??= undefined;
  (Readable as any).call(this, opts);
  (Writable as any).call(this, opts);
  if (opts) {
    this.allowHalfOpen = opts.allowHalfOpen !== false;
    if (opts.readable === false) {
      this._readableState.readable = false;
      this._readableState.ended = true;
      this._readableState.endEmitted = true;
    }
    if (opts.writable === false) {
      this._writableState.writable = false;
      this._writableState.ending = true;
      this._writableState.ended = true;
      this._writableState.finished = true;
    }
    if (opts.signal) addAbortSignal(opts.signal, this);
  } else this.allowHalfOpen = true;
  if (this.allowHalfOpen === false) {
    this.once("end", () => {
      const w = this._writableState;
      if (!w.ended && !w.ending) nextTick(() => this.end());
    });
  }
}
Object.setPrototypeOf(Duplex.prototype, Readable.prototype);
Object.setPrototypeOf(Duplex, Readable);
const DP: any = Duplex.prototype;
for (const k of Object.getOwnPropertyNames(WP)) {
  if (k === "constructor" || k === "destroy" || k === "_destroy" || k === "_undestroy") continue;
  if (k in DP && k !== "destroyed") continue;
  if (k === "destroyed") {
    Object.defineProperty(DP, k, {
      configurable: true,
      get(this: any) {
        return !!(this._readableState?.destroyed && this._writableState?.destroyed);
      },
      set(this: any, v: boolean) {
        for (const s of [this._readableState, this._writableState]) if (s) s.destroyed = s[kDestroyed] = v;
      },
    });
    continue;
  }
  Object.defineProperty(DP, k, Object.getOwnPropertyDescriptor(WP, k)!);
}
DP.destroy = WP.destroy;
DP._undestroy = function () {
  RP._undestroy.call(this);
  WP._undestroy.call(this);
};
DP.on = function (ev: any, fn: any) {
  return RP.on.call(this, ev, fn);
};
DP.addListener = DP.on;

webAdapters();

const kit = {
  Duplex, Readable, Writable, eos, giveUp, fromIterable,
  pipeline: (streams: any[], callback: any) => pipelineOf(streams, callback, {}),
  isReadableNode: isReadableStream, isWritableNode: isWritableStream, webKind,
};
const duplexFrom = makeDuplexFrom(kit), composeStreams = makeCompose(kit);
(Duplex as any).from = function from(body: any): any {
  return duplexFrom(body);
};
export function compose(...streams: any[]): any {
  return composeStreams(...streams);
}

// webKind: a WHATWG stream's kind ("pair": a { readable, writable } pair of them, a TransformStream), undefined for another value
function webKind(s: any): "readable" | "writable" | "pair" | undefined {
  const G: any = globalThis;
  if (s === null || typeof s !== "object") return undefined;
  if (webStreamState(s)) return "readable";
  if (s instanceof G.WritableStream) return "writable";
  return webStreamState(s.readable) && s.writable instanceof G.WritableStream ? "pair" : undefined;
}

installOperators(Readable);

export const duplexPair = makeDuplexPair(Duplex);

// Transform and PassThrough

const kCallback = Symbol("kCallback");

export function Transform(this: any, opts?: any): any {
  if (!(this instanceof Transform)) return new (Transform as any)(opts);
  const rhwm = opts ? hwmOf(opts, "readableHighWaterMark", !!(opts.objectMode || opts.readableObjectMode)) : null;
  (Duplex as any).call(this, opts);
  if (rhwm === 0) this._readableState.highWaterMark = 0;
  this._readableState.sync = false;
  this[kCallback] = null;
  if (opts) {
    if (typeof opts.transform === "function") this._transform = opts.transform;
    if (typeof opts.flush === "function") this._flush = opts.flush;
  }
  this.on("prefinish", transformPrefinish);
}
Object.setPrototypeOf(Transform.prototype, Duplex.prototype);
Object.setPrototypeOf(Transform, Duplex);
const TP: any = Transform.prototype;

function transformFinal(this: any, cb?: any): void {
  if (typeof this._flush === "function" && !this.destroyed) {
    this._flush((er: any, data: any) => {
      if (er) {
        if (cb) cb(er);
        else this.destroy(er);
        return;
      }
      if (data != null) this.push(data);
      this.push(null);
      if (cb) cb();
    });
  } else {
    this.push(null);
    if (cb) cb();
  }
}

function transformPrefinish(this: any): void {
  if (this._final !== transformFinal) transformFinal.call(this);
}

TP._final = transformFinal;
TP._transform = function () {
  throw nodeError(Error, "ERR_METHOD_NOT_IMPLEMENTED", "The _transform() method is not implemented");
};
TP._write = function (chunk: any, encoding: any, callback: any) {
  const rState = this._readableState;
  const wState = this._writableState;
  const length = rState.length;
  this._transform(chunk, encoding, (err: any, val: any) => {
    if (err) {
      callback(err);
      return;
    }
    if (val != null) this.push(val);
    if (rState.ended) nextTick(callback);
    else if (wState.ended || length === rState.length || rState.length < rState.highWaterMark) callback();
    else this[kCallback] = callback;
  });
};
TP._read = function () {
  if (this[kCallback]) {
    const cb = this[kCallback];
    this[kCallback] = null;
    cb();
  }
};

export function PassThrough(this: any, opts?: any): any {
  if (!(this instanceof PassThrough)) return new (PassThrough as any)(opts);
  (Transform as any).call(this, opts);
}
Object.setPrototypeOf(PassThrough.prototype, Transform.prototype);
Object.setPrototypeOf(PassThrough, Transform);
(PassThrough.prototype as any)._transform = function (chunk: any, _enc: any, cb: any) {
  cb(null, chunk);
};

// finished and pipeline

function isReadableStream(s: any): boolean {
  return !!(s && typeof s.pipe === "function" && typeof s.on === "function" && s._readableState);
}
function isWritableStream(s: any): boolean {
  return !!(s && typeof s.write === "function" && typeof s.on === "function" && s._writableState);
}

// eos's own option (Readable.toWeb's): a stream that is over already answers at once, not on the next tick
const kAtOnce = Symbol("atOnce");

function eos(stream: any, options: any, callback: any): () => void {
  if (typeof options === "function") {
    callback = options;
    options = {};
  }
  if (options === undefined || options === null) options = {};
  else validateObject(options, "options");
  validateFunction(callback, "callback");
  validateAbortSignal(options.signal, "options.signal");
  // the callback runs in the AsyncLocalStorage context it is given in, when there is one (node:async_hooks, when it is loaded);
  // outside any it observes the context in which the stream settles (Node 26)
  const bind = (globalThis as any)[Symbol.for("arbace.bindAsyncContext")];
  if (bind) callback = bind(callback);
  let called = false;
  let cleanup = () => {
    callback = nop;
  };
  const cb = (err?: any) => {
    if (called) return;
    called = true;
    if (err) callback.call(stream, err);
    else callback.call(stream);
  };
  const { signal } = options;
  const abort = () => {
    const done = cb;
    done(new AbortError(undefined, { cause: signal.reason }));
    cleanup();
  };
  const kind = webKind(stream);
  if (kind === "readable" || kind === "writable") {
    // a WHATWG stream: finished when it closes, failed with its error (JS10.16)
    (kind === "readable" ? webStreamWatch : webWritableWatch)(stream, (err?: any) => cb(err));
    if (signal) {
      if (signal.aborted) nextTick(abort);
      else signal.addEventListener("abort", abort, { once: true });
    }
    return cleanup;
  }
  if (typeof stream?.on !== "function") throw argType("stream", "an instance of ReadableStream, WritableStream, or Stream", stream);
  const rs = stream._readableState, ws = stream._writableState;
  const readable = options.readable ?? (isReadableStream(stream) && rs?.readable !== false);
  const writable = options.writable ?? (isWritableStream(stream) && ws?.writable !== false);
  let writableFinished = !!ws?.finished;
  let readableFinished = !!rs?.endEmitted;
  // what a close now means: the stream's error, a side cut short, or undefined
  const closeError = () => {
    const errored = ws?.errored || rs?.errored;
    if (errored) return errored;
    if ((readable && !readableFinished && !rs?.endEmitted) || (writable && !writableFinished && !ws?.finished)) return prematureClose();
  };
  const onfinish = () => {
    writableFinished = true;
    if (!readable || readableFinished) cb();
  };
  const onend = () => {
    readableFinished = true;
    if (!writable || writableFinished) cb();
  };
  const onerror = (err: any) => cb(err);
  const onclose = () => cb(closeError());
  let settled = false, result: any;
  if (rs?.closeEmitted || ws?.closeEmitted) {
    settled = true;
    result = closeError();
  } else if (rs?.errorEmitted || ws?.errorEmitted) {
    settled = true;
    result = rs?.errored ?? ws?.errored;
  } else if ((!readable || readableFinished) && (!writable || writableFinished)) settled = true;
  if (settled && options[kAtOnce]) {
    cb(result);
    return cleanup;
  }
  stream.on("end", onend);
  stream.on("finish", onfinish);
  if (options.error !== false) stream.on("error", onerror);
  stream.on("close", onclose);
  cleanup = () => {
    callback = nop;
    stream.removeListener("end", onend);
    stream.removeListener("finish", onfinish);
    stream.removeListener("error", onerror);
    stream.removeListener("close", onclose);
    signal?.removeEventListener("abort", abort);
  };
  if (settled) nextTick(() => cb(result));
  else if (signal) {
    if (signal.aborted) nextTick(abort);
    else signal.addEventListener("abort", abort, { once: true });
  }
  return () => cleanup();
}

export function finished(stream: any, options?: any, callback?: any): () => void {
  return eos(stream, options, callback);
}

function destroyer(stream: any, reading: boolean, writing: boolean): any {
  let done = false;
  eos(stream, { readable: reading, writable: writing }, (err: any) => {
    done = !err;
  });
  return (err: any) => {
    if (done) return;
    done = true;
    giveUp(stream, err);
  };
}

export function pipeline(...streams: any[]): any {
  const callback = streams.pop();
  validateFunction(callback, "callback");
  return pipelineOf(streams, callback, {});
}

// pipelineOf: pipeline's work; OPTS its promise's options: signal, end (false: the last stream is not ended)
function pipelineOf(streams: any[], callback: any, opts: any): any {
  if (streams.length === 1 && Array.isArray(streams[0])) streams = streams[0];
  if (streams.length < 2) throw nodeError(TypeError, "ERR_MISSING_ARGS", 'The "streams" argument must be specified');
  const { signal } = opts;
  validateAbortSignal(signal, "options.signal");
  let error: any;
  let finishCount = 0;
  const destroys: any[] = [];
  const ac = new AbortController(); // the signal the pipeline's functions get: aborted when it is over
  let done = false;
  const finish = (err?: any) => {
    finishImpl(err, --finishCount === 0);
  };
  const finishImpl = (err: any, final: boolean) => {
    // a stream's own failure says more than the pipeline's: over an abort or a premature close it is the one reported
    if (err && (!error || error.code === "ERR_STREAM_PREMATURE_CLOSE" || error.name === "AbortError")) error = err;
    if (!error && !final) return;
    while (destroys.length) destroys.shift()(error);
    ac.abort();
    if (final && !done) {
      done = true;
      signal?.removeEventListener("abort", abort);
      nextTick(() => callback(error, value));
    }
  };
  const abort = () => finishImpl(new AbortError(undefined, { cause: signal.reason }), false);
  if (signal) {
    if (signal.aborted) nextTick(abort);
    else signal.addEventListener("abort", abort, { once: true });
  }
  let ret: any;
  let value: any;
  for (let i = 0; i < streams.length; i++) {
    let s = streams[i];
    const reading = i < streams.length - 1;
    const writing = i > 0;
    const end = reading || opts.end !== false;
    if (typeof s === "function") {
      s = i === 0 ? s({ signal: ac.signal }) : s(ret, { signal: ac.signal });
      if (i === 0 && !isReadableStream(s) && !(s && (s[Symbol.asyncIterator] || s[Symbol.iterator]))) {
        throw nodeError(TypeError, "ERR_INVALID_RETURN_VALUE", "Expected Iterable, AsyncIterable or Stream to be returned from the \"source\" function.");
      }
      if (i === streams.length - 1 && s && typeof s.then === "function") {
        finishCount++;
        s.then((v: any) => {
          value = v;
          finish();
        }, finish);
        ret = s;
        continue;
      }
      if (i === streams.length - 1 && s && !isWritableStream(s) && typeof s[Symbol.asyncIterator] === "function") {
        finishCount++;
        const it = s;
        (async () => {
          for await (const _ of it) void _;
        })().then(() => finish(), finish);
        ret = s;
        continue;
      }
    }
    // a WHATWG stream takes part as the Node stream over it
    switch (webKind(s)) {
      case "readable":
        s = (Readable as any).fromWeb(s, { objectMode: true });
        break;
      case "writable":
        s = (Writable as any).fromWeb(s, { objectMode: true });
        break;
      case "pair":
        s = (Duplex as any).fromWeb(s, { objectMode: true });
        break;
    }
    if (!isReadableStream(s) && !isWritableStream(s) && s && (s[Symbol.asyncIterator] || s[Symbol.iterator])) {
      s = (Readable as any).from(s, { objectMode: true });
    }
    if (isReadableStream(s) || isWritableStream(s)) {
      if (reading || writing) {
        const rd = reading && isReadableStream(s), wr = writing && isWritableStream(s);
        if (end) {
          finishCount++;
          destroys.push(destroyer(s, rd, wr));
          eos(s, { readable: rd, writable: wr }, finish);
        }
        // an error after its part is over is still the pipeline's, never an uncaught one
        s.on("error", (e: any) => {
          if (e && !done && e.name !== "AbortError" && e.code !== "ERR_STREAM_PREMATURE_CLOSE") finishImpl(e, false);
        });
      }
      if (ret && isReadableStream(ret) && isWritableStream(s)) ret.pipe(s, { end });
      else if (ret && !isReadableStream(ret) && isWritableStream(s)) {
        throw nodeError(TypeError, "ERR_INVALID_ARG_TYPE", "pipeline's source is not a stream");
      }
      ret = s;
    } else {
      throw argType("streams[" + i + "]", "an instance of Stream, Iterable, or AsyncIterable", s);
    }
  }
  return ret;
}

export function addAbortSignal(signal: any, stream: any): any {
  if (!signal || typeof signal !== "object" || !("aborted" in signal)) throw argType("signal", "an instance of AbortSignal", signal);
  // a WHATWG stream is errored through its controller (Node's kControllerErrorFunction); anything else is destroyed
  const isNode = stream && typeof stream.destroy === "function";
  if (!isNode && !(stream && (typeof stream.getReader === "function" || typeof stream.getWriter === "function"))) {
    throw argType("stream", "an instance of ReadableStream, WritableStream, or Stream", stream);
  }
  const onAbort = isNode
    ? () => stream.destroy(new AbortError(undefined, { cause: signal.reason }))
    : () => void (webStreamError(stream, new AbortError(undefined, { cause: signal.reason })) || webWritableError(stream, new AbortError(undefined, { cause: signal.reason })));
  if (signal.aborted) onAbort();
  else signal.addEventListener("abort", onAbort, { once: true });
  return stream;
}

export function isReadable(s: any): boolean | null {
  const w = webStreamState(s);
  if (w) return w.state === "readable";
  if (!s || !s._readableState) return null;
  return s.readable;
}
export function isWritable(s: any): boolean | null {
  if (!s || !s._writableState) return null;
  return s.writable;
}
export function isErrored(s: any): boolean {
  const w = webStreamState(s);
  if (w) return w.state === "errored";
  return !!(s?._readableState?.errored || s?._writableState?.errored);
}
export function isDisturbed(s: any): boolean {
  return (Readable as any).isDisturbed(s);
}

export function isDestroyed(s: any): boolean | null {
  if (!isReadableStream(s) && !isWritableStream(s)) return null;
  return !!s.destroyed;
}

// destroy(stream, err): the stream destroyed, with an AbortError when it was not over and no error is given
export function destroy(stream: any, err?: any): void {
  giveUp(stream, err);
}

export const promises = {
  finished(stream: any, opts?: any): Promise<void> {
    if (opts === null) opts = {};
    if (opts?.cleanup) validateBoolean(opts.cleanup, "cleanup");
    return new Promise((resolve, reject) => {
      const cleanup = eos(stream, opts, (err: any) => {
        if (opts?.cleanup) cleanup();
        if (err) reject(err);
        else resolve();
      });
    });
  },
  pipeline(...streams: any[]): Promise<any> {
    let opts: any = {};
    const last = streams[streams.length - 1];
    if (last && typeof last === "object" && !isReadableStream(last) && !isWritableStream(last) && !last[Symbol.asyncIterator] && !last[Symbol.iterator] && !webKind(last)) {
      opts = streams.pop();
    }
    return new Promise((resolve, reject) => {
      pipelineOf(streams, (err: any, value: any) => (err ? reject(err) : resolve(value)), opts);
    });
  },
};
for (const [f, name] of [[finished, "finished"], [pipeline, "pipeline"]] as [any, "finished" | "pipeline"][]) {
  Object.defineProperty(f, Symbol.for("nodejs.util.promisify.custom"), { get: () => promises[name], enumerable: true, configurable: true });
}

const S: any = Stream;
Object.assign(S, {
  Stream, Readable, Writable, Duplex, Transform, PassThrough, duplexPair, finished, pipeline, compose, destroy, addAbortSignal, promises,
  isReadable, isWritable, isErrored, isDisturbed, isDestroyed, getDefaultHighWaterMark, setDefaultHighWaterMark,
  _isArrayBufferView: ArrayBuffer.isView,
  _isUint8Array: (v: any) => v instanceof Uint8Array,
  _uint8ArrayToBuffer: (v: Uint8Array) => Buffer.from(v.buffer, v.byteOffset, v.byteLength),
});
(Readable as any).Readable = Readable;
export default S;
