// node:stream/iter (Node 26's experimental iterable streams, a builtin only with --experimental-stream-iter; JS11.4 STREAM), in
// part: from and fromSync, which make a source (text, bytes, an iterable or async iterable of them or of batches of them, or an
// object with the streamable protocols) an iterable of batches of Uint8Array, and the consumers bytes, text, arrayBuffer and
// array with their Sync twins, with the options signal (the async ones'), limit and encoding. The pipelines, push and duplex,
// the sharing and the bridges to the classic streams are not provided: each refuses by name when called. Loading it warns once
// that it is experimental. The consumers' checks of their options and their collecting follow Node's lib/internal/streams/iter/
// consumers.js (Copyright Joyent, Inc. and other Node contributors, MIT: LICENSE.md, "Node.js"); the rest is Arbace's own, from
// Node's documentation and Bun's behaviour.
import { argType, nodeError, outOfRange, validateInteger, validateObject } from "arbace:layer/internal/errors";
import { validateAbortSignal } from "arbace:layer/internal/stream/operators";

process.emitWarning("stream/iter is an experimental feature and might change at any time", "ExperimentalWarning");

export const toStreamable = Symbol.for("Stream.toStreamable");
export const toAsyncStreamable = Symbol.for("Stream.toAsyncStreamable");
export const broadcastProtocol = Symbol.for("Stream.broadcastProtocol");
export const shareProtocol = Symbol.for("Stream.shareProtocol");
export const shareSyncProtocol = Symbol.for("Stream.shareSyncProtocol");
export const drainableProtocol = Symbol.for("Stream.drainableProtocol");

const encoder = new TextEncoder();

// a chunk's bytes, undefined for a value that is no chunk
function bytesOf(v: any): Uint8Array | undefined {
  if (typeof v === "string") return encoder.encode(v);
  if (v instanceof Uint8Array) return v;
  if (ArrayBuffer.isView(v)) return new Uint8Array(v.buffer, v.byteOffset, v.byteLength);
  if (v instanceof ArrayBuffer || (typeof SharedArrayBuffer === "function" && v instanceof SharedArrayBuffer)) return new Uint8Array(v as any);
  return undefined;
}

const kinds = "of type string or an instance of ArrayBuffer, ArrayBufferView, Iterable";

// the chunks of V, however deep its iterables nest
function* flat(v: any): Generator<Uint8Array> {
  const b = bytesOf(v);
  if (b !== undefined) yield b;
  else if (typeof v?.[toStreamable] === "function") yield* flat(v[toStreamable]());
  else if (typeof v?.[Symbol.iterator] === "function") for (const x of v) yield* flat(x);
  else throw argType("value", kinds + ", or toStreamable", v);
}

async function* flatAsync(v: any): AsyncGenerator<Uint8Array> {
  if (typeof v?.then === "function") v = await v;
  const b = bytesOf(v);
  if (b !== undefined) yield b;
  else if (typeof v?.[toAsyncStreamable] === "function") yield* flatAsync(v[toAsyncStreamable]());
  else if (typeof v?.[toStreamable] === "function") yield* flatAsync(v[toStreamable]());
  else if (typeof v?.[Symbol.asyncIterator] === "function") for await (const x of v) yield* flatAsync(x);
  else if (typeof v?.[Symbol.iterator] === "function") for (const x of v) yield* flatAsync(x);
  else throw argType("value", kinds + ", AsyncIterable, or toStreamable", v);
}

function checkInput(input: any): void {
  if (input === null || input === undefined) throw argType("input", "a non-null value", input);
}

// fromSync(input): its batches, an array of chunks one batch, any other item the batch of its chunks
export function fromSync(input: any): Iterable<Uint8Array[]> {
  checkInput(input);
  if (bytesOf(input) === undefined && typeof input[toStreamable] === "function") input = input[toStreamable]();
  const b = bytesOf(input);
  if (b === undefined && typeof input?.[Symbol.iterator] !== "function") {
    throw argType("input", typeof input?.then === "function" ? "a synchronous input (not Promise)" : typeof input?.[Symbol.asyncIterator] === "function" ? "a synchronous input (not AsyncIterable)" : kinds + ", or toStreamable", input);
  }
  return {
    *[Symbol.iterator]() {
      if (b !== undefined) {
        yield [b];
        return;
      }
      for (const item of input) {
        const batch = [...flat(item)];
        if (batch.length > 0) yield batch;
      }
    },
  };
}

export function from(input: any): AsyncIterable<Uint8Array[]> {
  checkInput(input);
  const b = bytesOf(input);
  if (b === undefined && ![toAsyncStreamable, toStreamable, Symbol.asyncIterator, Symbol.iterator].some((k) => typeof input[k] === "function")) {
    throw argType("input", kinds + ", AsyncIterable, toStreamable, or toAsyncStreamable", input);
  }
  return {
    async *[Symbol.asyncIterator]() {
      if (b !== undefined) {
        yield [b];
        return;
      }
      let source = typeof input[toAsyncStreamable] === "function" ? input[toAsyncStreamable]() : typeof input[toStreamable] === "function" ? input[toStreamable]() : input;
      if (typeof source?.then === "function") source = await source;
      if (bytesOf(source) !== undefined || (typeof source?.[Symbol.asyncIterator] !== "function" && typeof source?.[Symbol.iterator] !== "function")) source = [source];
      for await (const item of source) {
        const batch: Uint8Array[] = [];
        for await (const chunk of flatAsync(item)) batch.push(chunk);
        if (batch.length > 0) yield batch;
      }
    },
  };
}

function checkOptions(options: any, sync: boolean): any {
  if (options === undefined) return {};
  validateObject(options, "options");
  const { limit, encoding, signal } = options;
  if (limit !== undefined) validateInteger(limit, "options.limit", 0);
  if (encoding !== undefined) {
    if (typeof encoding !== "string") throw argType("options.encoding", "of type string", encoding);
    try {
      new TextDecoder(encoding);
    } catch {
      throw nodeError(RangeError, "ERR_INVALID_ARG_VALUE", "The property 'options.encoding' is invalid. Received '" + encoding + "'");
    }
  }
  if (!sync) validateAbortSignal(signal, "options.signal");
  return options;
}

// a collector of chunks that fails past LIMIT bytes
function collector(limit: number | undefined) {
  const chunks: Uint8Array[] = [];
  let total = 0;
  return {
    chunks,
    add(batch: Uint8Array[]) {
      for (const c of batch) {
        total += c.byteLength;
        if (limit !== undefined && total > limit) throw outOfRange("totalBytes", "<= " + limit, total);
        chunks.push(c);
      }
    },
  };
}

function collectSync(source: any, options: any): Uint8Array[] {
  const all = collector(options.limit);
  for (const batch of fromSync(source)) all.add(batch);
  return all.chunks;
}

async function collect(source: any, options: any): Promise<Uint8Array[]> {
  const { signal } = options;
  signal?.throwIfAborted();
  const all = collector(options.limit);
  for await (const batch of from(source)) {
    signal?.throwIfAborted();
    all.add(batch);
  }
  return all.chunks;
}

function join(chunks: Uint8Array[]): Uint8Array {
  let n = 0;
  for (const c of chunks) n += c.byteLength;
  const out = new Uint8Array(n);
  n = 0;
  for (const c of chunks) {
    out.set(c, n);
    n += c.byteLength;
  }
  return out;
}

const decode = (chunks: Uint8Array[], options: any) => new TextDecoder(options.encoding ?? "utf-8", { fatal: true }).decode(join(chunks));

export async function bytes(source: any, options?: any): Promise<Uint8Array> {
  return join(await collect(source, checkOptions(options, false)));
}
export async function text(source: any, options?: any): Promise<string> {
  const o = checkOptions(options, false);
  return decode(await collect(source, o), o);
}
export async function arrayBuffer(source: any, options?: any): Promise<ArrayBuffer> {
  return join(await collect(source, checkOptions(options, false))).buffer as ArrayBuffer;
}
export async function array(source: any, options?: any): Promise<Uint8Array[]> {
  return collect(source, checkOptions(options, false));
}
export function bytesSync(source: any, options?: any): Uint8Array {
  return join(collectSync(source, checkOptions(options, true)));
}
export function textSync(source: any, options?: any): string {
  const o = checkOptions(options, true);
  return decode(collectSync(source, o), o);
}
export function arrayBufferSync(source: any, options?: any): ArrayBuffer {
  return join(collectSync(source, checkOptions(options, true))).buffer as ArrayBuffer;
}
export function arraySync(source: any, options?: any): Uint8Array[] {
  return collectSync(source, checkOptions(options, true));
}

function refused(name: string): any {
  const f = function (..._args: any[]): never {
    throw nodeError(Error, "ERR_BUILTIN_NOT_PROVIDED", "Arbace's Bun layer does not provide node:stream/iter's " + name);
  };
  Object.defineProperty(f, "name", { value: name });
  return f;
}

export const push = refused("push");
export const duplex = refused("duplex");
export const pull = refused("pull");
export const pullSync = refused("pullSync");
export const pipeTo = refused("pipeTo");
export const pipeToSync = refused("pipeToSync");
export const merge = refused("merge");
export const broadcast = refused("broadcast");
export const Broadcast = refused("Broadcast");
export const share = refused("share");
export const shareSync = refused("shareSync");
export const Share = refused("Share");
export const SyncShare = refused("SyncShare");
export const tap = refused("tap");
export const tapSync = refused("tapSync");
export const ondrain = refused("ondrain");
export const fromReadable = refused("fromReadable");
export const fromWritable = refused("fromWritable");
export const toReadable = refused("toReadable");
export const toReadableSync = refused("toReadableSync");
export const toWritable = refused("toWritable");

// Stream: the module's functions under one name
export const Stream = Object.freeze({
  push, duplex, from, fromSync, pull, pullSync, pipeTo, pipeToSync, bytes, text, arrayBuffer, array, bytesSync, textSync,
  arrayBufferSync, arraySync, merge, broadcast, share, shareSync, tap, tapSync, ondrain, toStreamable, toAsyncStreamable,
  broadcastProtocol, shareProtocol, shareSyncProtocol, drainableProtocol,
});

const all: any = { ...Stream, Stream, Broadcast, Share, SyncShare, fromReadable, fromWritable, toReadable, toReadableSync, toWritable };
export default all;
