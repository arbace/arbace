// Bun's byte sinks and stream readers (doc/js/SPEC.md §17.2's JS10.12), as Bun's documentation states them
// (docs/runtime/streams.mdx's Bun.ArrayBufferSink, docs/runtime/utils.mdx's Bun.readableStreamTo* and
// concatArrayBuffers): Bun.concatArrayBuffers(buffers, maxLength, asUint8Array), Bun.ArrayBufferSink (start, write, flush,
// end, close), Bun.readableStreamToArray, ToBytes, ToArrayBuffer, ToText, ToJSON, ToBlob and ToFormData. Arbace's own, from
// the documentation.
import web from "arbace:native/web";

const BlobC = web.get("Blob");
const ResponseC = web.get("Response");
const StreamC = web.get("ReadableStream");
// a Blob's stream not yet read is taken whole at once (JS11.4o: Bun's ByteBlobLoader, the WHATWG layer's seam), so its readers'
// promises are already settled when they return
const blobStreamBytes = web.get("$blobStreamBytes");
const wholeNow = (s: any): Uint8Array | undefined => (typeof blobStreamBytes === "function" ? blobStreamBytes(s) : undefined);

// a stream's whole value (the WHATWG layer's $streamTo, JS11.4 STR): its queue taken at once, so that a body at hand fails at the
// call; a direct stream's pull() called once, the stream ending when its promise resolves (through a plain reader an async pull()
// that never closes would be called again for ever); an unusable stream a rejection
const streamTo = web.get("$streamTo");

const encoder = new TextEncoder();

// bytesOf: a chunk's bytes (a string as UTF-8, a view's own range, a buffer whole); undefined for anything else
function bytesOf(v: any): Uint8Array | undefined {
  if (typeof v === "string") return encoder.encode(v);
  if (v instanceof ArrayBuffer || (typeof SharedArrayBuffer !== "undefined" && v instanceof SharedArrayBuffer)) {
    return v.byteLength === 0 ? new Uint8Array(0) : new Uint8Array(v);
  }
  if (ArrayBuffer.isView(v)) return v.byteLength === 0 ? new Uint8Array(0) : new Uint8Array(v.buffer, v.byteOffset, v.byteLength);
  return undefined;
}

function join(parts: Uint8Array[], max = Infinity): Uint8Array {
  let n = 0;
  for (const p of parts) n += p.byteLength;
  if (n > max) n = Math.max(0, Math.floor(max));
  const out = new Uint8Array(n);
  let off = 0;
  for (const p of parts) {
    if (off >= n) break;
    const take = Math.min(p.byteLength, n - off);
    out.set(take === p.byteLength ? p : p.subarray(0, take), off);
    off += take;
  }
  return out;
}

export function concatArrayBuffers(buffers: any, maxLength?: any, asUint8Array?: any): any {
  if (buffers === null || typeof buffers !== "object" || typeof buffers[Symbol.iterator] !== "function") {
    throw new TypeError("Expected an array of ArrayBuffer or TypedArray");
  }
  const parts: Uint8Array[] = [];
  for (const b of buffers) {
    const u = typeof b === "string" ? undefined : bytesOf(b);
    if (u === undefined) throw new TypeError("Expected an array of ArrayBuffer or TypedArray");
    parts.push(u);
  }
  const max = maxLength === undefined || maxLength === null ? Infinity : Number(maxLength);
  const out = join(parts, Number.isNaN(max) ? Infinity : max);
  return asUint8Array ? out : out.buffer;
}

// ArrayBufferSink

const closedError = () => {
  const e: any = new TypeError("Sink has already been closed");
  e.code = "ERR_INVALID_STATE";
  return e;
};

export class ArrayBufferSink {
  #parts: Uint8Array[] = [];
  #closed = false;
  #asUint8Array = false;
  #stream = false;
  #written = 0;

  start(options?: any): void {
    if (this.#closed) throw closedError();
    this.#parts = [];
    this.#written = 0;
    if (options !== undefined && options !== null && typeof options === "object") {
      // each option read once, in Bun's order; a getter that closes the sink is seen after it ran
      const hwm = options.highWaterMark;
      if (this.#closed) throw closedError();
      void hwm;
      const asU8 = options.asUint8Array;
      if (this.#closed) throw closedError();
      const stream = options.stream;
      if (this.#closed) throw closedError();
      this.#asUint8Array = !!asU8;
      this.#stream = !!stream;
    }
  }

  write(chunk: any): number {
    if (this.#closed) throw closedError();
    let u = bytesOf(chunk);
    if (u === undefined) {
      if (chunk !== null && typeof chunk === "object") {
        const s = String(chunk);
        if (this.#closed) throw closedError();
        u = encoder.encode(s);
      } else throw new TypeError("write() expects a string, ArrayBufferView, or ArrayBuffer");
    } else if (typeof chunk !== "string") u = u.slice();
    this.#parts.push(u);
    this.#written += u.byteLength;
    return u.byteLength;
  }

  flush(): any {
    if (this.#closed) throw closedError();
    if (!this.#stream) {
      const n = this.#written;
      this.#written = 0;
      return n;
    }
    const out = join(this.#parts);
    this.#parts = [];
    this.#written = 0;
    return this.#asUint8Array ? out : out.buffer;
  }

  end(): any {
    if (this.#closed) throw closedError();
    const out = join(this.#parts);
    this.#parts = [];
    this.#written = 0;
    this.#closed = true;
    return this.#asUint8Array ? out : out.buffer;
  }

  close(): undefined {
    this.#closed = true;
    this.#parts = [];
    return undefined;
  }
}

// readableStreamTo*

function isStream(s: any): boolean {
  return s !== null && typeof s === "object" && s instanceof StreamC;
}

function needStream(s: any): void {
  if (!isStream(s)) {
    const e: any = new TypeError('The "stream" argument must be an instance of ReadableStream');
    e.code = "ERR_INVALID_ARG_TYPE";
    throw e;
  }
}

export function readableStreamToArray(stream: any): Promise<any[]> {
  needStream(stream);
  return streamTo(stream, "array");
}

export function readableStreamToBytes(stream: any): Promise<Uint8Array> {
  needStream(stream);
  const w = wholeNow(stream);
  return w !== undefined ? Promise.resolve(w) : streamTo(stream, "bytes");
}

export function readableStreamToArrayBuffer(stream: any): Promise<ArrayBuffer> {
  needStream(stream);
  const w = wholeNow(stream);
  return w !== undefined ? Promise.resolve(w.buffer as ArrayBuffer) : streamTo(stream, "arrayBuffer");
}

export function readableStreamToText(stream: any): Promise<string> {
  needStream(stream);
  const w = wholeNow(stream);
  return w !== undefined ? Promise.resolve(new TextDecoder().decode(w)) : streamTo(stream, "text");
}

export function readableStreamToJSON(stream: any): Promise<any> {
  needStream(stream);
  return streamTo(stream, "json");
}

export function readableStreamToBlob(stream: any): Promise<any> {
  needStream(stream);
  const w = wholeNow(stream);
  return w !== undefined ? Promise.resolve(new BlobC([w])) : streamTo(stream, "bytes").then((b: Uint8Array) => new BlobC([b]));
}

export async function readableStreamToFormData(stream: any, boundary?: any): Promise<any> {
  needStream(stream);
  const bytes = await readableStreamToBytes(stream);
  let type = "application/x-www-form-urlencoded";
  if (boundary !== undefined) {
    const b = ArrayBuffer.isView(boundary) ? new TextDecoder().decode(boundary) : String(boundary);
    type = "multipart/form-data; boundary=" + b;
  }
  return new ResponseC(bytes, { headers: { "content-type": type } }).formData();
}

export default {
  concatArrayBuffers,
  ArrayBufferSink,
  readableStreamToArray,
  readableStreamToBytes,
  readableStreamToArrayBuffer,
  readableStreamToText,
  readableStreamToJSON,
  readableStreamToBlob,
  readableStreamToFormData,
};
