// decodeData and flushData below are ported from Node's src/string_decoder.cc (StringDecoder::DecodeData, FlushData)
// (nodejs/node), whose notice follows (LICENSE.md, "Node.js").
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
// node:string_decoder (doc/js/SPEC.md §17.2's JS10.4; JS11.4) as Node's documentation states it (string_decoder.md) and
// as Node behaves: a decoder that keeps an incomplete character (UTF-8, UTF-16LE) or base64 group between writes in a
// four-byte buffer (lastChar), with the bytes still missing (lastNeed) and those buffered (lastTotal less lastNeed); a UTF-8
// character cut by a byte that is not a continuation is decoded as it stands; end() flushes what is buffered (UTF-16LE's
// odd byte dropped) and leaves lastChar's bytes. StringDecoder is a function, so that it can be called without new (Node's
// legacy callers: an object receiver initialized and returned, else a new decoder) and extended by a class. The
// class about them is Arbace's own, from the documentation and Node's observable behaviour.
import bn from "arbace:native/buffer";
import { normalizeEncoding } from "arbace:layer/internal/encoding";
import { argType, nodeError } from "arbace:layer/internal/errors";

// a decoder's state: the incomplete character's bytes, the bytes missing and the bytes buffered
interface State {
  chars: Uint8Array;
  missing: number;
  buffered: number;
}

const states = new WeakMap<object, State>();

function init(self: any, encoding: any): any {
  const e = normalizeEncoding(encoding);
  if (e === undefined) throw nodeError(TypeError, "ERR_UNKNOWN_ENCODING", "Unknown encoding: " + encoding);
  self.encoding = e;
  states.set(self, { chars: new Uint8Array(4), missing: 0, buffered: 0 });
  return self;
}

function stateOf(self: any): State {
  const s = states.get(self);
  if (s === undefined) throw nodeError(TypeError, "ERR_INVALID_THIS", 'Value of "this" must be of type StringDecoder');
  return s;
}

function makeString(b: Uint8Array, enc: string): string {
  return b.length ? (bn.decode(b, enc) as string) : "";
}

// decodeData is Node's: finish the buffered character from the chunk's first bytes, then keep the chunk's incomplete tail
function decodeData(st: State, enc: string, data: Uint8Array): string {
  if (enc !== "utf8" && enc !== "utf16le" && enc !== "base64" && enc !== "base64url") return makeString(data, enc);
  let prepend: string | undefined;
  let body: string;
  if (st.missing > 0) {
    if (enc === "utf8") {
      // a byte that is not a continuation ends the incomplete character: the bytes before it complete it as they are
      for (let i = 0; i < data.length && i < st.missing; i++) {
        if ((data[i] & 0xc0) !== 0x80) {
          st.missing = 0;
          st.chars.set(data.subarray(0, i), st.buffered);
          st.buffered += i;
          data = data.subarray(i);
          break;
        }
      }
    }
    const found = Math.min(data.length, st.missing);
    st.chars.set(data.subarray(0, found), st.buffered);
    data = data.subarray(found);
    st.missing -= found;
    st.buffered += found;
    if (st.missing === 0) {
      prepend = makeString(st.chars.subarray(0, st.buffered), enc);
      st.buffered = 0;
    }
  }
  let n = data.length;
  if (n === 0) {
    body = prepend ?? "";
    prepend = undefined;
  } else {
    if (enc === "utf8" && data[n - 1] & 0x80) {
      for (let i = n - 1; ; i--) {
        st.buffered++;
        if ((data[i] & 0xc0) === 0x80) {
          if (st.buffered >= 4 || i === 0) {
            st.buffered = 0;
            break;
          }
        } else {
          if ((data[i] & 0xe0) === 0xc0) st.missing = 2;
          else if ((data[i] & 0xf0) === 0xe0) st.missing = 3;
          else if ((data[i] & 0xf8) === 0xf0) st.missing = 4;
          else {
            st.buffered = 0;
            break;
          }
          if (st.buffered >= st.missing) {
            st.missing = 0;
            st.buffered = 0;
          }
          st.missing -= st.buffered;
          break;
        }
      }
    } else if (enc === "utf16le") {
      if (n % 2 === 1) {
        st.buffered = 1;
        st.missing = 1;
      } else if ((data[n - 1] & 0xfc) === 0xd8) {
        st.buffered = 2;
        st.missing = 2;
      }
    } else if (enc === "base64" || enc === "base64url") {
      st.buffered = n % 3;
      if (st.buffered > 0) st.missing = 3 - st.buffered;
    }
    if (st.buffered > 0) {
      n -= st.buffered;
      st.chars.set(data.subarray(n, n + st.buffered), 0);
    }
    body = makeString(data.subarray(0, n), enc);
  }
  return prepend === undefined ? body : prepend + body;
}

function flushData(st: State, enc: string): string {
  if (enc === "utf16le" && st.buffered % 2 === 1) {
    st.missing--;
    st.buffered--;
  }
  if (st.buffered === 0) {
    st.missing = 0;
    return "";
  }
  const s = makeString(st.chars.subarray(0, st.buffered), enc);
  st.missing = 0;
  st.buffered = 0;
  return s;
}

function viewOf(buf: any): Uint8Array {
  if (!ArrayBuffer.isView(buf)) throw argType("buf", "an instance of Buffer, TypedArray, or DataView", buf);
  return new Uint8Array(buf.buffer, buf.byteOffset, buf.byteLength);
}

export function StringDecoder(this: any, encoding?: any): any {
  if (new.target === undefined) {
    // called: an object receiver initialized and returned (body-parser's style), else a new decoder
    if (this !== null && (typeof this === "object" || typeof this === "function")) return init(this, encoding);
    return new (StringDecoder as any)(encoding);
  }
  init(this, encoding);
}

StringDecoder.prototype.write = function write(this: any, buf: any): string {
  if (typeof buf === "string") return buf;
  const v = viewOf(buf);
  return decodeData(stateOf(this), this.encoding, v);
};

StringDecoder.prototype.end = function end(this: any, buf?: any): string {
  let s = "";
  if (buf !== undefined) s = this.write(buf);
  return s + flushData(stateOf(this), this.encoding);
};

StringDecoder.prototype.text = function text(this: any, buf: any, offset: number): string {
  const st = stateOf(this);
  st.missing = 0;
  st.buffered = 0;
  const v = viewOf(buf);
  const o = offset | 0;
  return this.write(o < 0 ? v.subarray(v.length) : v.subarray(o));
};

Object.defineProperties(StringDecoder.prototype, {
  lastChar: {
    configurable: true,
    enumerable: true,
    get(this: any) {
      return Buffer.from(stateOf(this).chars.buffer, 0, 4);
    },
  },
  lastNeed: {
    configurable: true,
    enumerable: true,
    get(this: any) {
      return stateOf(this).missing;
    },
  },
  lastTotal: {
    configurable: true,
    enumerable: true,
    get(this: any) {
      const st = stateOf(this);
      return st.buffered + st.missing;
    },
  },
});

export default { StringDecoder };
