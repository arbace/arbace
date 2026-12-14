// the legacy parser below is derived from Node's lib/url.js, and the file URL helpers (fileURLToPath, pathToFileURL,
// urlToHttpOptions) follow lib/internal/url.js (nodejs/node), whose notice follows (LICENSE.md, "Node.js"); punycodeDecode follows
// punycode.js (MIT, Mathias Bynens; LICENSE.md, "Third-party code of the Bun layer").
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
// node:url (doc/js/SPEC.md §17.2's JS10.4) as Node's documentation states it (url.md): the legacy API (parse, format,
// resolve, resolveObject, Url) and the file URL helpers (fileURLToPath, fileURLToPathBuffer, pathToFileURL,
// urlToHttpOptions, domainToASCII, domainToUnicode); URL and URLSearchParams are the globals'. The legacy parser is
// written after the algorithm of Node's lib/url.js (MIT, nodejs/node; its host, escape and resolve rules), JS11.4.
import * as qs from "node:querystring";
import * as path from "node:path";
import { argType, nodeError, getSyntheticLimit, validateString, validateObject } from "arbace:layer/internal/errors";

const g: any = globalThis;
export const URL = g.URL;
export const URLSearchParams = g.URLSearchParams;

export function Url(this: any): void {
  this.protocol = null;
  this.slashes = null;
  this.auth = null;
  this.host = null;
  this.port = null;
  this.hostname = null;
  this.hash = null;
  this.search = null;
  this.query = null;
  this.pathname = null;
  this.path = null;
  this.href = null;
}

const protocolPattern = /^[a-z0-9.+-]+:/i;
const portPattern = /:[0-9]*$/;
const hostPattern = /^\/\/[^@/]+@[^@/]+/;
const simplePathPattern = /^(\/\/?(?!\/)[^?\s]*)(\?[^\s]*)?$/;
const hostnameMaxLen = 255;
const forbiddenHostChars = /[\0\t\n\r #%/:<>?@[\\\]^|]/;
const forbiddenHostCharsIpv6 = /[\0\t\n\r #%/<>?@\\^|]/;
const unsafeProtocol = new Set(["javascript", "javascript:"]);
const hostlessProtocol = new Set(["javascript", "javascript:"]);
const slashedProtocol = new Set(["http", "http:", "https", "https:", "ftp", "ftp:", "gopher", "gopher:", "file", "file:", "ws", "ws:", "wss", "wss:"]);

function invalidURL(input: string): any {
  const e: any = new TypeError("Invalid URL");
  Object.defineProperty(e, "code", { value: "ERR_INVALID_URL", writable: true, enumerable: true, configurable: true });
  e.input = input;
  return e;
}

function isIpv6Hostname(h: string): boolean {
  return h.charCodeAt(0) === 91 && h.charCodeAt(h.length - 1) === 93;
}

const escapedCodes: any = { 9: "%09", 10: "%0A", 13: "%0D", 32: "%20", 34: "%22", 39: "%27", 60: "%3C", 62: "%3E", 92: "%5C", 94: "%5E", 96: "%60", 123: "%7B", 124: "%7C", 125: "%7D" };

function autoEscapeStr(rest: string): string {
  let escaped = "";
  let lastEscapedPos = 0;
  for (let i = 0; i < rest.length; ++i) {
    const c = escapedCodes[rest.charCodeAt(i)];
    if (c) {
      if (i > lastEscapedPos) escaped += rest.slice(lastEscapedPos, i);
      escaped += c;
      lastEscapedPos = i + 1;
    }
  }
  if (lastEscapedPos === 0) return rest;
  if (lastEscapedPos < rest.length) escaped += rest.slice(lastEscapedPos);
  return escaped;
}

function getHostname(self: any, rest: string, hostname: string): string {
  for (let i = 0; i < hostname.length; ++i) {
    const code = hostname.charCodeAt(i);
    if (code === 47 || code === 92 || code === 35 || code === 63 || code === 58) {
      self.hostname = hostname.slice(0, i);
      return "/" + hostname.slice(i) + rest;
    }
  }
  return rest;
}

(Url as any).prototype.parse = function (this: any, url: any, parseQueryString?: any, slashesDenoteHost?: any) {
  validateString(url, "url");
  let hasHash = false;
  let hasAt = false;
  let start = -1;
  let end = -1;
  let rest = "";
  let lastPos = 0;
  for (let i = 0, inWs = false, split = false; i < url.length; ++i) {
    const code = url.charCodeAt(i);
    const isWs = code < 33 || code === 0xa0 || code === 0xfeff;
    if (start === -1) {
      if (isWs) continue;
      lastPos = start = i;
    } else if (inWs) {
      if (!isWs) {
        end = -1;
        inWs = false;
      }
    } else if (isWs) {
      end = i;
      inWs = true;
    }
    if (!split) {
      switch (code) {
        case 64:
          hasAt = true;
          break;
        case 35:
          hasHash = true;
        // fall through
        case 63:
          split = true;
          break;
        case 92:
          if (i - lastPos > 0) rest += url.slice(lastPos, i);
          rest += "/";
          lastPos = i + 1;
          break;
      }
    } else if (!hasHash && code === 35) {
      hasHash = true;
    }
  }
  if (start !== -1) {
    if (lastPos === start) {
      if (end === -1) rest = start === 0 ? url : url.slice(start);
      else rest = url.slice(start, end);
    } else if (end === -1 && lastPos < url.length) {
      rest += url.slice(lastPos);
    } else if (end !== -1 && lastPos < end) {
      rest += url.slice(lastPos, end);
    }
  }

  if (!slashesDenoteHost && !hasHash && !hasAt) {
    const simplePath = simplePathPattern.exec(rest);
    if (simplePath) {
      this.path = rest;
      this.href = rest;
      this.pathname = simplePath[1];
      if (simplePath[2]) {
        this.search = simplePath[2];
        this.query = parseQueryString ? qs.parse(this.search.slice(1)) : this.search.slice(1);
      } else if (parseQueryString) {
        this.search = null;
        this.query = { __proto__: null };
      }
      return this;
    }
  }

  let proto: any = protocolPattern.exec(rest);
  let lowerProto: any;
  if (proto) {
    proto = proto[0];
    lowerProto = proto.toLowerCase();
    this.protocol = lowerProto;
    rest = rest.slice(proto.length);
  }

  let slashes: any;
  if (slashesDenoteHost || proto || hostPattern.test(rest)) {
    slashes = rest.charCodeAt(0) === 47 && rest.charCodeAt(1) === 47;
    if (slashes && !(proto && hostlessProtocol.has(lowerProto))) {
      rest = rest.slice(2);
      this.slashes = true;
    }
  }

  if (!hostlessProtocol.has(lowerProto) && (slashes || (proto && !slashedProtocol.has(proto)))) {
    let hostEnd = -1;
    let atSign = -1;
    let nonHost = -1;
    for (let i = 0; i < rest.length; ++i) {
      switch (rest.charCodeAt(i)) {
        case 9:
        case 10:
        case 13:
          rest = rest.slice(0, i) + rest.slice(i + 1);
          i -= 1;
          break;
        case 32: case 34: case 37: case 39: case 59: case 60: case 62: case 92: case 94: case 96: case 123: case 124: case 125:
          if (nonHost === -1) nonHost = i;
          break;
        case 35:
        case 47:
        case 63:
          if (nonHost === -1) nonHost = i;
          hostEnd = i;
          break;
        case 64:
          atSign = i;
          nonHost = -1;
          break;
      }
      if (hostEnd !== -1) break;
    }
    start = 0;
    if (atSign !== -1) {
      this.auth = decodeURIComponent(rest.slice(0, atSign));
      start = atSign + 1;
    }
    if (nonHost === -1) {
      this.host = rest.slice(start);
      rest = "";
    } else {
      this.host = rest.slice(start, nonHost);
      rest = rest.slice(nonHost);
    }
    this.parseHost();
    if (typeof this.hostname !== "string") this.hostname = "";
    const hostname = this.hostname;
    const ipv6Hostname = isIpv6Hostname(hostname);
    if (!ipv6Hostname) rest = getHostname(this, rest, hostname);
    if (this.hostname.length > hostnameMaxLen) this.hostname = "";
    else this.hostname = this.hostname.toLowerCase();
    if (this.hostname !== "") {
      if (ipv6Hostname) {
        if (forbiddenHostCharsIpv6.test(this.hostname)) throw invalidURL(url);
      } else {
        this.hostname = domainToASCII(this.hostname);
        if (this.hostname === "" || forbiddenHostChars.test(this.hostname)) throw invalidURL(url);
      }
    }
    const p = this.port ? ":" + this.port : "";
    const h = this.hostname || "";
    this.host = h + p;
    if (ipv6Hostname) {
      this.hostname = this.hostname.slice(1, -1);
      if (rest[0] !== "/") rest = "/" + rest;
    }
  }

  if (!unsafeProtocol.has(lowerProto)) rest = autoEscapeStr(rest);

  let questionIdx = -1;
  let hashIdx = -1;
  for (let i = 0; i < rest.length; ++i) {
    const code = rest.charCodeAt(i);
    if (code === 35) {
      this.hash = rest.slice(i);
      hashIdx = i;
      break;
    } else if (code === 63 && questionIdx === -1) {
      questionIdx = i;
    }
  }
  if (questionIdx !== -1) {
    if (hashIdx === -1) {
      this.search = rest.slice(questionIdx);
      this.query = rest.slice(questionIdx + 1);
    } else {
      this.search = rest.slice(questionIdx, hashIdx);
      this.query = rest.slice(questionIdx + 1, hashIdx);
    }
    if (parseQueryString) this.query = qs.parse(this.query);
  } else if (parseQueryString) {
    this.search = null;
    this.query = { __proto__: null };
  }

  const useQuestionIdx = questionIdx !== -1 && (hashIdx === -1 || questionIdx < hashIdx);
  const firstIdx = useQuestionIdx ? questionIdx : hashIdx;
  if (firstIdx === -1) {
    if (rest.length > 0) this.pathname = rest;
  } else if (firstIdx > 0) {
    this.pathname = rest.slice(0, firstIdx);
  }
  if (slashedProtocol.has(lowerProto) && this.hostname && !this.pathname) this.pathname = "/";
  if (this.pathname || this.search) this.path = (this.pathname || "") + (this.search || "");
  this.href = this.format();
  return this;
};

(Url as any).prototype.parseHost = function (this: any) {
  let host = this.host;
  let port: any = portPattern.exec(host);
  if (port) {
    port = port[0];
    if (port !== ":") this.port = port.slice(1);
    host = host.slice(0, host.length - port.length);
  }
  if (host) this.hostname = host;
};

export function parse(url: any, parseQueryString?: any, slashesDenoteHost?: any): any {
  if (url instanceof (Url as any)) return url;
  const u = new (Url as any)();
  u.parse(url, parseQueryString, slashesDenoteHost);
  return u;
}

const noEscapeAuth = /[A-Za-z0-9!'()*\-._~:]/;
function encodeAuth(s: string): string {
  let out = "";
  for (const ch of s) out += noEscapeAuth.test(ch) ? ch : encodeURIComponent(ch);
  return out;
}

function isURL(self: any): boolean {
  return Boolean(self?.href && self.protocol && self.auth === undefined && self.path === undefined);
}

(Url as any).prototype.format = function (this: any) {
  let auth = this.auth || "";
  if (auth) auth = encodeAuth(auth) + "@";
  let protocol = this.protocol || "";
  let pathname = this.pathname || "";
  let hash = this.hash || "";
  let host = "";
  let query = "";
  if (this.host) {
    host = auth + this.host;
  } else if (this.hostname) {
    host = auth + (this.hostname.includes(":") && !isIpv6Hostname(this.hostname) ? "[" + this.hostname + "]" : this.hostname);
    if (this.port) host += ":" + this.port;
  }
  if (this.query !== null && typeof this.query === "object") query = qs.stringify(this.query);
  let search = this.search || (query && "?" + query) || "";
  if (protocol && protocol.charCodeAt(protocol.length - 1) !== 58) protocol += ":";
  pathname = pathname.replace(/[#?]/g, (c: string) => (c === "#" ? "%23" : "%3F"));
  if (this.slashes || slashedProtocol.has(protocol)) {
    if (this.slashes || host) {
      if (pathname && pathname.charCodeAt(0) !== 47) pathname = "/" + pathname;
      host = "//" + host;
    } else if (protocol.length >= 4 && protocol.startsWith("file")) {
      host = "//";
    }
  }
  search = search.replace(/#/g, "%23");
  if (hash && hash.charCodeAt(0) !== 35) hash = "#" + hash;
  if (search && search.charCodeAt(0) !== 63) search = "?" + search;
  return protocol + host + pathname + search + hash;
};

export function format(obj: any, options?: any): string {
  if (typeof obj === "string") obj = parse(obj);
  else if (typeof obj !== "object" || obj === null) throw argType("urlObject", "one of type object or string", obj);
  else if (isURL(obj)) {
    let fragment = true, unicode = false, search = true, auth = true;
    if (options) {
      validateObject(options, "options");
      if (options.fragment != null) fragment = Boolean(options.fragment);
      if (options.unicode != null) unicode = Boolean(options.unicode);
      if (options.search != null) search = Boolean(options.search);
      if (options.auth != null) auth = Boolean(options.auth);
    }
    const u = new g.URL(obj.href);
    if (!fragment) u.hash = "";
    if (!search) u.search = "";
    if (!auth) {
      u.username = "";
      u.password = "";
    }
    let h = u.href;
    if (unicode && u.hostname) h = h.replace(u.hostname, domainToUnicode(u.hostname));
    return h;
  }
  return (Url as any).prototype.format.call(obj);
}

export function resolve(source: any, relative: any): string {
  return parse(source, false, true).resolve(relative);
}

(Url as any).prototype.resolve = function (this: any, relative: any) {
  return this.resolveObject(parse(relative, false, true)).format();
};

export function resolveObject(source: any, relative: any): any {
  if (!source) return relative;
  return parse(source, false, true).resolveObject(relative);
}

(Url as any).prototype.resolveObject = function (this: any, relative: any) {
  if (typeof relative === "string") {
    const rel = new (Url as any)();
    rel.parse(relative, false, true);
    relative = rel;
  }
  const result: any = new (Url as any)();
  for (const tkey of Object.keys(this)) result[tkey] = this[tkey];
  result.hash = relative.hash;
  if (relative.href === "") {
    result.href = result.format();
    return result;
  }
  if (relative.slashes && !relative.protocol) {
    for (const rkey of Object.keys(relative)) if (rkey !== "protocol") result[rkey] = relative[rkey];
    if (slashedProtocol.has(result.protocol) && result.hostname && !result.pathname) result.path = result.pathname = "/";
    result.href = result.format();
    return result;
  }
  if (relative.protocol && relative.protocol !== result.protocol) {
    if (!slashedProtocol.has(relative.protocol)) {
      for (const k of Object.keys(relative)) result[k] = relative[k];
      result.href = result.format();
      return result;
    }
    result.protocol = relative.protocol;
    if (!relative.host && !/^file:?$/.test(relative.protocol) && !hostlessProtocol.has(relative.protocol)) {
      const relPath = (relative.pathname || "").split("/");
      while (relPath.length && !(relative.host = relPath.shift()));
      if (!relative.host) relative.host = "";
      if (!relative.hostname) relative.hostname = "";
      if (relPath[0] !== "") relPath.unshift("");
      if (relPath.length < 2) relPath.unshift("");
      result.pathname = relPath.join("/");
    } else {
      result.pathname = relative.pathname;
    }
    result.search = relative.search;
    result.query = relative.query;
    result.host = relative.host || "";
    result.auth = relative.auth;
    result.hostname = relative.hostname || relative.host;
    result.port = relative.port;
    if (result.pathname || result.search) result.path = (result.pathname || "") + (result.search || "");
    result.slashes = result.slashes || relative.slashes;
    result.href = result.format();
    return result;
  }
  const isSourceAbs = result.pathname && result.pathname.charAt(0) === "/";
  const isRelAbs = relative.host || (relative.pathname && relative.pathname.charAt(0) === "/");
  let mustEndAbs: any = isRelAbs || isSourceAbs || (result.host && relative.pathname);
  const removeAllDots = mustEndAbs;
  let srcPath: any[] = (result.pathname && result.pathname.split("/")) || [];
  const relPath: any[] = (relative.pathname && relative.pathname.split("/")) || [];
  const noLeadingSlashes = result.protocol && !slashedProtocol.has(result.protocol);
  if (noLeadingSlashes) {
    result.hostname = "";
    result.port = null;
    if (result.host) {
      if (srcPath[0] === "") srcPath[0] = result.host;
      else srcPath.unshift(result.host);
    }
    result.host = "";
    if (relative.protocol) {
      relative.hostname = null;
      relative.port = null;
      if (relative.host) {
        if (relPath[0] === "") relPath[0] = relative.host;
        else relPath.unshift(relative.host);
      }
      relative.host = null;
    }
    mustEndAbs = mustEndAbs && (relPath[0] === "" || srcPath[0] === "");
  }
  if (isRelAbs) {
    if (relative.host || relative.host === "") {
      if (result.host !== relative.host) result.auth = null;
      result.host = relative.host;
      result.port = relative.port;
    }
    if (relative.hostname || relative.hostname === "") {
      if (result.hostname !== relative.hostname) result.auth = null;
      result.hostname = relative.hostname;
    }
    result.search = relative.search;
    result.query = relative.query;
    srcPath = relPath;
  } else if (relPath.length) {
    if (!srcPath) srcPath = [];
    srcPath.pop();
    srcPath = srcPath.concat(relPath);
    result.search = relative.search;
    result.query = relative.query;
  } else if (relative.search !== null && relative.search !== undefined) {
    if (noLeadingSlashes) {
      result.hostname = result.host = srcPath.shift();
      const authInHost = result.host && result.host.indexOf("@") > 0 ? result.host.split("@") : false;
      if (authInHost) {
        result.auth = authInHost.shift();
        result.host = result.hostname = authInHost.shift();
      }
    }
    result.search = relative.search;
    result.query = relative.query;
    if (result.pathname !== null || result.search !== null) result.path = (result.pathname ? result.pathname : "") + (result.search ? result.search : "");
    result.href = result.format();
    return result;
  }
  if (!srcPath.length) {
    result.pathname = null;
    result.path = result.search ? "/" + result.search : null;
    result.href = result.format();
    return result;
  }
  let last = srcPath.slice(-1)[0];
  const hasTrailingSlash = ((result.host || relative.host || srcPath.length > 1) && (last === "." || last === "..")) || last === "";
  let up = 0;
  for (let i = srcPath.length - 1; i >= 0; i--) {
    last = srcPath[i];
    if (last === ".") srcPath.splice(i, 1);
    else if (last === "..") {
      srcPath.splice(i, 1);
      up++;
    } else if (up) {
      srcPath.splice(i, 1);
      up--;
    }
  }
  if (!mustEndAbs && !removeAllDots) while (up--) srcPath.unshift("..");
  if (mustEndAbs && srcPath[0] !== "" && (!srcPath[0] || srcPath[0].charAt(0) !== "/")) srcPath.unshift("");
  if (hasTrailingSlash && srcPath.join("/").slice(-1) !== "/") srcPath.push("");
  const isAbsolute = srcPath[0] === "" || (srcPath[0] && srcPath[0].charAt(0) === "/");
  if (noLeadingSlashes) {
    result.hostname = result.host = isAbsolute ? "" : srcPath.length ? srcPath.shift() : "";
    const authInHost = result.host && result.host.indexOf("@") > 0 ? result.host.split("@") : false;
    if (authInHost) {
      result.auth = authInHost.shift();
      result.host = result.hostname = authInHost.shift();
    }
  }
  mustEndAbs = mustEndAbs || (result.host && srcPath.length);
  if (mustEndAbs && !isAbsolute) srcPath.unshift("");
  if (!srcPath.length) {
    result.pathname = null;
    result.path = null;
  } else {
    result.pathname = srcPath.join("/");
  }
  if (result.pathname !== null || result.search !== null) result.path = (result.pathname ? result.pathname : "") + (result.search ? result.search : "");
  result.auth = relative.auth || result.auth;
  result.slashes = result.slashes || relative.slashes;
  result.href = result.format();
  return result;
};

function fileURLOf(url: any): any {
  let u = url;
  if (typeof u === "string") u = new g.URL(u);
  else if (!isURL(u)) throw argType("path", "of type string or an instance of URL", url);
  if (u.protocol !== "file:") throw nodeError(TypeError, "ERR_INVALID_URL_SCHEME", "The URL must be of scheme file");
  return u;
}

function encodedSlash(pathname: string, bs: boolean): boolean {
  for (let n = 0; n < pathname.length; n++) {
    if (pathname[n] === "%") {
      const third = (pathname.codePointAt(n + 2) ?? 0) | 0x20;
      if ((pathname[n + 1] === "2" && third === 102) || (bs && pathname[n + 1] === "5" && third === 99)) return true;
    }
  }
  return false;
}

function badHost(): any {
  return nodeError(TypeError, "ERR_INVALID_FILE_URL_HOST", 'File URL host must be "localhost" or empty on linux');
}
function badPath(why: string): any {
  return nodeError(TypeError, "ERR_INVALID_FILE_URL_PATH", "File URL path " + why);
}

export function fileURLToPath(url: any, options?: any): string {
  const u = fileURLOf(url);
  const windows = options?.windows ?? false;
  if (!windows) {
    if (u.hostname !== "") throw badHost();
    if (encodedSlash(u.pathname, false)) throw badPath("must not include encoded / characters");
    return decodeURIComponent(u.pathname);
  }
  let pathname = u.pathname;
  if (encodedSlash(pathname, true)) throw badPath("must not include encoded \\ or / characters");
  pathname = decodeURIComponent(pathname.replace(/\//g, "\\"));
  if (u.hostname !== "") return "\\\\" + domainToUnicode(u.hostname) + pathname;
  const letter = (pathname.codePointAt(1) ?? 0) | 0x20;
  if (letter < 97 || letter > 122 || pathname.charAt(2) !== ":") throw badPath("must be absolute");
  return pathname.slice(1);
}

function percentBytes(s: string): any {
  const bytes: number[] = [];
  const enc = new TextEncoder();
  for (let i = 0; i < s.length; ) {
    if (s[i] === "%" && /^[0-9a-fA-F]{2}$/.test(s.slice(i + 1, i + 3))) {
      bytes.push(parseInt(s.slice(i + 1, i + 3), 16));
      i += 3;
    } else {
      const ch = String.fromCodePoint(s.codePointAt(i)!);
      for (const b of enc.encode(ch)) bytes.push(b);
      i += ch.length;
    }
  }
  return Buffer.from(bytes);
}

export function fileURLToPathBuffer(url: any, options?: any): any {
  const u = fileURLOf(url);
  const windows = options?.windows ?? false;
  if (!windows) {
    if (u.hostname !== "") throw badHost();
    if (encodedSlash(u.pathname, false)) throw badPath("must not include encoded / characters");
    return percentBytes(u.pathname);
  }
  let pathname = u.pathname;
  if (encodedSlash(pathname, true)) throw badPath("must not include encoded \\ or / characters");
  pathname = pathname.replace(/\//g, "\\");
  if (u.hostname !== "") return Buffer.concat([Buffer.from("\\\\" + domainToUnicode(u.hostname)), percentBytes(pathname)]);
  const letter = (pathname.codePointAt(1) ?? 0) | 0x20;
  if (letter < 97 || letter > 122 || pathname.charAt(2) !== ":") throw badPath("must be absolute");
  return percentBytes(pathname.slice(1));
}

function encodePathChars(p: string, windows: boolean): string {
  let s = p.replace(/%/g, "%25");
  if (!windows) s = s.replace(/\\/g, "%5C");
  return s.replace(/\n/g, "%0A").replace(/\r/g, "%0D").replace(/\t/g, "%09").replace(/\?/g, "%3F").replace(/#/g, "%23");
}

export function pathToFileURL(filepath: any, options?: any): any {
  validateString(filepath, "path");
  const windows = options?.windows ?? false;
  if (windows && filepath.startsWith("\\\\")) {
    const outURL = new g.URL("file://");
    const hostnameEndIndex = filepath.indexOf("\\", 2);
    if (hostnameEndIndex === -1) throw nodeError(TypeError, "ERR_INVALID_ARG_VALUE", "The argument 'path' must be a UNC path with a share. Received '" + filepath + "'");
    if (hostnameEndIndex === 2) throw nodeError(TypeError, "ERR_INVALID_ARG_VALUE", "The argument 'path' must be a UNC path with a hostname. Received '" + filepath + "'");
    outURL.hostname = filepath.slice(2, hostnameEndIndex);
    outURL.pathname = encodePathChars(filepath.slice(hostnameEndIndex).replace(/\\/g, "/"), true);
    return outURL;
  }
  let resolved = windows ? path.win32.resolve(filepath) : path.posix.resolve(filepath);
  const last = filepath.charCodeAt(filepath.length - 1);
  if ((last === 47 || (windows && last === 92)) && resolved[resolved.length - 1] !== (windows ? "\\" : "/")) resolved += "/";
  const u = new g.URL("file://");
  u.pathname = encodePathChars(windows ? resolved.replace(/\\/g, "/") : resolved, windows);
  return u;
}

export function urlToHttpOptions(url: any): any {
  const { hostname, pathname, port, username, password, search } = url;
  const options: any = {
    __proto__: null,
    ...url,
    protocol: url.protocol,
    hostname: hostname && hostname[0] === "[" ? hostname.slice(1, -1) : hostname,
    hash: url.hash,
    search,
    pathname,
    path: (pathname || "") + (search || ""),
    href: url.href,
  };
  if (port !== "") options.port = Number(port);
  if (username || password) options.auth = decodeURIComponent(username) + ":" + decodeURIComponent(password);
  return options;
}

function punycodeDecode(input: string): string | null {
  const base = 36, tMin = 1, tMax = 26, skew = 38, damp = 700;
  const out: number[] = [];
  let b = input.lastIndexOf("-");
  if (b < 0) b = 0;
  for (let j = 0; j < b; j++) {
    if (input.charCodeAt(j) >= 0x80) return null;
    out.push(input.charCodeAt(j));
  }
  let n = 128, i = 0, bias = 72;
  for (let idx = b > 0 ? b + 1 : 0; idx < input.length; ) {
    const oldi = i;
    for (let w = 1, k = base; ; k += base) {
      if (idx >= input.length) return null;
      const c = input.charCodeAt(idx++);
      const digit = c - 48 < 10 ? c - 22 : c - 65 < 26 ? c - 65 : c - 97 < 26 ? c - 97 : base;
      if (digit >= base) return null;
      i += digit * w;
      const t = k <= bias ? tMin : k >= bias + tMax ? tMax : k - bias;
      if (digit < t) break;
      w *= base - t;
    }
    const len = out.length + 1;
    let delta = Math.floor((i - oldi) / (oldi === 0 ? damp : 2));
    delta += Math.floor(delta / len);
    let k = 0;
    while (delta > ((base - tMin) * tMax) / 2) {
      delta = Math.floor(delta / (base - tMin));
      k += base;
    }
    bias = Math.floor(k + ((base - tMin + 1) * delta) / (delta + skew));
    n += Math.floor(i / len);
    i %= len;
    if (n > 0x10ffff) return null;
    out.splice(i++, 0, n);
  }
  return String.fromCodePoint(...out);
}

export function domainToASCII(domain: any): string {
  if (arguments.length < 1) throw nodeError(TypeError, "ERR_MISSING_ARGS", 'The "domain" argument must be specified');
  domain = `${domain}`;
  if (domain === "") return "";
  try {
    const u = new g.URL("ws://x");
    u.hostname = domain;
    if (u.hostname === "x" && domain.toLowerCase() !== "x") return "";
    return u.hostname;
  } catch {
    return "";
  }
}

export function domainToUnicode(domain: any): string {
  if (arguments.length < 1) throw nodeError(TypeError, "ERR_MISSING_ARGS", 'The "domain" argument must be specified');
  domain = `${domain}`;
  if (domain === "") return "";
  // the conversion's buffer is half of Bun's synthetic allocation limit in code units
  if (domain.length > getSyntheticLimit() / 2 && (/[^\x00-\x7f]/.test(domain) || /(^|\.)xn--/i.test(domain))) throw new RangeError("Out of memory");
  const ascii = domainToASCII(domain);
  if (ascii === "") return "";
  return ascii
    .split(".")
    .map((l: string) => (l.startsWith("xn--") ? punycodeDecode(l.slice(4)) ?? l : l))
    .join(".");
}

export default {
  URL, URLSearchParams, Url, parse, format, resolve, resolveObject, fileURLToPath, fileURLToPathBuffer, pathToFileURL, urlToHttpOptions,
  domainToASCII, domainToUnicode,
};
