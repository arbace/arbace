// node:http (doc/js/SPEC.md §17.2's JS10.13) as Node's documentation states it (http.md) and HTTP/1.1 as RFC 9112 frames it,
// over node:net's sockets (loopback alone, the sandbox's): the Server (createServer, the request and connection events,
// keep-alive with requests answered in order, Content-Length and chunked bodies both ways, Expect: 100-continue, upgrade and
// connect handed over with the socket, clientError with the 400 answer, close, closeAllConnections, closeIdleConnections),
// IncomingMessage, ServerResponse (writeHead, the header methods, implicit framing: Content-Length when end is the first
// write, else chunked, HEAD, 204 and 304 without a body, Date, Connection and Keep-Alive after the program's headers as Node
// writes them), ClientRequest (request and get from a URL or options, the response event, the Agent's keep-alive sockets
// unref'd while idle), Agent and globalAgent, METHODS, STATUS_CODES, maxHeaderSize, validateHeaderName and
// validateHeaderValue. Arbace's own, from the documentation and the RFC.
import EventEmitter from "node:events";
import { Buffer } from "node:buffer";
import { Readable, Writable } from "node:stream";
import net from "node:net";
import nn from "arbace:native/nodenet";
import { argType, nodeError, nextTick } from "arbace:layer/internal/errors";

export const METHODS = [
  "ACL", "BIND", "CHECKOUT", "CONNECT", "COPY", "DELETE", "GET", "HEAD", "LINK", "LOCK", "M-SEARCH", "MERGE", "MKACTIVITY",
  "MKCALENDAR", "MKCOL", "MOVE", "NOTIFY", "OPTIONS", "PATCH", "POST", "PROPFIND", "PROPPATCH", "PURGE", "PUT", "QUERY",
  "REBIND", "REPORT", "SEARCH", "SOURCE", "SUBSCRIBE", "TRACE", "UNBIND", "UNLINK", "UNLOCK", "UNSUBSCRIBE",
];

export const STATUS_CODES: Record<number, string> = {
  100: "Continue", 101: "Switching Protocols", 102: "Processing", 103: "Early Hints",
  200: "OK", 201: "Created", 202: "Accepted", 203: "Non-Authoritative Information", 204: "No Content", 205: "Reset Content",
  206: "Partial Content", 207: "Multi-Status", 208: "Already Reported", 226: "IM Used",
  300: "Multiple Choices", 301: "Moved Permanently", 302: "Found", 303: "See Other", 304: "Not Modified", 305: "Use Proxy",
  307: "Temporary Redirect", 308: "Permanent Redirect",
  400: "Bad Request", 401: "Unauthorized", 402: "Payment Required", 403: "Forbidden", 404: "Not Found",
  405: "Method Not Allowed", 406: "Not Acceptable", 407: "Proxy Authentication Required", 408: "Request Timeout",
  409: "Conflict", 410: "Gone", 411: "Length Required", 412: "Precondition Failed", 413: "Payload Too Large",
  414: "URI Too Long", 415: "Unsupported Media Type", 416: "Range Not Satisfiable", 417: "Expectation Failed",
  418: "I'm a Teapot", 421: "Misdirected Request", 422: "Unprocessable Entity", 423: "Locked", 424: "Failed Dependency",
  425: "Too Early", 426: "Upgrade Required", 428: "Precondition Required", 429: "Too Many Requests",
  431: "Request Header Fields Too Large", 451: "Unavailable For Legal Reasons",
  500: "Internal Server Error", 501: "Not Implemented", 502: "Bad Gateway", 503: "Service Unavailable",
  504: "Gateway Timeout", 505: "HTTP Version Not Supported", 506: "Variant Also Negotiates", 507: "Insufficient Storage",
  508: "Loop Detected", 509: "Bandwidth Limit Exceeded", 510: "Not Extended", 511: "Network Authentication Required",
};

export const maxHeaderSize = 16384;

const tokenRe = /^[!#$%&'*+\-.^_`|~0-9A-Za-z]+$/;
const badValueRe = /[^\t\x20-\x7e\x80-\xff]/;

export function validateHeaderName(name: any, label = "Header name"): void {
  if (typeof name !== "string" || !name || !tokenRe.test(name)) {
    const e = new TypeError(`${label} must be a valid HTTP token ["${name}"]`);
    (e as any).code = "ERR_INVALID_HTTP_TOKEN";
    throw e;
  }
}

export function validateHeaderValue(name: string, value: any): void {
  if (value === undefined) {
    const e = new TypeError(`Invalid value "${value}" for header "${name}"`);
    (e as any).code = "ERR_HTTP_INVALID_HEADER_VALUE";
    throw e;
  }
  const vs = Array.isArray(value) ? value : [value];
  for (const v of vs) {
    if (badValueRe.test(String(v))) {
      const e = new TypeError(`Invalid character in header content ["${name}"]`);
      (e as any).code = "ERR_INVALID_CHAR";
      throw e;
    }
  }
}

function headersSent(): any {
  return nodeError(Error, "ERR_HTTP_HEADERS_SENT", "Cannot set headers after they are sent to the client");
}

// the headers a message keeps once (Node's: the first wins), set-cookie an array, cookie joined by "; ", the rest by ", "
const single = new Set([
  "age", "authorization", "content-length", "content-type", "etag", "expires", "from", "host", "if-modified-since",
  "if-unmodified-since", "last-modified", "location", "max-forwards", "proxy-authorization", "referer", "retry-after",
  "server", "user-agent",
]);

function addHeader(headers: any, name: string, value: string): void {
  const k = name.toLowerCase();
  if (k === "set-cookie") {
    (headers[k] ??= []).push(value);
  } else if (!(k in headers)) {
    headers[k] = value;
  } else if (!single.has(k)) {
    headers[k] += (k === "cookie" ? "; " : ", ") + value;
  }
}

// ---- the parser: a message's head and body from the bytes of a connection ----

const CRLF2 = Buffer.from("\r\n\r\n");

class Parsed {
  method = "";
  url = "";
  status = 0;
  reason = "";
  major = 1;
  minor = 1;
  raw: string[] = [];
  headers: any = {};
}

function parseHead(text: string, response: boolean): Parsed | string {
  const lines = text.split("\r\n");
  const first = lines[0];
  const p = new Parsed();
  if (response) {
    const m = /^HTTP\/(\d)\.(\d) (\d{3})(?: (.*))?$/.exec(first);
    if (!m) return "Parse Error: Invalid status line";
    p.major = +m[1];
    p.minor = +m[2];
    p.status = +m[3];
    p.reason = m[4] ?? "";
  } else {
    const m = /^([!#$%&'*+\-.^_`|~0-9A-Za-z]+) (\S+) HTTP\/(\d)\.(\d)$/.exec(first);
    if (!m) return "Parse Error: Invalid request line";
    p.method = m[1];
    p.url = m[2];
    p.major = +m[3];
    p.minor = +m[4];
  }
  for (let i = 1; i < lines.length; i++) {
    const l = lines[i];
    if (l === "") continue;
    if (l[0] === " " || l[0] === "\t") return "Parse Error: Invalid header value char";
    const c = l.indexOf(":");
    if (c <= 0) return "Parse Error: Invalid header token";
    const name = l.slice(0, c);
    if (!tokenRe.test(name)) return "Parse Error: Invalid header token";
    const value = l.slice(c + 1).replace(/^[ \t]+|[ \t]+$/g, "");
    if (/[\r\n\0]/.test(value)) return "Parse Error: Invalid header value char";
    p.raw.push(name, value);
    addHeader(p.headers, name, value);
  }
  return p;
}

// lengthValue: the one reading of a Content-Length's value, a request's and a response's: 1 to 18 ASCII digits and nothing else
// (no sign, hex, blank, separator or list), a length a number holds exactly; -1 for anything else (http/reqframe.go's
// lengthValue, with the bound the number's own)
function lengthValue(v: string): number {
  const n = /^[0-9]{1,18}$/.test(v) ? Number(v) : -1;
  return Number.isSafeInteger(n) ? n : -1;
}

// framing of a parsed message's body: ["length", n], ["chunked"], ["close"] (a response's to the end), or an error's text
function framing(p: Parsed, response: boolean, noBody: boolean): any[] | string {
  if (noBody) return ["length", 0];
  if (!response) return requestFraming(p);
  const te = p.headers["transfer-encoding"];
  const cls: string[] = [];
  for (let i = 0; i < p.raw.length; i += 2) if (p.raw[i].toLowerCase() === "content-length") cls.push(p.raw[i + 1]);
  if (te !== undefined) {
    if (cls.length) return "Parse Error: Transfer-Encoding can't be present with Content-Length";
    const codings = String(te).toLowerCase().split(",").map(s => s.replace(/^[ \t]+|[ \t]+$/g, ""));
    if (codings[codings.length - 1] === "chunked") return ["chunked"];
    if (!response) return "Parse Error: Request has invalid `Transfer-Encoding`";
    return ["close"];
  }
  if (cls.length) {
    if (cls.some(v => v !== cls[0])) return "Parse Error: Duplicate Content-Length";
    const n = lengthValue(cls[0]);
    if (n < 0) return "Parse Error: Invalid character in Content-Length";
    return ["length", n];
  }
  return response ? ["close"] : ["length", 0];
}

// requestFraming: a request's body framing as Bun's node:http decides it (llhttp's verdicts, JS11.4 QD): Content-Length's fields
// the same bytes, the first not empty, digits alone; Transfer-Encoding's codings the non-empty items of every field's list, in
// order, chunked only when "chunked" is the last and nothing follows it (a coding after it, in its field or a later one, an empty
// later field too: llhttp's te_chunked_last, "Invalid `Transfer-Encoding` header value"); a coding list before chunked taken
// (llhttp does not refuse an unimplemented coding); fields of the name whose values are all empty or whitespace are as absent
// unless one follows Content-Length (llhttp refuses that field by its name); Transfer-Encoding beside Content-Length refused
function requestFraming(p: Parsed): any[] | string {
  let cl: string | null = null;
  let has = false, chunked = false, invalid = false, nonEmpty = false, afterCL = false;
  for (let i = 0; i < p.raw.length; i += 2) {
    const name = p.raw[i].toLowerCase(), v = p.raw[i + 1];
    if (name === "content-length") {
      if (cl === null) {
        if (v === "") return "Parse Error: Invalid character in Content-Length";
        cl = v;
      } else if (v !== cl) return "Parse Error: Duplicate Content-Length";
      continue;
    }
    if (name !== "transfer-encoding") continue;
    if (cl !== null) afterCL = true;
    has = true;
    if (chunked) invalid = true;
    if (/[^ \t]/.test(v)) nonEmpty = true;
    for (const item of v.split(",")) {
      const t = item.replace(/^[ \t]+|[ \t]+$/g, "");
      if (t === "") continue;
      if (chunked) invalid = true;
      chunked = t.toLowerCase() === "chunked";
    }
  }
  if (has && !nonEmpty && !afterCL) has = false;
  if (has) {
    if (cl !== null) return "Parse Error: Transfer-Encoding can't be present with Content-Length";
    if (invalid) return "Parse Error: Invalid `Transfer-Encoding` header value";
    if (!chunked) return "Parse Error: Request has invalid `Transfer-Encoding`";
    return ["chunked"];
  }
  if (cl !== null) {
    const n = lengthValue(cl);
    if (n < 0) return "Parse Error: Invalid character in Content-Length";
    return ["length", n];
  }
  return ["length", 0];
}

// MAX_CHUNK_EXT: the bytes of extensions one chunk's line may carry (node's kMaxChunkExtensionsSize), else 413
const MAX_CHUNK_EXT = 16384;
const CHUNK_EXT_OVERFLOW = "Parse Error: Chunk extensions overflow", TRAILER_OVERFLOW = "Header overflow";

// BodyReader takes a body's bytes by its framing: feed(buf) -> [consumed, done], the data passed to push
class BodyReader {
  trailerBytes = 0;
  kind: string;
  left: number;
  state = "size";
  trailers: string[] = [];
  push: (b: Buffer) => void;
  constructor(f: any[], push: (b: Buffer) => void) {
    this.kind = f[0];
    this.left = f[0] === "length" ? f[1] : 0;
    this.push = push;
  }
  // feed: the bytes taken from buf and whether the body is complete; a string is a parse error
  feed(buf: Buffer): [number, boolean] | string {
    if (this.kind === "length") {
      const n = Math.min(this.left, buf.length);
      if (n > 0) this.push(buf.subarray(0, n));
      this.left -= n;
      return [n, this.left === 0];
    }
    if (this.kind === "close") {
      if (buf.length) this.push(buf);
      return [buf.length, false];
    }
    let off = 0;
    for (;;) {
      if (this.state === "size") {
        const e = buf.indexOf("\r\n", off);
        const end = e < 0 ? buf.length : e, semi = buf.subarray(off, end).indexOf(59);
        if (semi >= 0 && end - off - semi > MAX_CHUNK_EXT) return CHUNK_EXT_OVERFLOW;
        if ((semi < 0 ? end - off : semi) > 1024) return "Parse Error: Invalid character in chunk size";
        if (e < 0) return [off, false];
        const line = buf.toString("latin1", off, e);
        const m = /^([0-9A-Fa-f]+)[ \t]*(;.*)?$/.exec(line);
        if (!m) return "Parse Error: Invalid character in chunk size";
        this.left = parseInt(m[1], 16);
        if (!Number.isSafeInteger(this.left)) return "Parse Error: Chunk size overflow";
        off = e + 2;
        this.state = this.left === 0 ? "trailers" : "data";
      } else if (this.state === "data") {
        const n = Math.min(this.left, buf.length - off);
        if (n > 0) this.push(buf.subarray(off, off + n));
        off += n;
        this.left -= n;
        if (this.left > 0) return [off, false];
        this.state = "crlf";
      } else if (this.state === "crlf") {
        if (buf.length - off < 2) return [off, false];
        if (buf[off] !== 13 || buf[off + 1] !== 10) return "Parse Error: Expected CRLF after chunk";
        off += 2;
        this.state = "size";
      } else {
        const e = buf.indexOf("\r\n", off);
        // the trailer section is held to the header section's size
        if (this.trailerBytes + (e < 0 ? buf.length : e) - off > maxHeaderSize) return TRAILER_OVERFLOW;
        if (e < 0) return [off, false];
        const line = buf.toString("latin1", off, e);
        this.trailerBytes += e + 2 - off;
        off = e + 2;
        if (line === "") return [off, true];
        this.trailers.push(line);
      }
    }
  }
}

function trailersOf(lines: string[], into: any, raw: string[]): void {
  for (const l of lines) {
    const c = l.indexOf(":");
    if (c <= 0) continue;
    const name = l.slice(0, c), value = l.slice(c + 1).trim();
    raw.push(name, value);
    addHeader(into, name, value);
  }
}

// ---- IncomingMessage ----

export function IncomingMessage(this: any, socket?: any): any {
  if (!(this instanceof IncomingMessage)) return new (IncomingMessage as any)(socket);
  (Readable as any).call(this, {});
  this.socket = socket ?? null;
  this.httpVersionMajor = 1;
  this.httpVersionMinor = 1;
  this.httpVersion = "1.1";
  this.complete = false;
  this.rawHeaders = [];
  this.rawTrailers = [];
  this.headers = {};
  this.trailers = {};
  this.method = null;
  this.url = "";
  this.statusCode = null;
  this.statusMessage = null;
  this.aborted = false;
  this._consuming = false;
}
Object.setPrototypeOf(IncomingMessage.prototype, (Readable as any).prototype);
Object.setPrototypeOf(IncomingMessage, Readable);
IncomingMessage.prototype._read = function (this: any) {
  const s = this.socket;
  if (s && s.isPaused && s.isPaused() && !this._upgraded) s.resume();
};
Object.defineProperty(IncomingMessage.prototype, "connection", { get(this: any) { return this.socket; }, configurable: true });
Object.defineProperty(IncomingMessage.prototype, "headersDistinct", {
  get(this: any) {
    const o: any = {};
    for (let i = 0; i < this.rawHeaders.length; i += 2) (o[this.rawHeaders[i].toLowerCase()] ??= []).push(this.rawHeaders[i + 1]);
    return o;
  },
  configurable: true,
});
IncomingMessage.prototype.setTimeout = function (this: any, ms: number, cb?: any) {
  if (this.socket) this.socket.setTimeout(ms, cb);
  return this;
};
IncomingMessage.prototype._destroy = function (this: any, err: any, cb: any) {
  if (!this.readableEnded || !this.complete) {
    this.aborted = true;
    if (this.socket && !this._upgraded && !this.complete) this.socket.destroy();
  }
  cb(err);
};
// destroyAborted: an IncomingMessage destroyed as aborted (ECONNRESET), its error emitted only when it has 'error' listeners
// (Node's IncomingMessage onError, "backward compatible behavior"; node-http-halfclose-midupload.test.ts: an aborted upload is
// no uncaught error)
function destroyAborted(msg: any): void {
  msg.destroy(msg.listenerCount("error") > 0 ? nodeError(Error, "ECONNRESET", "aborted") : undefined);
}

function fill(msg: any, p: Parsed): void {
  msg.httpVersionMajor = p.major;
  msg.httpVersionMinor = p.minor;
  msg.httpVersion = p.major + "." + p.minor;
  msg.rawHeaders = p.raw;
  msg.headers = p.headers;
}

// ---- OutgoingMessage: the header store and the body's framing, shared by ServerResponse and ClientRequest ----

export function OutgoingMessage(this: any): any {
  (Writable as any).call(this, { decodeStrings: false, autoDestroy: false, emitClose: false });
  this._hdrs = new Map<string, [string, any]>();
  this.headersSent = false;
  this.sendDate = false;
  this.chunkedEncoding = false;
  this.useChunkedEncodingByDefault = true;
  this.shouldKeepAlive = true;
  this.finished = false;
  this._hasBody = true;
  this._contentLength = -1;
  this._trailer = "";
  this.socket = null;
  this._headerText = "";
}
Object.setPrototypeOf(OutgoingMessage.prototype, (Writable as any).prototype);
Object.setPrototypeOf(OutgoingMessage, Writable);
const OM = OutgoingMessage.prototype;
Object.defineProperty(OM, "connection", { get(this: any) { return this.socket; }, configurable: true });
OM.setHeader = function (this: any, name: string, value: any) {
  if (this.headersSent) throw headersSent();
  validateHeaderName(name);
  validateHeaderValue(name, value);
  this._hdrs.set(name.toLowerCase(), [name, value]);
  return this;
};
OM.appendHeader = function (this: any, name: string, value: any) {
  if (this.headersSent) throw headersSent();
  validateHeaderName(name);
  validateHeaderValue(name, value);
  const k = name.toLowerCase(), cur = this._hdrs.get(k);
  if (!cur) this._hdrs.set(k, [name, value]);
  else this._hdrs.set(k, [cur[0], [].concat(cur[1], value)]);
  return this;
};
OM.setHeaders = function (this: any, headers: any) {
  const it = headers instanceof Map || (headers && typeof headers.entries === "function" && !(Symbol.iterator in Object(headers)) === false)
    ? headers : Object.entries(headers);
  for (const [k, v] of it) this.setHeader(k, v);
  return this;
};
OM.getHeader = function (this: any, name: string) {
  if (typeof name !== "string") throw argType("name", "of type string", name);
  return this._hdrs.get(name.toLowerCase())?.[1];
};
OM.getHeaders = function (this: any) {
  const o = Object.create(null);
  for (const [k, [, v]] of this._hdrs) o[k] = v;
  return o;
};
OM.getHeaderNames = function (this: any) {
  return [...this._hdrs.keys()];
};
OM.getRawHeaderNames = function (this: any) {
  return [...this._hdrs.values()].map((e: any) => e[0]);
};
OM.hasHeader = function (this: any, name: string) {
  return this._hdrs.has(String(name).toLowerCase());
};
OM.removeHeader = function (this: any, name: string) {
  if (this.headersSent) throw headersSent();
  this._hdrs.delete(String(name).toLowerCase());
};
OM.addTrailers = function (this: any, headers: any) {
  const it = Array.isArray(headers) ? headers : Object.entries(headers);
  for (const [k, v] of it) {
    validateHeaderName(k, "Trailer name");
    validateHeaderValue(k, v);
    this._trailer += k + ": " + v + "\r\n";
  }
};
OM.flushHeaders = function (this: any) {
  if (!this.headersSent) this._send(null, true);
};

// _head(firstLine, extra): the head's text: the program's headers in their order, then the framing the message needs
OM._head = function (this: any, first: string, bodyKnown: Buffer | null, ending: boolean): string {
  let h = first + "\r\n";
  let hasCL = false, hasTE = false, hasConn = false, hasDate = false;
  for (const [k, [name, value]] of this._hdrs) {
    if (k === "content-length") hasCL = true;
    else if (k === "transfer-encoding") hasTE = true;
    else if (k === "connection") {
      hasConn = true;
      if (/\bclose\b/i.test(String(value))) this.shouldKeepAlive = false;
    } else if (k === "date") hasDate = true;
    for (const v of Array.isArray(value) ? value : [value]) h += name + ": " + v + "\r\n";
  }
  if (this.sendDate && !hasDate) h += "Date: " + new Date().toUTCString() + "\r\n";
  if (!hasConn) {
    h += this.shouldKeepAlive ? "Connection: keep-alive\r\n" : "Connection: close\r\n";
    if (this.shouldKeepAlive && this._keepAliveHeader) h += "Keep-Alive: timeout=5\r\n";
  }
  if (hasCL) {
    this._contentLength = +this.getHeader("content-length");
  } else if (hasTE) {
    this.chunkedEncoding = /chunked/i.test(String(this.getHeader("transfer-encoding")));
  } else if (!this._hasBody) {
    if (this._lengthForNoBody && ending && bodyKnown === null) h += "";
  } else if (ending) {
    const n = bodyKnown ? bodyKnown.length : 0;
    if (n > 0 || this.useChunkedEncodingByDefault) h += "Content-Length: " + n + "\r\n";
  } else if (this.useChunkedEncodingByDefault || this._chunkedAnyway) {
    if (this._httpVersionAtLeast11 === false) {
      this.shouldKeepAlive = false;
    } else {
      h += "Transfer-Encoding: chunked\r\n";
      this.chunkedEncoding = true;
    }
  }
  return h + "\r\n";
};

// _send(data, flush, ending): the head (first time) and the data framed
OM._send = function (this: any, data: Buffer | null, flushOnly: boolean, ending = false, cb?: any) {
  let out: Buffer[] = [];
  if (!this.headersSent) {
    this.headersSent = true;
    out.push(Buffer.from(this._head(this._firstLine(), data, ending), "latin1"));
    if (this._onHeaders) this._onHeaders();
  }
  if (!flushOnly && data && data.length && this._hasBody) {
    if (this.chunkedEncoding) out.push(Buffer.from(data.length.toString(16) + "\r\n", "latin1"), data, Buffer.from("\r\n"));
    else out.push(data);
  }
  if (ending && this.chunkedEncoding) out.push(Buffer.from("0\r\n" + this._trailer + "\r\n", "latin1"));
  const b = out.length === 1 ? out[0] : Buffer.concat(out);
  if (this._raw && b.length) return this._raw(b, cb);
  if (cb) nextTick(cb);
  return true;
};

OM._write = function (this: any, chunk: any, encoding: any, cb: any) {
  const b = typeof chunk === "string" ? Buffer.from(chunk, encoding) : Buffer.from(chunk.buffer, chunk.byteOffset, chunk.byteLength);
  this._send(b, false, false, cb);
};
OM._final = function (this: any, cb: any) {
  if (this._endData !== undefined) {
    const d = this._endData;
    this._endData = undefined;
    this._send(d, false, true, cb);
  } else {
    this._send(null, false, true, cb);
  }
};
OM.end = function (this: any, chunk?: any, encoding?: any, cb?: any) {
  if (typeof chunk === "function") { cb = chunk; chunk = undefined; }
  else if (typeof encoding === "function") { cb = encoding; encoding = undefined; }
  if (this.writableEnded) {
    if (cb) nextTick(cb);
    return this;
  }
  // end's callback, once: on the finish, or with the connection's error when it goes before the response is sent
  if (typeof cb === "function") {
    const user = cb;
    let called = false;
    cb = (e?: any) => {
      if (!called) {
        called = true;
        user(e);
      }
    };
    (this._endCbs ??= []).push(cb);
  }
  this.finished = true;
  if (chunk !== undefined && chunk !== null) {
    const b = typeof chunk === "string" ? Buffer.from(chunk, encoding) : Buffer.from(chunk.buffer, chunk.byteOffset, chunk.byteLength);
    if (!this.headersSent && this.writableLength === 0) this._endData = b;
    else (Writable as any).prototype.write.call(this, b);
  }
  (Writable as any).prototype.end.call(this, cb);
  return this;
};

// ---- ServerResponse ----

export function ServerResponse(this: any, req: any, opts?: any): any {
  if (!(this instanceof ServerResponse)) return new (ServerResponse as any)(req, opts);
  (OutgoingMessage as any).call(this);
  this.req = req;
  this.statusCode = 200;
  this.statusMessage = undefined;
  this.sendDate = true;
  this._keepAliveHeader = true;
  this._httpVersionAtLeast11 = !req || req.httpVersionMajor > 1 || req.httpVersionMinor >= 1;
  if (req && (req.method === "HEAD")) this._hasBody = false;
  this.strictContentLength = false;
}
Object.setPrototypeOf(ServerResponse.prototype, OutgoingMessage.prototype);
Object.setPrototypeOf(ServerResponse, OutgoingMessage);
const SR = ServerResponse.prototype;
SR._firstLine = function (this: any) {
  const code = this.statusCode;
  if (code === 204 || code === 304 || (code >= 100 && code < 200)) this._hasBody = false;
  const msg = this.statusMessage ?? STATUS_CODES[code] ?? "unknown";
  return `HTTP/1.1 ${code} ${msg}`;
};
SR.writeHead = function (this: any, code: number, msg?: any, headers?: any) {
  if (this.headersSent) throw headersSent();
  code |= 0;
  if (code < 100 || code > 999) throw nodeError(RangeError, "ERR_HTTP_INVALID_STATUS_CODE", `Invalid status code: ${code}`);
  // Node's: a reason that is no string leaves the headers the third argument's, or takes its place when there is none (obj ??= reason)
  if (typeof msg === "string") this.statusMessage = msg;
  else headers ??= msg;
  this.statusCode = code;
  if (Array.isArray(headers)) {
    if (headers.length && Array.isArray(headers[0])) for (const [k, v] of headers) this.appendHeader(k, v);
    else for (let i = 0; i + 1 < headers.length; i += 2) this.appendHeader(headers[i], headers[i + 1]);
  } else if (headers) {
    for (const k of Object.keys(headers)) if (headers[k] !== undefined) this.setHeader(k, headers[k]);
  }
  return this;
};
SR.writeContinue = function (this: any, cb?: any) {
  if (this._raw) this._raw(Buffer.from("HTTP/1.1 100 Continue\r\n\r\n"), cb);
};
SR.writeProcessing = function (this: any, cb?: any) {
  if (this._raw) this._raw(Buffer.from("HTTP/1.1 102 Processing\r\n\r\n"), cb);
};
SR.writeEarlyHints = function (this: any, hints: any, cb?: any) {
  let h = "HTTP/1.1 103 Early Hints\r\n";
  for (const k of Object.keys(hints)) for (const v of [].concat(hints[k])) h += (k === "link" ? "Link" : k) + ": " + v + "\r\n";
  if (this._raw) this._raw(Buffer.from(h + "\r\n", "latin1"), cb);
};
SR.assignSocket = function (this: any, s: any) {
  this.socket = s;
};
SR.detachSocket = function (this: any) {
  this.socket = null;
};
SR.setTimeout = function (this: any, ms: number, cb?: any) {
  if (this.socket) this.socket.setTimeout(ms, cb);
  return this;
};

// ---- Server ----

export function Server(this: any, options?: any, listener?: any): any {
  if (!(this instanceof Server)) return new (Server as any)(options, listener);
  if (typeof options === "function") { listener = options; options = {}; }
  options = options || {};
  (net.Server as any).call(this, { allowHalfOpen: true, noDelay: true });
  this._hotRun = nn.hotRun();
  this.timeout = 0;
  this.keepAliveTimeout = 5000;
  this.headersTimeout = 60000;
  this.requestTimeout = 300000;
  this.maxHeadersCount = null;
  this.maxRequestsPerSocket = 0;
  this._httpConns = new Set<any>();
  this._options = options;
  if (listener) this.on("request", listener);
  this.on("connection", (s: any) => serveConnection(this, s));
}
Object.setPrototypeOf(Server.prototype, (net.Server as any).prototype);
Object.setPrototypeOf(Server, net.Server);
Server.prototype.setTimeout = function (this: any, ms: number, cb?: any) {
  this.timeout = ms;
  if (cb) this.on("timeout", cb);
  return this;
};
Server.prototype.closeAllConnections = function (this: any) {
  for (const c of this._httpConns) c.socket.destroy();
};
Server.prototype.closeIdleConnections = function (this: any) {
  for (const c of this._httpConns) if (c.idle) c.socket.destroy();
};
const netClose = (net.Server as any).prototype.close;
Server.prototype.close = function (this: any, cb?: any) {
  netClose.call(this, cb);
  this.closeIdleConnections();
  return this;
};

// The handle Bun's node:http server keeps of its listening socket, under the symbol Bun names it by: reload({ fetch }) gives
// the requests from then on to the fetch handler in place of the "request" listeners; the server's connections and its
// "connection" event stay as they are (serve.test.ts, "reload() of a node:http-backed server").
Object.defineProperty(Server.prototype, Symbol.for("::bunternal::"), {
  get(this: any) {
    if (!this.listening) return undefined;
    return {
      reload: (options: any) => {
        if (typeof options?.fetch === "function") this._fetchHandler = options.fetch;
      },
    };
  },
  configurable: true,
});
// dispatch: a request to the server's "request" listeners, or to the fetch handler a reload() gave it
function dispatch(server: any, req: any, res: any): void {
  // (under bun --hot the listener's and its connections' server is the last run's: net.ts's takeOver)
  while (server._heir) server = server._heir;
  const handler = server._fetchHandler;
  if (!handler) {
    server.emit("request", req, res);
    return;
  }
  (async () => {
    const init: any = { method: req.method, headers: req.headers };
    if (req.method !== "GET" && req.method !== "HEAD") {
      const parts: Buffer[] = [];
      for await (const b of req) parts.push(b);
      init.body = Buffer.concat(parts);
    }
    const r = await handler.call(server, new Request("http://" + (req.headers.host ?? "localhost") + req.url, init));
    const body = Buffer.from(await r.arrayBuffer());
    res.writeHead(r.status, r.statusText || undefined, Object.fromEntries(r.headers));
    res.end(body);
  })().catch(e => {
    if (res.headersSent) res.destroy(e);
    else {
      console.error(e);
      res.writeHead(500);
      res.end();
    }
  });
}

export function createServer(options?: any, listener?: any): any {
  return new (Server as any)(options, listener);
}

function serveConnection(server: any, socket: any): void {
  // queue: the requests dispatched and not yet answered, in order (Node dispatches pipelined requests at once and writes
  // their responses in turn: a later response's writes wait in its entry's pending until it is the first); req the last
  // request parsed (its body read), res the first's response
  const conn: any = { socket, idle: true, buf: Buffer.alloc(0), body: null, req: null, res: null, upgraded: false, closed: false, queue: [] as any[], destroyedErr: null };
  // writeSock: bytes onto the connection, or the one ERR_STREAM_DESTROYED of the connection to their callback once it is gone
  const writeSock = (b: Buffer, cb?: any): boolean => {
    if (socket.destroyed) {
      conn.destroyedErr ??= nodeError(Error, "ERR_STREAM_DESTROYED", "Cannot call write after a stream was destroyed");
      if (cb) nextTick(cb, conn.destroyedErr);
      return false;
    }
    return socket.write(b, cb);
  };
  // settle: the answered requests at the queue's head let go (their close), the next response's held writes sent; with none
  // left the connection idle (kept alive, or ended)
  const settle = (): void => {
    while (conn.queue.length > 0 && conn.queue[0].finished) {
      const e = conn.queue[0];
      if (!e.req.complete) {
        // the program answered before reading the whole body: the rest is read and dropped, as Node does
        if (!e.waiting) {
          e.waiting = true;
          e.req.resume();
          e.req.once("end", settle);
        }
        return;
      }
      conn.queue.shift();
      if (!e.req.destroyed) e.req.emit("close");
      e.res.emit("close");
      if (!e.res.shouldKeepAlive) {
        conn.res = null;
        socket.end();
        return;
      }
    }
    const head = conn.queue[0];
    if (head) {
      conn.res = head.res;
      const held = head.pending;
      head.pending = [];
      for (const [b, cb] of held) writeSock(b, cb);
      if (conn.buf.length > 0) nextTick(step);
      return;
    }
    conn.req = null;
    conn.res = null;
    conn.idle = true;
    // a connection busy at close() stays a keep-alive one, as in Node (close() swept the idle ones once): a request sent on it
    // later is still answered (bun-server.test.ts, "late keep-alive request", "surviving graceful stop()"); it ends once idle
    // for the server's keepAliveTimeout (0: never)
    if ((server._closing || !server.listening) && conn.buf.length === 0) {
      const ms = Number(server.keepAliveTimeout);
      if (ms > 0) {
        clearTimeout(conn.idleTimer);
        conn.idleTimer = setTimeout(() => {
          if (conn.idle && conn.queue.length === 0) socket.end();
        }, ms);
        conn.idleTimer.unref?.();
      }
    } else nextTick(step);
  };
  server._httpConns.add(conn);
  socket.setNoDelay?.(true);
  if (server.timeout) socket.setTimeout(server.timeout, () => {
    if (!server.emit("timeout", socket)) socket.destroy();
  });
  const fail = (text: string, code = 400) => {
    const err: any = new Error(text);
    err.code = text.includes("Duplicate") || text.includes("Content-Length") || text.includes("Transfer-Encoding")
      ? "HPE_UNEXPECTED_CONTENT_LENGTH" : code === 431 ? "HPE_HEADER_OVERFLOW" : "HPE_INVALID_HEADER_TOKEN";
    if (text.includes("request line")) err.code = "HPE_INVALID_METHOD";
    if (text.includes("chunk") || text.includes("Chunk size")) err.code = "HPE_INVALID_CHUNK_SIZE";
    if (text === CHUNK_EXT_OVERFLOW) err.code = "HPE_CHUNK_EXTENSIONS_OVERFLOW";
    err.bytesParsed = 0;
    err.rawPacket = conn.buf;
    conn.buf = Buffer.alloc(0);
    conn.dead = true;
    const abandon = () => {
      if (conn.req && !conn.req.complete) conn.req.destroy(err);
    };
    if (server.listenerCount("clientError") > 0) {
      abandon();
      server.emit("clientError", err, socket);
    } else if (socket.writable && (conn.queue.length === 0 || !conn.queue[0].res.headersSent)) {
      // answered as long as nothing of the response in turn has gone out, the failed request's own body among them (Node's
      // socketOnError)
      socket.end(`HTTP/1.1 ${code} ${STATUS_CODES[code]}\r\nConnection: close\r\n\r\n`);
      abandon();
    } else {
      abandon();
      socket.destroy();
    }
  };
  const step = () => {
    while (!conn.dead && !conn.upgraded && !socket.destroyed) {
      if (conn.body) {
        if (conn.buf.length === 0) return;
        const r = conn.body.feed(conn.buf);
        if (typeof r === "string") return fail(r, r === CHUNK_EXT_OVERFLOW ? 413 : r === TRAILER_OVERFLOW ? 431 : 400);
        conn.buf = conn.buf.subarray(r[0]);
        if (r[1]) {
          const req = conn.req;
          trailersOf(conn.body.trailers, req.trailers, req.rawTrailers);
          conn.body = null;
          req.complete = true;
          req.push(null);
          // a request behind the body waits until the body's listeners heard it (they run in the ticks already queued): one of
          // them may destroy the connection, and then no request after it is dispatched
          if (conn.buf.length > 0) {
            nextTick(step);
            return;
          }
        } else return;
      }
      if (conn.queue.length >= 32) return; // at most 32 requests in flight; the next waits in the buffer
      if (conn.buf.length === 0) return;
      // tolerate the empty lines before a request (RFC 9112 §2.2)
      while (conn.buf.length >= 2 && conn.buf[0] === 13 && conn.buf[1] === 10) conn.buf = conn.buf.subarray(2);
      const e = conn.buf.indexOf(CRLF2);
      if (e < 0) {
        if (conn.buf.length > maxHeaderSize) return fail("Header overflow", 431);
        return;
      }
      if (e > maxHeaderSize) return fail("Header overflow", 431);
      const head = conn.buf.toString("latin1", 0, e);
      conn.buf = conn.buf.subarray(e + 4);
      const p = parseHead(head, false);
      if (typeof p === "string") return fail(p);
      if (p.major !== 1) return fail("Parse Error: Invalid HTTP version", 505);
      const req = new (IncomingMessage as any)(socket);
      fill(req, p);
      req.method = p.method;
      req.url = p.url;
      const upgrade = p.method === "CONNECT" || ("upgrade" in p.headers && /\bupgrade\b/i.test(String(p.headers.connection ?? "")));
      if (upgrade) {
        const ev = p.method === "CONNECT" ? "connect" : "upgrade";
        if (server.listenerCount(ev) > 0) {
          conn.upgraded = true;
          req._upgraded = true;
          req.upgrade = true;
          req.complete = true;
          req.push(null);
          socket.removeListener("data", onData);
          const rest = conn.buf;
          conn.buf = Buffer.alloc(0);
          server._httpConns.delete(conn);
          server.emit(ev, req, socket, rest);
          return;
        }
      }
      const f = framing(p, false, false);
      if (typeof f === "string") return fail(f);
      const res = new (ServerResponse as any)(req);
      res.socket = socket;
      clearTimeout(conn.idleTimer);
      const entry: any = { req, res, pending: [] as any[], finished: false, waiting: false };
      conn.queue.push(entry);
      conn.req = req;
      if (conn.queue.length === 1) conn.res = res;
      conn.idle = false;
      const ka = p.minor >= 1
        ? !/\bclose\b/i.test(String(p.headers.connection ?? ""))
        : /\bkeep-alive\b/i.test(String(p.headers.connection ?? ""));
      res.shouldKeepAlive = ka;
      res._raw = (b: Buffer, cb?: any) => {
        if (conn.queue[0] === entry || socket.destroyed) return writeSock(b, cb);
        entry.pending.push([b, cb]);
        return true;
      };
      res.on("finish", () => {
        entry.finished = true;
        if (!req.complete) req.resume();
        if (conn.queue[0] === entry) settle();
      });
      if (f[0] === "length" && f[1] === 0) {
        req.complete = true;
        req.push(null);
      } else {
        conn.body = new BodyReader(f, (b: Buffer) => {
          if (!req.push(Buffer.from(b))) socket.pause();
        });
      }
      const expect = String(p.headers.expect ?? "").toLowerCase();
      if (expect === "100-continue" && p.minor >= 1) {
        if (server.listenerCount("checkContinue") > 0) server.emit("checkContinue", req, res);
        else {
          res.writeContinue();
          dispatch(server, req, res);
        }
      } else if (expect && expect !== "100-continue") {
        if (server.listenerCount("checkExpectation") > 0) server.emit("checkExpectation", req, res);
        else {
          res.writeHead(417);
          res.end();
        }
      } else {
        dispatch(server, req, res);
      }
    }
  };
  const onData = (d: Buffer) => {
    conn.buf = conn.buf.length ? Buffer.concat([conn.buf, d]) : Buffer.from(d);
    step();
  };
  socket.on("data", onData);
  socket.on("end", () => {
    if (conn.upgraded) return;
    if (conn.req && !conn.req.complete) {
      conn.req.aborted = true;
      destroyAborted(conn.req);
    }
    // Node's socketOnEnd: unless the server allows half-open connections, the client's end ends the connection, the requests in
    // flight then aborted (node-http-pipeline-callbacks.test.ts)
    if (conn.queue.length === 0 || !server.httpAllowHalfOpen) socket.end();
  });
  socket.on("error", (err: any) => {
    if (conn.upgraded) return;
    if (server.listenerCount("clientError") > 0) server.emit("clientError", err, socket);
    else socket.destroy();
  });
  socket.on("close", () => {
    server._httpConns.delete(conn);
    if (conn.upgraded) return;
    // Node's abortIncoming: each request whose response is not finished is destroyed as aborted, its 'aborted' emitted when
    // it was not read to its end (exiting.test.ts: a client that cancels the response's body); the held writes of a response
    // in the queue get the connection's ERR_STREAM_DESTROYED, then its close
    const queue = conn.queue.splice(0);
    for (const { req, res, pending } of queue) {
      if (!req.complete || !res.writableFinished) {
        if ((!req.complete || !req.readableEnded) && !req._abortEmitted) {
          req._abortEmitted = true;
          req.aborted = true;
          req.emit("aborted");
        }
        if (!req.destroyed) destroyAborted(req);
      }
      for (const [b, cb] of pending) writeSock(b, cb);
      if (!res.writableFinished && res._endCbs) {
        conn.destroyedErr ??= nodeError(Error, "ERR_STREAM_DESTROYED", "Cannot call write after a stream was destroyed");
        for (const f of res._endCbs) nextTick(f, conn.destroyedErr);
      }
      if (!res.writableFinished) {
        res.destroyed || res.destroy();
        nextTick(() => res.emit("close"));
      }
    }
  });
}

// ---- Agent ----

export function Agent(this: any, options?: any): any {
  if (!(this instanceof Agent)) return new (Agent as any)(options);
  (EventEmitter as any).call(this);
  this.options = Object.assign({ path: null }, options);
  this.keepAlive = !!this.options.keepAlive;
  this.keepAliveMsecs = this.options.keepAliveMsecs ?? 1000;
  this.maxSockets = this.options.maxSockets ?? Infinity;
  this.maxFreeSockets = this.options.maxFreeSockets ?? 256;
  this.maxTotalSockets = this.options.maxTotalSockets ?? Infinity;
  this.defaultPort = 80;
  this.protocol = "http:";
  this.requests = Object.create(null);
  this.sockets = Object.create(null);
  this.freeSockets = Object.create(null);
}
Object.setPrototypeOf(Agent.prototype, (EventEmitter as any).prototype);
Object.setPrototypeOf(Agent, EventEmitter);
Agent.prototype.getName = function (this: any, o: any = {}) {
  // a unix socket's path keeps its connections apart from the TCP ones of the same host and port (Node's _http_agent.js)
  return (o.host || "localhost") + ":" + (o.port || "") + ":" + (o.localAddress || "") + (o.family ? ":" + o.family : "") + (o.socketPath ? ":" + o.socketPath : "");
};
Agent.prototype.createConnection = function (this: any, o: any, cb?: any) {
  return net.createConnection(o, cb);
};
// createSocket(req, options, cb) and addRequest(req, options): Node's way into an agent as http.md documents it (written from that text,
// no npm package's code), the one npm's agents override: createSocket hands cb(err, socket), or an agent that is to take the request on (a socket that is an
// Agent: its addRequest follows); the default makes the connection createConnection gives
Agent.prototype.createSocket = function (this: any, _req: any, options: any, cb: any) {
  let s: any;
  try {
    s = this.createConnection(options);
  } catch (e) {
    return cb(e);
  }
  cb(null, s);
};
Agent.prototype.addRequest = function (this: any, req: any, options: any) {
  const name = this.getName(options);
  req._agentName = name;
  const s = this._take(name);
  if (s) {
    req.reusedSocket = true;
    return req._useSocket(s);
  }
  this.createSocket(req, { ...options, _agentKey: name }, (err: any, sock: any) => {
    if (req.destroyed) return void (sock && !(sock instanceof Agent) && sock.destroy && sock.destroy());
    if (err) return req.destroy(err);
    if (sock instanceof Agent) return sock.addRequest(req, options);
    req._useSocket(sock);
  });
};
Agent.prototype.destroy = function (this: any) {
  for (const set of [this.freeSockets, this.sockets]) for (const k of Object.keys(set)) for (const s of set[k]) s.destroy();
};
Agent.prototype._take = function (this: any, name: string) {
  const l = this.freeSockets[name];
  while (l && l.length) {
    const s = l.pop();
    if (!l.length) delete this.freeSockets[name];
    if (!s.destroyed) {
      s.ref();
      return s;
    }
  }
  return null;
};
Agent.prototype._free = function (this: any, name: string, s: any) {
  const l = (this.freeSockets[name] ??= []);
  if (l.length >= this.maxFreeSockets) return s.destroy();
  l.push(s);
  s.unref();
  s.setKeepAlive?.(true, this.keepAliveMsecs);
  const drop = () => {
    const i = l.indexOf(s);
    if (i >= 0) l.splice(i, 1);
    if (!l.length && this.freeSockets[name] === l) delete this.freeSockets[name];
  };
  s.once("close", drop);
  s.once("error", drop);
  s._agentDrop = drop;
  this.emit("free", s, {});
};

export const globalAgent = new (Agent as any)({ keepAlive: true, scheduling: "lifo", timeout: 5000 });

// ---- ClientRequest ----

// tlsOptionsOf is a request's TLS options (node:https's, JS10.15), given to its agent's createConnection
const tlsKeys = [
  "ca", "cert", "key", "passphrase", "pfx", "ciphers", "servername", "rejectUnauthorized", "checkServerIdentity", "minVersion",
  "maxVersion", "secureContext", "ALPNProtocols", "secureProtocol", "ecdhCurve", "sigalgs", "session", "crl", "honorCipherOrder",
];
function tlsOptionsOf(o: any): any {
  const out: any = {};
  for (const k of tlsKeys) if (o[k] !== undefined) out[k] = o[k];
  return out;
}

const noChunked = new Set(["GET", "HEAD", "DELETE", "OPTIONS", "TRACE", "CONNECT"]);

export function ClientRequest(this: any, input: any, options?: any, cb?: any): any {
  if (!(this instanceof ClientRequest)) return new (ClientRequest as any)(input, options, cb);
  (OutgoingMessage as any).call(this);
  if (typeof input === "string" || input instanceof URL) {
    const u = typeof input === "string" ? new URL(input) : input;
    const fromUrl: any = {
      protocol: u.protocol, hostname: u.hostname.replace(/^\[|\]$/g, ""), port: u.port, path: u.pathname + u.search,
    };
    if (u.username || u.password) fromUrl.auth = decodeURIComponent(u.username) + ":" + decodeURIComponent(u.password);
    if (typeof options === "function") { cb = options; options = {}; }
    options = Object.assign(fromUrl, options || {});
  } else {
    if (typeof input === "function") { cb = input; input = {}; }
    if (typeof options === "function") { cb = options; options = undefined; }
    options = Object.assign({}, input || {}, typeof options === "object" ? options : {});
  }
  // the expected protocol and default port are the default agent's (node:https passes its own, JS10.15), else the agent's
  const defaultAgent = options._defaultAgent || globalAgent;
  const expected = (options.agent && options.agent.protocol) || defaultAgent.protocol || "http:";
  if (options.protocol && options.protocol !== expected) {
    throw nodeError(TypeError, "ERR_INVALID_PROTOCOL", `Protocol "${options.protocol}" not supported. Expected "${expected}"`);
  }
  const method = (options.method || "GET").toUpperCase();
  if (!tokenRe.test(method)) throw nodeError(TypeError, "ERR_INVALID_HTTP_TOKEN", `Method must be a valid HTTP token ["${options.method}"]`);
  const path = options.path || "/";
  if (/[\u0000- ]/.test(path)) throw nodeError(TypeError, "ERR_UNESCAPED_CHARACTERS", "Request path contains unescaped characters");
  this.method = method;
  this.path = path;
  this.host = options.hostname || (options.host ? String(options.host).replace(/:\d+$/, "") : "localhost");
  const defaultPort = options.defaultPort || (options.agent && options.agent.defaultPort) || defaultAgent.defaultPort || 80;
  this.port = +(options.port || defaultPort);
  this.protocol = expected;
  this._tlsOptions = expected === "https:" ? tlsOptionsOf(options) : null;
  this.socketPath = options.socketPath;
  this.timeout = options.timeout;
  this.aborted = false;
  this.reusedSocket = false;
  this.maxHeadersCount = null;
  this.res = null;
  this.useChunkedEncodingByDefault = !noChunked.has(method);
  this._httpVersionAtLeast11 = true;
  const agent = options.agent === undefined ? (options.createConnection ? undefined : defaultAgent) : options.agent;
  this._defaultAgent = defaultAgent;
  this.agent = agent === false ? null : agent ?? null;
  this.shouldKeepAlive = !!(this.agent && this.agent.keepAlive);
  this._keepAliveHeader = false;
  if (options.headers) {
    if (Array.isArray(options.headers)) {
      for (let i = 0; i + 1 < options.headers.length; i += 2) this.appendHeader(options.headers[i], options.headers[i + 1]);
    } else for (const k of Object.keys(options.headers)) if (options.headers[k] !== undefined) this.setHeader(k, options.headers[k]);
  }
  if (!this.hasHeader("host") && options.setHost !== false) {
    const h = this.host.includes(":") ? `[${this.host}]` : this.host;
    this.setHeader("Host", this.port === defaultPort ? h : h + ":" + this.port);
  }
  if (options.auth && !this.hasHeader("authorization")) this.setHeader("Authorization", "Basic " + Buffer.from(options.auth).toString("base64"));
  if (cb) this.once("response", cb);
  if (options.signal) {
    const sig = options.signal;
    const abort = () => this.destroy(Object.assign(new Error("The operation was aborted"), { name: "AbortError", code: "ABORT_ERR" }));
    if (sig.aborted) nextTick(abort);
    else sig.addEventListener("abort", abort, { once: true });
  }
  this._pending = [];
  this._raw = (b: Buffer, done?: any) => {
    if (this._noWrite) return false; // a socket that is not writable is only read from (an agent's replay of a proxy's answer)
    if (this.socket && !this.socket.connecting) return this.socket.write(b, done);
    this._pending.push([b, done]);
    return false;
  };
  const name = this.agent ? this.agent.getName({ host: this.host, port: this.port, socketPath: this.socketPath }) : "";
  this._agentName = name;
  nextTick(() => this._connect(options));
}
Object.setPrototypeOf(ClientRequest.prototype, OutgoingMessage.prototype);
Object.setPrototypeOf(ClientRequest, OutgoingMessage);
const CR = ClientRequest.prototype;
CR._firstLine = function (this: any) {
  if (this.method === "HEAD") this._expectNoBody = true;
  return `${this.method} ${this.path} HTTP/1.1`;
};
CR._connect = function (this: any, options: any) {
  if (this.destroyed) return;
  let s = this.agent ? this.agent._take(this._agentName) : null;
  if (s) this.reusedSocket = true;
  else if (options.createConnection) s = options.createConnection({ host: this.host, port: this.port, path: this.socketPath });
  else if (this.agent && typeof this.agent.createSocket === "function") {
    // through the agent's createSocket, which a subclass overrides (npm's agents); one that answers later or hands the request
    // to another agent is waited for
    const o = { ...this._tlsOptions, protocol: this.protocol, host: this.host, port: this.port, path: this.socketPath, localAddress: options.localAddress, family: options.family, _agentKey: this._agentName };
    this.agent.createSocket(this, o, (err: any, sock: any) => {
      if (this.destroyed) return void (sock && !(sock instanceof Agent) && sock.destroy && sock.destroy());
      if (err) return this.destroy(err);
      if (sock instanceof Agent) return sock.addRequest(this, o);
      this._useSocket(sock);
    });
    return;
  } else if (this.agent) s = this.agent.createConnection({ ...this._tlsOptions, host: this.host, port: this.port, path: this.socketPath, localAddress: options.localAddress, family: options.family });
  else if (this._tlsOptions) s = this._defaultAgent.createConnection({ ...this._tlsOptions, host: this.host, port: this.port, path: this.socketPath });
  else s = net.createConnection({ host: this.host, port: this.port, path: this.socketPath, localAddress: options.localAddress, family: options.family });
  this._useSocket(s);
};
CR._useSocket = function (this: any, s: any) {
  this.socket = s;
  this._noWrite = s.writable === false && !s.destroyed;
  if (this.agent) {
    const l = (this.agent.sockets[this._agentName] ??= []);
    l.push(s);
    this._leaveAgent = () => {
      const i = l.indexOf(s);
      if (i >= 0) l.splice(i, 1);
      if (!l.length && this.agent.sockets[this._agentName] === l) delete this.agent.sockets[this._agentName];
    };
  }
  if (this.timeout) s.setTimeout(this.timeout, () => this.emit("timeout"));
  this.emit("socket", s);
  const flush = () => {
    if (this._noWrite) return;
    for (const [b, done] of this._pending.splice(0)) s.write(b, done);
  };
  if (s.connecting) s.once("connect", flush);
  else flush();
  this._attach(s);
};
CR._attach = function (this: any, s: any) {
  let buf = Buffer.alloc(0), body: BodyReader | null = null, res: any = null, done = false;
  const finish = (reuse: boolean) => {
    done = true;
    s.removeListener("data", onData);
    s.removeListener("end", onEnd);
    s.removeListener("close", onClose);
    s.removeListener("error", onError);
    this._leaveAgent?.();
    if (reuse && this.agent && this.agent.keepAlive && !s.destroyed) this.agent._free(this._agentName, s);
    else if (!s.destroyed) s.destroy();
    nextTick(() => this.emit("close"));
  };
  const step = () => {
    while (!done) {
      if (body) {
        if (!buf.length && !(body.kind === "length" && body.left === 0)) return;
        const r = body.feed(buf);
        if (typeof r === "string") return this._fail(nodeError(Error, "HPE_INVALID_CHUNK_SIZE", r), s);
        buf = buf.subarray(r[0]);
        if (!r[1]) return;
        trailersOf(body.trailers, res.trailers, res.rawTrailers);
        body = null;
        res.complete = true;
        res.push(null);
        const reuse = res._keepAlive && !buf.length;
        res.once("end", () => finish(reuse));
        if (res.readableEnded) finish(reuse);
        if (res.listenerCount("data") === 0 && res.listenerCount("readable") === 0 && !res._consuming) res.resume();
        return;
      }
      const e = buf.indexOf(CRLF2);
      if (e < 0) {
        if (buf.length > maxHeaderSize) return this._fail(nodeError(Error, "HPE_HEADER_OVERFLOW", "Header overflow"), s);
        return;
      }
      const head = buf.toString("latin1", 0, e);
      buf = buf.subarray(e + 4);
      const p = parseHead(head, true);
      if (typeof p === "string") return this._fail(nodeError(Error, "HPE_INVALID_CONSTANT", p), s);
      if (p.status >= 100 && p.status < 200 && p.status !== 101) {
        const info = { statusCode: p.status, statusMessage: p.reason, httpVersion: p.major + "." + p.minor, httpVersionMajor: p.major, httpVersionMinor: p.minor, headers: p.headers, rawHeaders: p.raw };
        if (p.status === 100) this.emit("continue");
        this.emit("information", info);
        continue;
      }
      res = new (IncomingMessage as any)(s);
      fill(res, p);
      res.statusCode = p.status;
      res.statusMessage = p.reason;
      res.req = this;
      this.res = res;
      if (p.status === 101 || (this.method === "CONNECT" && p.status >= 200 && p.status < 300)) {
        done = true;
        s.removeListener("data", onData);
        s.removeListener("end", onEnd);
        s.removeListener("close", onClose);
        s.removeListener("error", onError);
        this._leaveAgent?.();
        const ev = this.method === "CONNECT" ? "connect" : "upgrade";
        if (this.listenerCount(ev) > 0) this.emit(ev, res, s, buf);
        else s.destroy();
        return;
      }
      const f = framing(p, true, this.method === "HEAD" || p.status === 204 || p.status === 304);
      if (typeof f === "string") {
        // the response was announced to nobody: the failure is the request's alone
        this.res = null;
        return this._fail(nodeError(Error, "HPE_UNEXPECTED_CONTENT_LENGTH", f), s);
      }
      res._keepAlive = f[0] !== "close" && (p.minor >= 1
        ? !/\bclose\b/i.test(String(p.headers.connection ?? ""))
        : /\bkeep-alive\b/i.test(String(p.headers.connection ?? ""))) && this.shouldKeepAlive;
      body = new BodyReader(f, (b: Buffer) => {
        if (!res.push(Buffer.from(b))) s.pause();
      });
      const origOn = res.on;
      res.on = function (this: any, ev: string, fn: any) {
        if (ev === "data" || ev === "readable") this._consuming = true;
        return origOn.call(this, ev, fn);
      };
      res.addListener = res.on;
      if (!this.emit("response", res)) res.resume();
      else if (!res._consuming && res.listenerCount("end") === 0) {
        /* the program holds the response: it reads it when it wants */
      }
    }
  };
  const onData = (d: Buffer) => {
    buf = buf.length ? Buffer.concat([buf, d]) : Buffer.from(d);
    step();
  };
  const onEnd = () => {
    if (done) return;
    if (body && body.kind === "close") {
      body = null;
      res.complete = true;
      res.push(null);
      finish(false);
      return;
    }
    if (res && !res.complete) {
      res.aborted = true;
      res.emit("aborted");
      destroyAborted(res);
      finish(false);
      return;
    }
    // a response whole already, only its end event to come (finish follows it): the peer's end is no hang up
    if (res && res.complete) return;
    this._fail(nodeError(Error, "ECONNRESET", "socket hang up"), s);
  };
  const onClose = () => {
    if (!done) onEnd();
  };
  const onError = (err: any) => {
    if (done) return;
    if (res && !res.complete) {
      res.destroy(err);
      finish(false);
      return;
    }
    this._fail(err, s);
  };
  s.on("data", onData);
  s.on("end", onEnd);
  s.on("close", onClose);
  s.on("error", onError);
};
CR._fail = function (this: any, err: any, s: any) {
  if (this._failed) return;
  this._failed = true;
  this._leaveAgent?.();
  if (s && !s.destroyed) s.destroy();
  if (!this.destroyed) this.destroy(err);
  else nextTick(() => this.emit("close"));
};
CR._destroy = function (this: any, err: any, cb: any) {
  const s = this.socket;
  if (this.res && !this.res.complete && !this.res.destroyed) this.res.destroy(err ?? nodeError(Error, "ECONNRESET", "aborted"));
  if (s && !s.destroyed && !(this.res && this.res.complete)) s.destroy();
  if (!err && !this.res) err = nodeError(Error, "ECONNRESET", "socket hang up");
  cb(err);
  if (!s) nextTick(() => this.emit("close"));
};
CR.abort = function (this: any) {
  if (this.aborted) return;
  this.aborted = true;
  nextTick(() => this.emit("abort"));
  this.destroy();
};
CR.setTimeout = function (this: any, ms: number, cb?: any) {
  this.timeout = ms;
  if (cb) this.once("timeout", cb);
  if (this.socket) this.socket.setTimeout(ms, () => this.emit("timeout"));
  return this;
};
CR.setNoDelay = function (this: any, v?: boolean) {
  if (this.socket) this.socket.setNoDelay(v);
  else this.once("socket", (s: any) => s.setNoDelay(v));
};
CR.setSocketKeepAlive = function (this: any, on?: boolean, ms?: number) {
  if (this.socket) this.socket.setKeepAlive(on, ms);
  else this.once("socket", (s: any) => s.setKeepAlive(on, ms));
};
CR.onSocket = function (this: any, s: any) {
  this.socket = s;
  this._attach(s);
};

export function request(input: any, options?: any, cb?: any): any {
  return new (ClientRequest as any)(input, options, cb);
}

export function get(input: any, options?: any, cb?: any): any {
  const r = request(input, options, cb);
  r.end();
  return r;
}

export function setMaxIdleHTTPParsers(_n: number): void {}

// node:https's way in (JS10.15, js/bun/node/https.ts): its Server serves each TLS connection as this one does
Object.defineProperty(Server, Symbol.for("arbace.http.internal"), { value: Object.freeze({ serveConnection }) });

const exportsObj: any = {
  METHODS, STATUS_CODES, maxHeaderSize, Agent, globalAgent, ClientRequest, IncomingMessage, OutgoingMessage, Server,
  ServerResponse, createServer, request, get, validateHeaderName, validateHeaderValue, setMaxIdleHTTPParsers,
};
export default exportsObj;
