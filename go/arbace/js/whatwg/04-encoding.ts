// The Encoding standard's TextEncoder, TextDecoder (UTF-8 and UTF-16 here, every other encoding of the standard by encoding.go's
// decoders, JS11.4),
// TextEncoderStream and TextDecoderStream; HTML's atob and btoa (forgiving-base64); the Compression standard's
// CompressionStream and DecompressionStream (deflate, deflate-raw, gzip: natives.go's zNew and zPush over Go's compress; brotli and zstd
// in their uncompressed forms, below; JS10.16: the options' highWaterMark and level, the output in bounded steps).

// get an encoding: the label stripped of ASCII whitespace alone (TAB, LF, FF, CR, SPACE; not String.prototype.trim's set) and
// ASCII-lowercased, then the standard's labels (host.encoding: encoding.go, its tables from the standard's encodings.json); the
// encoding's name in lowercase, undefined for none and for replacement (TextDecoder's RangeError)
function encodingOf(label: any): string | undefined {
  const l = toDOMString(label).replace(/^[\t\n\f\r ]+|[\t\n\f\r ]+$/g, "").replace(/[A-Z]+/g, (c) => c.toLowerCase());
  const name = host.encoding.lookup(l);
  return name === "replacement" ? undefined : name;
}

// WebIDL's dictionary conversion of TextDecoder's options: undefined and null are {}, an object (a function, an array) as
// it is, a primitive refused in Node's words and code (ERR_INVALID_ARG_TYPE), as Bun refuses it
function decoderOptions(o: any): any {
  if (o === undefined || o === null) return {};
  if (typeof o === "object" || typeof o === "function") return o;
  let shown: string;
  if (typeof o === "string") shown = "'" + (o.length > 28 ? o.slice(0, 25) + "..." : o) + "'";
  else if (typeof o === "bigint") shown = String(o) + "n";
  else shown = String(o);
  const e: any = new $TypeError("The \"options\" argument must be of type object. Received type " + typeof o + " (" + shown + ")");
  e.code = "ERR_INVALID_ARG_TYPE";
  throw e;
}

class TextEncoder {
  constructor() {
    encoderBrand.add(this);
  }
  get encoding() {
    if (!encoderBrand.has(this)) illegal("TextEncoder");
    return "utf-8";
  }
  encode(input: any = "") {
    if (!encoderBrand.has(this)) illegal("TextEncoder");
    // toDOMString, not toUSVString: encoding.go's encoder writes a lone surrogate as U+FFFD, as the conversion would make it
    return host.encoding.encode(toDOMString(input));
  }
  encodeInto(source: any, destination: any) {
    if (!encoderBrand.has(this)) illegal("TextEncoder");
    if (!(destination instanceof $Uint8Array)) throw new $TypeError("Failed to execute 'encodeInto' on 'TextEncoder': parameter 2 is not of type 'Uint8Array'.");
    const r = host.encoding.encodeInto(toDOMString(source), destination);
    return { read: r[0], written: r[1] };
  }
}
const encoderBrand = new WeakSet<object>();
idlEnumerable(TextEncoder);
setToStringTag(TextEncoder, "TextEncoder");

// a decoder's state (every encoding's: UTF-8, UTF-16, the single-byte encodings, x-user-defined, gb18030, GBK, Big5, EUC-JP,
// ISO-2022-JP, Shift_JIS, EUC-KR): encoding.go's decoder, a function (buffer, offset, length, flush, reset) over the bytes
// of the buffer (length -1: all of them; a detached buffer none), reset first when reset, whose null is an error under
// fatal; the deliberate fault decoder-no-restore (the driver's --fault, a control's): the bytes a handler restores dropped
function newDecoderState(d: any): any {
  return host.encoding.decoder(d.encoding, d.fatal, faults.has("decoder-no-restore"));
}

const decoderSlot = new WeakMap<object, any>();

function decoderOf(o: any): any {
  const d = decoderSlot.get(o);
  if (!d) illegal("TextDecoder");
  return d;
}

// decoderDecode decodes a buffer source's bytes (undefined: none) with the decoder d's state
function decoderDecode(d: any, input: any, stream: boolean): string {
  const reset = !d.doNotFlush;
  if (reset) d.bomSeen = false;
  if (d.state === undefined) d.state = newDecoderState(d);
  d.doNotFlush = stream;
  let s: any;
  if (input === undefined) s = d.state(undefined, 0, 0, !stream, reset);
  else if ($isView(input)) s = d.state(viewBuffer(input), viewByteOffset(input), viewByteLength(input), !stream, reset);
  else s = d.state(input, 0, -1, !stream, reset);
  if (s === null) {
    const e: any = new $TypeError("The encoded data was not valid for encoding " + d.encoding);
    e.code = "ERR_ENCODING_INVALID_ENCODED_DATA";
    throw e;
  }
  if (!d.ignoreBOM && !d.bomSeen && (d.encoding === "utf-8" || d.encoding === "utf-16le" || d.encoding === "utf-16be")) {
    if (s.length > 0) {
      d.bomSeen = true;
      if (s.charCodeAt(0) === 0xfeff) s = s.slice(1);
    }
  }
  return s;
}

class TextDecoder {
  constructor(label: any = "utf-8", options: any = undefined) {
    const o = decoderOptions(options);
    const enc = encodingOf(label);
    if (enc === undefined) throw new $RangeError("The \"" + toDOMString(label) + "\" encoding is not supported");
    decoderSlot.set(this, { encoding: enc, fatal: !!o.fatal, ignoreBOM: !!o.ignoreBOM, doNotFlush: false, bomSeen: false, state: undefined });
  }
  get encoding() { return decoderOf(this).encoding; }
  get fatal() { return decoderOf(this).fatal; }
  get ignoreBOM() { return decoderOf(this).ignoreBOM; }
  decode(input: any = undefined, options: any = undefined) {
    const d = decoderOf(this);
    const opts = decoderOptions(options);
    if (input !== undefined && !isBufferSource(input)) throw new $TypeError("Failed to execute 'decode' on 'TextDecoder': parameter 1 is not of type 'ArrayBuffer' or 'ArrayBufferView'.");
    const stream = !!opts.stream;
    try {
      return decoderDecode(d, input, stream);
    } catch (e) {
      d.doNotFlush = false;
      throw e;
    }
  }
}
idlEnumerable(TextDecoder);
setToStringTag(TextDecoder, "TextDecoder");

// HTML's forgiving-base64
const $fromBase64 = ($Uint8Array as any).fromBase64, $toBase64 = ($Uint8Array.prototype as any).toBase64;
const $fromCharCode = $String.fromCharCode;

function btoa(data: any) {
  if (arguments.length === 0) throw new $TypeError("btoa requires 1 argument (a string)");
  const s = toDOMString(data);
  if (/[^\x00-\xff]/.test(s)) throw domException("Invalid character", "InvalidCharacterError");
  // an ASCII string's bytes are its UTF-8
  let b = /[^\x00-\x7f]/.test(s) ? null : utf8Encode(s);
  if (b === null) {
    b = new $Uint8Array(s.length);
    for (let i = 0; i < s.length; i++) b[i] = s.charCodeAt(i);
  }
  return $apply($toBase64, b, []);
}

// forgivingBase64(S): HTML's forgiving-base64 decode of S, its bytes; null when it fails
function forgivingBase64(s: string): Uint8Array | null {
  s = s.replace(/[\t\n\f\r ]/g, "");
  if (s.length % 4 === 0) s = s.replace(/==?$/, "");
  if (s.length % 4 === 1 || /[^A-Za-z0-9+/]/.test(s)) return null;
  // loose: the last group may be short, its spare bits dropped
  return $apply($fromBase64, $Uint8Array, [s, { lastChunkHandling: "loose" }]);
}

function atob(data: any) {
  if (arguments.length === 0) throw new $TypeError("atob requires 1 argument (a string)");
  const b = forgivingBase64(toDOMString(data));
  if (b === null) throw domException("The string contains invalid characters.", "InvalidCharacterError");
  let out = "";
  for (let i = 0; i < b.length; i += 4096) out += $apply($fromCharCode, $String, b.subarray(i, i + 4096));
  return out;
}

// the streams' classes: a TransformStream inside, its readable and writable exposed
const encodeStreamSlot = new WeakMap<object, any>();

function genericTransformAccessors(C: any, name: string) {
  $defineProperty(C.prototype, "readable", {
    get(this: any) {
      const s = encodeStreamSlot.get(this);
      if (!s) illegal(name);
      return s.ts.readable.obj;
    },
    enumerable: true, configurable: true,
  });
  $defineProperty(C.prototype, "writable", {
    get(this: any) {
      const s = encodeStreamSlot.get(this);
      if (!s) illegal(name);
      return s.ts.writable.obj;
    },
    enumerable: true, configurable: true,
  });
}

class TextEncoderStream {
  constructor() {
    let pending: number | null = null;
    const ts = createTransformStream((chunk: any) => {
      try {
        let s = toDOMString(chunk);
        if (pending !== null) {
          s = $String.fromCharCode(pending) + s;
          pending = null;
        }
        const last = s.charCodeAt(s.length - 1);
        if (last >= 0xd800 && last <= 0xdbff) {
          pending = last;
          s = s.slice(0, -1);
        }
        if (s.length > 0) transformStreamDefaultControllerEnqueue(ts.controller, utf8Encode(s));
        return resolvedWith(undefined);
      } catch (e) {
        return rejectedWith(e);
      }
    }, () => {
      if (pending !== null) transformStreamDefaultControllerEnqueue(ts.controller, new $Uint8Array([0xef, 0xbf, 0xbd]));
      return resolvedWith(undefined);
    });
    encodeStreamSlot.set(this, { ts });
  }
  get encoding() {
    if (!encodeStreamSlot.has(this)) illegal("TextEncoderStream");
    return "utf-8";
  }
}
genericTransformAccessors(TextEncoderStream, "TextEncoderStream");
idlEnumerable(TextEncoderStream);
setToStringTag(TextEncoderStream, "TextEncoderStream");

class TextDecoderStream {
  constructor(label: any = "utf-8", options: any = undefined) {
    const o = decoderOptions(options);
    const enc = encodingOf(label);
    if (enc === undefined) throw new $RangeError("The \"" + toDOMString(label) + "\" encoding is not supported");
    const d = { encoding: enc, fatal: !!o.fatal, ignoreBOM: !!o.ignoreBOM, doNotFlush: false, bomSeen: false, state: undefined };
    const ts = createTransformStream((chunk: any) => {
      try {
        if (!isBufferSource(chunk)) throw new $TypeError("The chunk is not an ArrayBuffer or an ArrayBufferView");
        const s = decoderDecode(d, chunk, true);
        if (s.length > 0) transformStreamDefaultControllerEnqueue(ts.controller, s);
        return resolvedWith(undefined);
      } catch (e) {
        return rejectedWith(e);
      }
    }, () => {
      try {
        const s = decoderDecode(d, undefined, false);
        if (s.length > 0) transformStreamDefaultControllerEnqueue(ts.controller, s);
        return resolvedWith(undefined);
      } catch (e) {
        return rejectedWith(e);
      }
    });
    encodeStreamSlot.set(this, { ts, d });
  }
  get encoding() {
    const s = encodeStreamSlot.get(this);
    if (!s || !s.d) illegal("TextDecoderStream");
    return s.d.encoding;
  }
  get fatal() {
    const s = encodeStreamSlot.get(this);
    if (!s || !s.d) illegal("TextDecoderStream");
    return s.d.fatal;
  }
  get ignoreBOM() {
    const s = encodeStreamSlot.get(this);
    if (!s || !s.d) illegal("TextDecoderStream");
    return s.d.ignoreBOM;
  }
}
genericTransformAccessors(TextDecoderStream, "TextDecoderStream");
idlEnumerable(TextDecoderStream);
setToStringTag(TextDecoderStream, "TextDecoderStream");

// TextEncoderStream's and TextDecoderStream's inspection (the Bun host's alone): their receiver brand check throwing
// ERR_INVALID_THIS, then the fields Node prints, after Node's lib/internal/webstreams/encoding.js ([kInspect]) and the
// customInspect of its util.js (nodejs/node), whose notice follows (LICENSE.md, "Node.js").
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
if (host.bun) {
  const custom = $Symbol.for("nodejs.util.inspect.custom");
  for (const [C, name] of [[TextEncoderStream, "TextEncoderStream"], [TextDecoderStream, "TextDecoderStream"]] as any[]) {
    $defineProperty(C.prototype, custom, {
      value: function (this: any, depth: any, options: any, inspect: any) {
        const slot = isObject(this) ? encodeStreamSlot.get(this) : undefined;
        if (!slot || (name === "TextDecoderStream" && !slot.d) || (name === "TextEncoderStream" && slot.d)) {
          const e: any = new $TypeError('Value of "this" must be of type ' + name);
          e.code = "ERR_INVALID_THIS";
          throw e;
        }
        if (depth < 0) return this;
        const data: any = { encoding: this.encoding };
        if (name === "TextDecoderStream") {
          data.fatal = this.fatal;
          data.ignoreBOM = this.ignoreBOM;
        }
        data.readable = this.readable;
        data.writable = this.writable;
        const opts: any = { ...options };
        opts.depth = opts.depth === null || opts.depth === undefined ? null : opts.depth - 1;
        return name + " " + inspect(data, opts);
      },
      writable: true, configurable: true,
    });
  }
}

// the natives' {value} or {error: [name, message]}, the error thrown as its DOMException (a TypeError for TypeError)
function nativeResult(r: any): any {
  if (r.error) {
    const [name, msg] = r.error;
    if (name === "TypeError") throw new $TypeError(msg);
    throw domException(msg, name);
  }
  return r.value;
}

// Brotli (RFC 7932) and Zstandard (RFC 8878) for CompressionStream and DecompressionStream (JS10.16), in their uncompressed
// forms as the Bun layer's node:zlib writes them (JS10.13): the encoders hold the input back and write it at the flush,
// brotli as uncompressed meta-blocks after a 16-bit window and an empty last meta-block, zstd as one frame, without a content size, of
// raw blocks (any decoder reads both; not the reference encoders' bytes, whatever the level); the decoders read such streams
// as they arrive (brotli's uncompressed and metadata meta-blocks; zstd's concatenated and skippable frames, raw and RLE
// blocks) and refuse a compressed meta-block or block by name. A decoder's error is a TypeError whose own code is the
// original's (node:zlib's names), the original its cause. Arbace's own, from the RFCs.
function codecError(code: string, message: string, errno: number): any {
  const cause: any = new Error(message);
  cause.code = code;
  cause.errno = errno;
  const e: any = new $TypeError(message, { cause });
  e.code = code;
  return e;
}

const needMore = {};

function joinBytes(parts: Uint8Array[]): Uint8Array {
  let n = 0;
  for (const p of parts) n += p.length;
  const out = new $Uint8Array(n);
  let o = 0;
  for (const p of parts) {
    out.set(p, o);
    o += p.length;
  }
  return out;
}

function brotliEncode(src: Uint8Array): Uint8Array {
  const parts: Uint8Array[] = [];
  let acc = 0, n = 0, out: number[] = [];
  const put = (v: number, w: number) => {
    for (let i = 0; i < w; i++) {
      acc |= ((v >>> i) & 1) << n;
      if (++n === 8) {
        out.push(acc);
        acc = 0;
        n = 0;
      }
    }
  };
  const align = () => {
    if (n) put(0, 8 - n);
  };
  put(0, 1); // WBITS 16
  for (let off = 0; off < src.length; off += 65536) {
    const len = Math.min(65536, src.length - off);
    put(0, 1); // ISLAST
    put(0, 2); // MNIBBLES 4
    put(len - 1, 16);
    put(1, 1); // ISUNCOMPRESSED
    align();
    parts.push(new $Uint8Array(out));
    out = [];
    parts.push(src.subarray(off, off + len));
  }
  put(1, 1); // ISLAST
  put(1, 1); // ISLASTEMPTY
  align();
  parts.push(new $Uint8Array(out));
  return joinBytes(parts);
}

function zstdEncode(src: Uint8Array): Uint8Array {
  const n = src.length;
  // the header of a stream encoder, which does not know the whole size when it begins in the reference encoder: no content
  // size and not single-segment (descriptor 0), a window of 128 KiB, the size of a block
  const head: number[] = [0x28, 0xb5, 0x2f, 0xfd, 0x00, 0x38];
  const maxBlock = 128 * 1024;
  const blocks = Math.max(1, Math.ceil(n / maxBlock));
  const out = new $Uint8Array(head.length + blocks * 3 + n);
  out.set(head, 0);
  let o = head.length;
  for (let b = 0; b < blocks; b++) {
    const off = b * maxBlock;
    const len = Math.min(maxBlock, n - off);
    const h = len * 8 + (b === blocks - 1 ? 1 : 0);
    out[o++] = h & 255;
    out[o++] = (h >>> 8) & 255;
    out[o++] = (h >>> 16) & 255;
    out.set(src.subarray(off, off + len), o);
    o += len;
  }
  return out;
}

// a streaming decoder: buf holds the bytes not yet taken; step() takes what is whole, rolling back to the last whole unit
function brotliDecoder() {
  let buf = new $Uint8Array(0), pos = 0, bit = 0, started = false, ended = false;
  const get = (w: number): number => {
    let v = 0;
    for (let i = 0; i < w; i++) {
      if (pos >= buf.length) throw needMore;
      v |= ((buf[pos] >>> bit) & 1) << i;
      if (++bit === 8) {
        bit = 0;
        pos++;
      }
    }
    return v >>> 0;
  };
  const align = (which: string) => {
    if (bit) {
      if (buf[pos] >>> bit) throw codecError("ERR__ERROR_FORMAT_" + which, "Decompression failed", -14);
      bit = 0;
      pos++;
    }
  };
  return (chunk: Uint8Array, final: boolean): Uint8Array => {
    if (chunk.length) {
      if (ended) throw codecError("ERR_TRAILING_JUNK_AFTER_STREAM_END", "Trailing junk after stream end", -5);
      const b = new $Uint8Array(buf.length - pos + chunk.length);
      b.set(buf.subarray(pos), 0);
      b.set(chunk, buf.length - pos);
      buf = b;
      pos = 0;
    }
    const outs: Uint8Array[] = [];
    let cpos = pos, cbit = bit;
    try {
      if (!started) {
        if (get(1)) {
          const n = get(3);
          if (n === 0 && get(3) === 1) throw codecError("ERR__ERROR_FORMAT_WINDOW_BITS", "Decompression failed", -13);
        }
        started = true;
        cpos = pos;
        cbit = bit;
      }
      while (!ended) {
        const last = get(1);
        if (last && get(1)) {
          align("PADDING_2");
          ended = true;
          break;
        }
        const mn = get(2);
        if (mn === 3) {
          if (get(1)) throw codecError("ERR__ERROR_FORMAT_RESERVED", "Decompression failed", -11);
          const skipBytes = get(2);
          let skip = 0;
          for (let i = 0; i < skipBytes; i++) skip |= get(8) << (8 * i);
          if (skipBytes) skip += 1;
          align("PADDING_1");
          if (pos + skip > buf.length) throw needMore;
          pos += skip;
          if (last) {
            ended = true;
            break;
          }
        } else {
          const mlen = get((mn + 4) * 4) + 1;
          if (last || !get(1)) {
            throw codecError("ERR_METHOD_NOT_IMPLEMENTED",
              "A compressed brotli meta-block is not provided (Arbace's WHATWG layer reads brotli's uncompressed meta-blocks alone: RFC 7932's prefix codes and static dictionary are not provided)", -31);
          }
          align("PADDING_1");
          if (pos + mlen > buf.length) throw needMore;
          outs.push(buf.slice(pos, pos + mlen));
          pos += mlen;
        }
        cpos = pos;
        cbit = bit;
      }
      if (ended && pos < buf.length) throw codecError("ERR_TRAILING_JUNK_AFTER_STREAM_END", "Trailing junk after stream end", -5);
    } catch (e) {
      if (e !== needMore) throw e;
      pos = cpos;
      bit = cbit;
    }
    if (final && !ended) throw codecError("Z_BUF_ERROR", "unexpected end of file", -5);
    return joinBytes(outs);
  };
}

function zstdDecoder() {
  let buf = new $Uint8Array(0), pos = 0, inFrame = false, checksum = 0, seen = false;
  const need = (k: number) => {
    if (pos + k > buf.length) throw needMore;
  };
  return (chunk: Uint8Array, final: boolean): Uint8Array => {
    if (chunk.length) {
      const b = new $Uint8Array(buf.length - pos + chunk.length);
      b.set(buf.subarray(pos), 0);
      b.set(chunk, buf.length - pos);
      buf = b;
      pos = 0;
    }
    const outs: Uint8Array[] = [];
    let cpos = pos;
    try {
      while (pos < buf.length || inFrame) {
        if (!inFrame) {
          need(4);
          const magic = (buf[pos] | (buf[pos + 1] << 8) | (buf[pos + 2] << 16) | (buf[pos + 3] << 24)) >>> 0;
          if ((magic & 0xfffffff0) === 0x184d2a50) {
            need(8);
            const size = (buf[pos + 4] | (buf[pos + 5] << 8) | (buf[pos + 6] << 16) | (buf[pos + 7] << 24)) >>> 0;
            need(8 + size);
            pos += 8 + size;
            cpos = pos;
            continue;
          }
          if (magic !== 0xfd2fb528) {
            if (seen) throw codecError("ERR_TRAILING_JUNK_AFTER_STREAM_END", "Trailing junk after stream end", -5);
            throw codecError("ZSTD_error_prefix_unknown", "Unknown frame descriptor", -10);
          }
          need(5);
          const d = buf[pos + 4];
          const fcsFlag = d >>> 6, single = (d >>> 5) & 1, dictFlag = d & 3;
          if ((d >>> 3) & 1) throw codecError("ZSTD_error_frameParameter_unsupported", "Unsupported frame parameter", -14);
          const skip = (single ? 0 : 1) + [0, 1, 2, 4][dictFlag] + [single ? 1 : 0, 2, 4, 8][fcsFlag];
          need(5 + skip);
          pos += 5 + skip;
          checksum = (d >>> 2) & 1;
          inFrame = true;
          seen = true;
          cpos = pos;
        }
        need(3);
        const h = buf[pos] | (buf[pos + 1] << 8) | (buf[pos + 2] << 16);
        const last = h & 1, type = (h >>> 1) & 3, size = h >>> 3;
        if (type === 0) {
          need(3 + size + (last ? 4 * checksum : 0));
          outs.push(buf.slice(pos + 3, pos + 3 + size));
          pos += 3 + size;
        } else if (type === 1) {
          need(4 + (last ? 4 * checksum : 0));
          outs.push(new $Uint8Array(size).fill(buf[pos + 3]));
          pos += 4;
        } else if (type === 2) {
          throw codecError("ERR_METHOD_NOT_IMPLEMENTED",
            "A compressed zstd block is not provided (Arbace's WHATWG layer reads zstd's raw and RLE blocks alone: RFC 8878's literals, sequences and FSE tables are not provided)", -31);
        } else {
          throw codecError("ZSTD_error_corruption_detected", "Data corruption detected", -20);
        }
        if (last) {
          pos += 4 * checksum;
          inFrame = false;
        }
        cpos = pos;
      }
    } catch (e) {
      if (e !== needMore) throw e;
      pos = cpos;
    }
    if (final && (inFrame || pos < buf.length || !seen)) throw codecError("ZSTD_error_srcSize_wrong", "Src size is incorrect", -72);
    return joinBytes(outs);
  };
}

// the held-back encoder of brotli and zstd: nothing until the flush, then the whole stream
function heldEncoder(encode: (b: Uint8Array) => Uint8Array) {
  const parts: Uint8Array[] = [];
  return (chunk: Uint8Array, final: boolean): Uint8Array => {
    if (chunk.length) parts.push(chunk);
    return final ? encode(joinBytes(parts)) : new $Uint8Array(0);
  };
}

const compressionLevels: Record<string, [number, number]> = { __proto__: null as any,
  gzip: [0, 9], deflate: [0, 9], "deflate-raw": [0, 9], brotli: [0, 11], zstd: [1, 22],
};

function compressionCoder(f: string, compress: boolean, level: any): (chunk: Uint8Array, final: boolean) => Uint8Array {
  // the host's coders, when it has them (the Bun host: zlib 1.3's compression, the brotli and zstd libraries both ways, JS11.4
  // round 3): the global's Symbol.for("arbace.compression"), a function of the format, the direction and the level that answers
  // a coder or undefined
  const g: any = host.global;
  const make = g[g.Symbol.for("arbace.compression")];
  if (typeof make === "function") {
    const c = make(f, compress, level);
    if (c !== undefined) return c;
  }
  if (f === "brotli") return compress ? heldEncoder(brotliEncode) : brotliDecoder();
  if (f === "zstd") return compress ? heldEncoder(zstdEncode) : zstdDecoder();
  const h = nativeResult(native.zNew(f, compress, level === undefined ? -1 : level));
  return (chunk: Uint8Array, final: boolean) => nativeResult(native.zPush(h, chunk, final));
}

function compressionStream(self: any, format: any, options: any, compress: boolean, name: string) {
  const f = toDOMString(format);
  if (options !== undefined && options !== null && !isObject(options)) {
    throw new $TypeError("Failed to construct '" + name + "': The provided value is not of type 'QueuingStrategy'.");
  }
  let hwm = 65536;
  let level: any = undefined;
  if (isObject(options)) {
    if (options.highWaterMark !== undefined) {
      hwm = Number(options.highWaterMark);
      if (hwm !== hwm || hwm < 0) throw new $RangeError("Invalid highWaterMark");
    }
    if (compress && options.level !== undefined && compressionLevels[f] !== undefined) {
      const [lo, hi] = compressionLevels[f];
      const l = options.level;
      if (typeof l !== "number" || !Number.isInteger(l) || l < lo || l > hi) {
        throw new $RangeError("The compression level must be an integer between " + lo + " and " + hi + " for " + f);
      }
      level = l;
    }
  }
  if (!(compressionLevels[f] !== undefined)) throw new $TypeError("Unsupported compression format: '" + f + "'");
  const coder = compressionCoder(f, compress, level);
  let done = false;
  const parked: (() => void)[] = [];
  const abandoned = () => !faults.has("compress-no-abandon") && ts.writable.state !== "writable" && ts.writable.inFlightCloseRequest === undefined;
  // emit: the output in steps of at most the high water mark (or the input chunk's size if larger), each step after the
  // first waiting until the readable side asks for more; a readable that goes away settles the write
  const emit = (out: Uint8Array, inLen: number): any => {
    const step = faults.has("compress-whole") ? Infinity : Math.max(hwm, inLen);
    if (out.length <= step || step === 0) {
      if (out.length > 0 && readableStreamDefaultControllerCanCloseOrEnqueue(ts.readable.controller)) transformStreamDefaultControllerEnqueue(ts.controller, out);
      return resolvedWith(undefined);
    }
    let off = 0;
    const next = (): any => {
      if (!readableStreamDefaultControllerCanCloseOrEnqueue(ts.readable.controller)) return undefined;
      const end = Math.min(off + step, out.length);
      transformStreamDefaultControllerEnqueue(ts.controller, out.subarray(off, end));
      off = end;
      if (off >= out.length) return undefined;
      // parked on the readable's backpressure, or until it goes away (JS11.4d: a reader canceled while a flush is parked;
      // the abandoned flush settles the writer's close and the cancel, which share it)
      if (ts.backpressure) {
        const w = newPromise();
        upon(ts.backpressureChangePromise.promise, () => w.resolve(undefined));
        const rs = ts.readable;
        if (rs.state !== "readable") w.resolve(undefined);
        else (rs.watchers ??= []).push(() => w.resolve(undefined));
        // a writable that starts erroring (writer.abort(), node:stream's addAbortSignal) gives the parked chunk up, the abort
        // waits for this write; a close in flight wins, its flush goes on
        parked.push(() => w.resolve(undefined));
        return then(w.promise, () => (abandoned() ? undefined : next()));
      }
      return next();
    };
    try {
      return resolvedWith(next());
    } catch (e) {
      return rejectedWith(e);
    }
  };
  const invalid = () => {
    const e: any = new $TypeError("The \"chunk\" argument must be of type ArrayBuffer or ArrayBufferView");
    e.code = "ERR_INVALID_ARG_TYPE";
    return e;
  };
  const ts = createTransformStream((chunk: any) => {
    try {
      if (!isBufferSource(chunk)) throw invalid();
      if (done) throw new $TypeError("Junk found after end of compressed data.");
      const input = bytesCopy(chunk);
      // a chunk over 128 KiB is coded after the event loop turns (JS10.16, Bun's off-thread codec: the thread is not blocked;
      // two of the host's immediates, so that one queued beside the write runs first)
      const si = (host.global as any).setImmediate;
      if (input.length > 131072 && typeof si === "function") {
        const p = newPromise();
        si(() => si(() => {
          try {
            p.resolve(emit(coder(input, false), input.length));
          } catch (e) {
            done = true;
            p.reject(e);
          }
        }));
        return p.promise;
      }
      return emit(coder(input, false), input.length);
    } catch (e) {
      done = true;
      return rejectedWith(e);
    }
  }, () => {
    try {
      return emit(coder(new $Uint8Array(0), true), 0);
    } catch (e) {
      return rejectedWith(e);
    }
  }, () => {
    // an errored or canceled stream gives its host coder's context back at once, not at its end (which never comes)
    try {
      (coder as any).release?.();
    } catch {}
    return resolvedWith(undefined);
  }, 1);
  // the writable's state, watched: leaving "writable" releases a parked chunk (writableStreamStartErroring's assignment)
  const wrec = ts.writable;
  let wstate = wrec.state;
  $defineProperty(wrec, "state", {
    get: () => wstate,
    set: (v: any) => {
      wstate = v;
      if (v !== "writable" && wrec.inFlightCloseRequest === undefined) for (const r of parked.splice(0)) r();
    },
    configurable: true, enumerable: true,
  });
  encodeStreamSlot.set(self, { ts });
}

class CompressionStream {
  constructor(format: any, options: any = undefined) {
    if (arguments.length === 0) throw new $TypeError("Failed to construct 'CompressionStream': 1 argument required, but only 0 present.");
    compressionStream(this, format, options, true, "CompressionStream");
  }
}
genericTransformAccessors(CompressionStream, "CompressionStream");
idlEnumerable(CompressionStream);
setToStringTag(CompressionStream, "CompressionStream");

class DecompressionStream {
  constructor(format: any, options: any = undefined) {
    if (arguments.length === 0) throw new $TypeError("Failed to construct 'DecompressionStream': 1 argument required, but only 0 present.");
    compressionStream(this, format, options, false, "DecompressionStream");
  }
}
genericTransformAccessors(DecompressionStream, "DecompressionStream");
idlEnumerable(DecompressionStream);
setToStringTag(DecompressionStream, "DecompressionStream");

// the Bun host's seam (node:stream's addAbortSignal on a WritableStream, Node's kControllerErrorFunction): the stream errored
// through its controller; false for anything else or a stream no longer writable
exported("$writableStreamError", (o: any, e: any) => {
  const s = isObject(o) ? wsSlot.get(o) : undefined;
  if (!s || s.state !== "writable") return false;
  writableStreamDefaultControllerError(s.controller, e);
  return true;
});

exported("$readableStreamError", (o: any, e: any) => {
  const s = isObject(o) ? rsSlot.get(o) : undefined;
  if (!s || s.state !== "readable" || s.controller === undefined) return false;
  if (s.controller.kind === "byte") readableByteStreamControllerError(s.controller, e);
  else readableStreamDefaultControllerError(s.controller, e);
  return true;
});

exported("TextEncoder", TextEncoder);
exported("TextDecoder", TextDecoder);
exported("TextEncoderStream", TextEncoderStream);
exported("TextDecoderStream", TextDecoderStream);
exported("CompressionStream", CompressionStream);
exported("DecompressionStream", DecompressionStream);
exported("atob", atob);
exported("btoa", btoa);
