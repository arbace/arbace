// escape, unescape and the primitives' conversion below follow Node's lib/querystring.js (qsEscape, qsUnescape,
// stringifyPrimitive) (nodejs/node), whose notice follows (LICENSE.md, "Node.js").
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
// node:querystring (doc/js/SPEC.md §17.2's JS10.4) as Node's documentation states it (querystring.md): parse (decode) and
// stringify (encode) with their separators, maxKeys and coders, escape and unescape (a malformed escape kept as written).
// parse and stringify are Arbace's own, from the documentation.
import bn from "arbace:native/buffer";
import { Buffer } from "node:buffer";

export function unescapeBuffer(s: string, decodeSpaces = false): any {
  const out: number[] = [];
  const src = new Uint8Array(bn.encode(s, "utf8"));
  for (let i = 0; i < src.length; i++) {
    const c = src[i];
    if (c === 43 && decodeSpaces) out.push(32);
    else if (c === 37 && i + 2 < src.length + 0 && isHex(src[i + 1]) && isHex(src[i + 2])) {
      out.push(parseInt(String.fromCharCode(src[i + 1], src[i + 2]), 16));
      i += 2;
    } else out.push(c);
  }
  return Buffer.from(out);
}

function isHex(c: number): boolean {
  return (c >= 48 && c <= 57) || (c >= 65 && c <= 70) || (c >= 97 && c <= 102);
}

export function unescape(s: string, decodeSpaces?: boolean): string {
  try {
    return decodeURIComponent(s);
  } catch {
    return unescapeBuffer(s, decodeSpaces).toString();
  }
}

export function escape(s: any): string {
  if (typeof s !== "string") {
    if (typeof s === "object") s = String(s);
    else s += "";
  }
  return encodeURIComponent(s);
}

function prim(v: any): string {
  if (typeof v === "string") return v;
  if (typeof v === "number" && Number.isFinite(v)) return "" + v;
  if (typeof v === "bigint") return "" + v;
  if (typeof v === "boolean") return v ? "true" : "false";
  return "";
}

export function stringify(obj: any, sep = "&", eq = "=", options?: any): string {
  sep ||= "&";
  eq ||= "=";
  const enc = options && typeof options.encodeURIComponent === "function" ? options.encodeURIComponent : escape;
  if (obj === null || typeof obj !== "object") return "";
  const parts: string[] = [];
  for (const k of Object.keys(obj)) {
    const v = obj[k];
    const ks = enc(prim(k)) + eq;
    if (Array.isArray(v)) for (const x of v) parts.push(ks + enc(prim(x)));
    else parts.push(ks + enc(prim(v)));
  }
  return parts.join(sep);
}

export function parse(qs: any, sep = "&", eq = "=", options?: any): any {
  const obj = Object.create(null);
  if (typeof qs !== "string" || qs.length === 0) return obj;
  sep ||= "&";
  eq ||= "=";
  let maxKeys = 1000;
  if (options && typeof options.maxKeys === "number") maxKeys = options.maxKeys;
  const dec = options && typeof options.decodeURIComponent === "function" ? options.decodeURIComponent : unescape;
  let pieces = qs.split(sep);
  if (maxKeys > 0) pieces = pieces.slice(0, maxKeys);
  for (const p of pieces) {
    if (p.length === 0 && pieces.length > 1) continue;
    const at = p.indexOf(eq);
    let k: string, v: string;
    if (at >= 0) {
      k = p.slice(0, at);
      v = p.slice(at + eq.length);
    } else {
      k = p;
      v = "";
    }
    const d = (x: string) => {
      x = x.replace(/\+/g, " ");
      try {
        return dec(x);
      } catch {
        return unescape(x, true);
      }
    };
    k = d(k);
    v = d(v);
    if (!(k in obj)) obj[k] = v;
    else if (Array.isArray(obj[k])) obj[k].push(v);
    else obj[k] = [obj[k], v];
  }
  return obj;
}

export const decode = parse;
export const encode = stringify;
export default { parse, stringify, decode, encode, escape, unescape, unescapeBuffer };
