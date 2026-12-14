// The Fetch standard's Headers, the Body mixin (bodies read once), Request, Response and FormData (multipart/form-data
// and application/x-www-form-urlencoded both ways), and fetch for the schemes that need no network (data:, blob:); every
// other fetch refused by name unless the host binds the network (JS10.7's). The seam a host binds (exports.$fetch): a request's
// parts, a response's parts, a Headers' list as given, a new Response from parts.

// Bun's spellings where the Bun host asks for them (host.bun, Options.Bun), each Bun's documented behaviour: the implied types
// of a string body and of Response.json, "text/plain;charset=utf-8" and "application/json;charset=utf-8" (docs/runtime/
// file-io.mdx; Bun's test/js/web/fetch/fetch.test.ts), and Response.redirect's URL that does not parse as absolute kept as given
// in Location (docs/runtime/http/server.mdx: Response.redirect("/blog/hello/world")), a header value's bytes only
const bunSpelling = !!host.bun;
const textPlainType = bunSpelling ? "text/plain;charset=utf-8" : "text/plain;charset=UTF-8";
const jsonType = bunSpelling ? "application/json;charset=utf-8" : "application/json";

// ---- Headers

const headerNameRe = /^[!#$%&'*+\-.^_`|~0-9A-Za-z]+$/;

// isHeaderName: a token (RFC 9110 §5.6.2), checked a code unit at a time (no RegExp: a page's RegExp.prototype.exec is not
// the Headers' business; Deno's headerInitWithPrototypePollution)
function isHeaderName(n: string): boolean {
  if (n.length === 0) return false;
  for (let i = 0; i < n.length; i++) {
    const c = n.charCodeAt(i);
    if ((c >= 0x61 && c <= 0x7a) || (c >= 0x41 && c <= 0x5a) || (c >= 0x30 && c <= 0x39)) continue;
    if (c > 0x7e || "!#$%&'*+-.^_`|~".indexOf(n[i]) < 0) return false;
  }
  return true;
}

// trimHTTPWhitespace: the value without its leading and trailing HTTP whitespace (tab, LF, CR, space)
function trimHTTPWhitespace(s: string): string {
  const ws = (c: number) => c === 9 || c === 10 || c === 13 || c === 32;
  let a = 0, b = s.length;
  while (a < b && ws(s.charCodeAt(a))) a++;
  while (b > a && ws(s.charCodeAt(b - 1))) b--;
  return a === 0 && b === s.length ? s : s.slice(a, b);
}

// a name or a value as given: a ByteString, or on the Bun host any string, which the checks below refuse in Bun's words when a
// code unit is above 255
function headerName(v: any): string {
  return bunSpelling ? toDOMString(v) : toByteString(v);
}

function normalizeHeaderValue(v: any): string {
  return trimHTTPWhitespace(bunSpelling ? toDOMString(v) : toByteString(v));
}

// The header names Bun knows by name (WebCore's HTTPHeaderName, as Bun's test/js/web/fetch/headers.test.ts lists them, and
// Set-Cookie), each spelled as an error names it ("Header 'Location' has invalid value"); a name it does not know is named as given
const knownHeaderNames = bunSpelling ? new Map<string, string>([
  "Accept", "Accept-Charset", "Accept-Encoding", "Accept-Language", "Accept-Ranges", "Access-Control-Allow-Credentials",
  "Access-Control-Allow-Headers", "Access-Control-Allow-Methods", "Access-Control-Allow-Origin", "Access-Control-Expose-Headers",
  "Access-Control-Max-Age", "Access-Control-Request-Headers", "Access-Control-Request-Method", "Age", "Authorization",
  "Cache-Control", "Connection", "Content-Disposition", "Content-Encoding", "Content-Language", "Content-Length",
  "Content-Location", "Content-Range", "Content-Security-Policy", "Content-Security-Policy-Report-Only", "Content-Type", "Cookie",
  "Cookie2", "Cross-Origin-Embedder-Policy", "Cross-Origin-Embedder-Policy-Report-Only", "Cross-Origin-Opener-Policy",
  "Cross-Origin-Opener-Policy-Report-Only", "Cross-Origin-Resource-Policy", "DNT", "Date", "Default-Style", "ETag", "Expect",
  "Expires", "Host", "Icy-MetaInt", "Icy-Metadata", "If-Match", "If-Modified-Since", "If-None-Match", "If-Range",
  "If-Unmodified-Since", "Keep-Alive", "Last-Event-ID", "Last-Modified", "Link", "Location", "Origin", "Ping-From", "Ping-To",
  "Pragma", "Proxy-Authorization", "Proxy-Connection", "Purpose", "Range", "Referer", "Referrer-Policy", "Refresh", "Report-To",
  "Sec-Fetch-Dest", "Sec-Fetch-Mode", "Sec-WebSocket-Accept", "Sec-WebSocket-Extensions", "Sec-WebSocket-Key",
  "Sec-WebSocket-Protocol", "Sec-WebSocket-Version", "Server-Timing", "Service-Worker", "Service-Worker-Allowed",
  "Service-Worker-Navigation-Preload", "Set-Cookie", "Set-Cookie2", "SourceMap", "Strict-Transport-Security", "TE",
  "Timing-Allow-Origin", "Trailer", "Transfer-Encoding", "Upgrade", "Upgrade-Insecure-Requests", "User-Agent", "Vary", "Via",
  "X-Content-Type-Options", "X-DNS-Prefetch-Control", "X-Frame-Options", "X-SourceMap", "X-Temp-Tablet", "X-XSS-Protection",
].map((n) => [n.toLowerCase(), n])) : null;

function checkHeaderName(n: string) {
  if (!isHeaderName(n)) throw new $TypeError(bunSpelling ? "Invalid header name: '" + n + "'" : "Invalid header name: \"" + n + "\"");
}

// validateHeader: the name a token, the value without NUL, CR or LF (on the Bun host none above 255 either); Bun's error names
// the header, never the value, which is often a credential (fetch_headers.test.js)
function validateHeader(name: string, value: string) {
  checkHeaderName(name);
  for (let i = 0; i < value.length; i++) {
    const c = value.charCodeAt(i);
    if (c === 0 || c === 10 || c === 13 || (bunSpelling && c > 255)) {
      if (bunSpelling) throw new $TypeError("Header '" + (knownHeaderNames!.get(name.toLowerCase()) ?? name) + "' has invalid value");
      throw new $TypeError("Invalid header value for \"" + name + "\"");
    }
  }
}

function argsRequired(method: string, n: number, given: number) {
  if (given < n) throw new $TypeError("Failed to execute '" + method + "' on 'Headers': " + n + " argument" + (n === 1 ? "" : "s") + " required, but only " + given + " present.");
}

const headersSlot = new WeakMap<object, any>();

function headersOf(o: any): any {
  const h = headersSlot.get(o);
  if (!h) illegal("Headers");
  return h;
}

function headerListGet(list: [string, string][], name: string): string | null {
  const n = name.toLowerCase();
  const vs = list.filter(([k]) => k.toLowerCase() === n).map(([, v]) => v);
  return vs.length === 0 ? null : vs.join(", ");
}

function headerListSet(list: [string, string][], name: string, value: string) {
  const n = name.toLowerCase();
  const i = list.findIndex(([k]) => k.toLowerCase() === n);
  if (i < 0) {
    list.push([name, value]);
    return;
  }
  list[i] = [list[i][0], value];
  for (let j = list.length - 1; j > i; j--) if (list[j][0].toLowerCase() === n) list.splice(j, 1);
}

function headerListDelete(list: [string, string][], name: string) {
  const n = name.toLowerCase();
  for (let j = list.length - 1; j >= 0; j--) if (list[j][0].toLowerCase() === n) list.splice(j, 1);
}

function byCodeUnit(a: string, b: string): number {
  return a < b ? -1 : a > b ? 1 : 0;
}

// sortAndCombine: the header list sorted by lowercased name, values combined (set-cookie kept apart, one entry a value; on the
// Bun host after every other name, as Bun iterates them); one pass over the list, the names grouped
function sortAndCombine(list: [string, string][]): [string, string][] {
  const groups = new Map<string, string[]>();
  const cookies: string[] = [];
  for (const [k, v] of list) {
    const n = k.toLowerCase();
    if (n === "set-cookie") {
      cookies.push(v);
      continue;
    }
    const g = groups.get(n);
    if (g === undefined) groups.set(n, [v]);
    else g.push(v);
  }
  const names = [...groups.keys()];
  if (!bunSpelling && cookies.length > 0) names.push("set-cookie");
  names.sort(byCodeUnit);
  const out: [string, string][] = [];
  for (const n of names) {
    if (n === "set-cookie") for (const v of cookies) out.push([n, v]);
    else out.push([n, (groups.get(n) as string[]).join(", ")]);
  }
  if (bunSpelling) for (const v of cookies) out.push(["set-cookie", v]);
  return out;
}

// a script's change to a Headers (append, set, delete) moves its version, which its iterators read (headersIterator)
function headersChanged(h: any) {
  h.version = (h.version || 0) + 1;
}

// tooLong (the Bun host's synthetic allocation limit, 05-blob.ts): what a joined value or a longer Set-Cookie list would allocate
// past it refused as Bun refuses it
function tooLong(): any {
  return new $RangeError("Out of memory");
}

function headersAppend(h: any, name: any, value: any) {
  const n = headerName(name);
  const v = normalizeHeaderValue(value);
  validateHeader(n, v);
  if (h.guard === "immutable") throw new $TypeError("Headers are immutable");
  const limit = allocationLimit();
  if (limit !== Infinity) {
    const ln = n.toLowerCase();
    if (ln === "set-cookie") {
      // the count after the last append kept while the list is unchanged since (else counted again)
      let count = 1;
      if (h.cookies !== undefined && h.cookies.list === h.list && h.cookies.length === h.list.length && h.cookies.version === h.version) count += h.cookies.count;
      else for (const [k] of h.list) if (k.toLowerCase() === ln) count++;
      if (count * 8 > limit) throw tooLong();
      h.list.push([n, v]);
      headersChanged(h);
      h.cookies = { list: h.list, length: h.list.length, version: h.version, count };
      return;
    } else {
      const joined = headerListGet(h.list, n);
      if (joined !== null && joined.length + 2 + v.length > limit) throw tooLong();
    }
  }
  h.list.push([n, v]);
  headersChanged(h);
}

function fillHeaders(h: any, init: any) {
  if (!isObject(init)) throw new $TypeError("Failed to construct 'Headers': The provided value is not of type '(record<ByteString, ByteString> or sequence<sequence<ByteString>>)'.");
  if (headersSlot.has(init)) {
    for (const [k, v] of headersSlot.get(init).list) h.list.push([k, v]);
    headersChanged(h);
    return;
  }
  const it = init[$Symbol.iterator];
  if (it !== undefined && it !== null) {
    if (typeof it !== "function") throw new $TypeError("Failed to construct 'Headers': The object must have a callable @@iterator property.");
    // the iterator method is read once (headers.undici.test.ts): the object's own iterator is called with it, not asked for again
    const iter = $apply(it, init, []);
    if (!isObject(iter)) throw new $TypeError("Failed to construct 'Headers': The provided value cannot be converted to a sequence.");
    const next = iter.next;
    for (;;) {
      const step = $apply(next, iter, []);
      if (!isObject(step)) throw new $TypeError("Failed to construct 'Headers': The provided value cannot be converted to a sequence.");
      if (step.done) break;
      const pair = step.value;
      try {
        if (!isObject(pair) || typeof pair[$Symbol.iterator] !== "function") throw new $TypeError("Failed to construct 'Headers': The provided value cannot be converted to a sequence.");
        const xs = [...pair];
        if (xs.length !== 2) throw new $TypeError("Failed to construct 'Headers': Invalid value");
        headersAppend(h, xs[0], xs[1]);
      } catch (e) {
        const ret = iter.return;
        if (ret !== undefined && ret !== null) { try { $apply(ret, iter, []); } catch {} }
        throw e;
      }
    }
    return;
  }
  for (const k of Reflect.ownKeys(init)) {
    const d = Reflect.getOwnPropertyDescriptor(init, k);
    if (d && d.enumerable) {
      if (typeof k === "symbol") throw new $TypeError("Failed to construct 'Headers': a header name is a Symbol");
      headersAppend(h, k, init[k]);
    }
  }
}

function newHeaders(list: [string, string][], guard: string): any {
  const o = Object.create(Headers.prototype);
  headersSlot.set(o, { list, guard });
  return o;
}

// headersDropNative: a name the host removes from a Headers it takes (Bun's server drops a response's Content-Length, which it
// frames itself): not a script's change, so an iterator not moved since by a script's goes on from the name it stood on
function headersDropNative(o: any, name: string) {
  const h = headersSlot.get(o);
  if (!h || headerListGet(h.list, name) === null) return;
  headerListDelete(h.list, name);
  h.native = (h.native || 0) + 1;
}

// headersIterator (the Bun host's): an iterator over the current sorted list by index, as WebIDL's; done once, it stays done;
// a name the host removed (headersDropNative) since its last step, with no change by script in between, leaves it on the
// first name after the one it stood on (Bun's headers.test.ts, "a name that native code removes")
function headersIterator(self: any, kind: string): any {
  const h = headersOf(self);
  const it = pairIterator(self, h, kind, "Headers Iterator");
  const st = pairIterSlot.get(it);
  let done = false, last: string | undefined, version = h.version || 0, native = h.native || 0;
  // the sorted list, made again only when the headers changed
  let cached: any = null, cachedKey = "", cachedList: any = null;
  st.listOf = () => {
    if (done) return [];
    const key = (h.version || 0) + "/" + (h.native || 0) + "/" + h.list.length;
    if (cached === null || key !== cachedKey || cachedList !== h.list) {
      cached = sortAndCombine(h.list);
      cachedKey = key;
      cachedList = h.list;
    }
    const list = cached;
    if (last !== undefined && last !== "set-cookie" && version === (h.version || 0) && native !== (h.native || 0)) {
      let i = 0;
      while (i < list.length && list[i][0] !== "set-cookie" && byCodeUnit(list[i][0], last) <= 0) i++;
      st.index = i;
    }
    version = h.version || 0;
    native = h.native || 0;
    if (st.index >= list.length) {
      done = true;
      return [];
    }
    last = list[st.index][0];
    return list;
  };
  return it;
}

// headersJSON: the combined headers as an object (set-cookie an array); on the Bun host the names it knows first, then the
// others, each in the order it was first given, as Bun's toJSON and Bun.inspect give them
function headersJSON(h: any): any {
  const out: any = {};
  let pairs = sortAndCombine(h.list);
  if (bunSpelling) {
    const first = new Map<string, number>();
    h.list.forEach(([k]: [string, string], i: number) => {
      const n = k.toLowerCase();
      if (!first.has(n)) first.set(n, i + (knownHeaderNames!.has(n) ? 0 : h.list.length));
    });
    pairs = pairs.slice().sort((a, b) => (first.get(a[0]) as number) - (first.get(b[0]) as number));
  }
  for (const [k, v] of pairs) {
    if (k === "set-cookie") (out[k] ||= []).push(v);
    else out[k] = v;
  }
  return out;
}

class Headers {
  constructor(init: any = undefined) {
    const h = { list: [] as [string, string][], guard: "none" };
    headersSlot.set(this, h);
    if (init !== undefined) fillHeaders(h, init);
  }
  append(name: any, value: any) {
    argsRequired("append", 2, arguments.length);
    headersAppend(headersOf(this), name, value);
  }
  delete(name: any) {
    argsRequired("delete", 1, arguments.length);
    const h = headersOf(this);
    const n = headerName(name);
    checkHeaderName(n);
    if (h.guard === "immutable") throw new $TypeError("Headers are immutable");
    headerListDelete(h.list, n);
    headersChanged(h);
  }
  get(name: any) {
    argsRequired("get", 1, arguments.length);
    const h = headersOf(this);
    const n = headerName(name);
    checkHeaderName(n);
    const v = headerListGet(h.list, n);
    if (v !== null && v.length > allocationLimit()) throw tooLong();
    return v;
  }
  getSetCookie() {
    return headersOf(this).list.filter(([k]: [string, string]) => k.toLowerCase() === "set-cookie").map(([, v]: [string, string]) => v);
  }
  has(name: any) {
    argsRequired("has", 1, arguments.length);
    const h = headersOf(this);
    const n = headerName(name);
    checkHeaderName(n);
    return headerListGet(h.list, n) !== null;
  }
  set(name: any, value: any) {
    argsRequired("set", 2, arguments.length);
    const h = headersOf(this);
    const n = headerName(name);
    const v = normalizeHeaderValue(value);
    validateHeader(n, v);
    if (h.guard === "immutable") throw new $TypeError("Headers are immutable");
    headerListSet(h.list, n, v);
    headersChanged(h);
  }
  // forEach: WebIDL's, the list read again at each step, so the callback's changes are seen; Bun refuses what it cannot call
  // in Node's words
  forEach(callback: any, thisArg: any = undefined) {
    const h = headersOf(this);
    if (typeof callback !== "function") {
      if (bunSpelling) {
        const shown = callback === undefined || callback === null ? String(callback) : typeof callback === "object" ? "an instance of " + (Object.getPrototypeOf(callback)?.constructor?.name || "Object") : "type " + typeof callback + " (" + String(callback) + ")";
        const e: any = new $TypeError("The \"callback\" argument must be of type function. Received " + shown);
        e.code = "ERR_INVALID_ARG_TYPE";
        throw e;
      }
      throw new $TypeError("Failed to execute 'forEach' on 'Headers': parameter 1 is not of type 'Function'.");
    }
    // the sorted list made again only when the headers changed
    let pairs = sortAndCombine(h.list), version = h.version, list = h.list, length = list.length;
    for (let i = 0; ; i++) {
      if (version !== h.version || list !== h.list || length !== h.list.length) {
        pairs = sortAndCombine(h.list);
        version = h.version;
        list = h.list;
        length = list.length;
      }
      if (i >= pairs.length) break;
      $apply(callback, thisArg, [pairs[i][1], pairs[i][0], this]);
    }
  }
  entries() {
    if (bunSpelling) return headersIterator(this, "entries");
    return pairIterator(this, headersOf(this), "entries", "Headers Iterator", (r: any) => sortAndCombine(r.list));
  }
  keys() {
    if (bunSpelling) return headersIterator(this, "keys");
    return pairIterator(this, headersOf(this), "keys", "Headers Iterator", (r: any) => sortAndCombine(r.list));
  }
  values() {
    if (bunSpelling) return headersIterator(this, "values");
    return pairIterator(this, headersOf(this), "values", "Headers Iterator", (r: any) => sortAndCombine(r.list));
  }
  // Bun's and Node's extensions: toJSON (an object of the combined headers, set-cookie an array) and count
  toJSON() {
    return headersJSON(headersOf(this));
  }
  get count() {
    return sortAndCombine(headersOf(this).list).length;
  }
}
$defineProperty(Headers.prototype, $Symbol.iterator, { value: Headers.prototype.entries, writable: true, configurable: true });
idlEnumerable(Headers);
setToStringTag(Headers, "Headers");

// ---- bodies

// a body: {bytes (Uint8Array, the source when the stream is not made), stream (a ReadableStream's record, made from the
// bytes when asked), used}
function bodyFromBytes(bytes: Uint8Array): any {
  return { bytes, stream: null, used: false };
}

function bodyFromStream(s: any): any {
  return { bytes: null, stream: s, used: false };
}

// fileBody: a body of a host's file-backed Blob (a BunFile): its bytes the file's whenever they are asked (the record's getter),
// its reading through the file's own read (a directory, a descriptor not open: an error), the Blob kept as src
const fileReadKey = $Symbol.for("arbace.bunfile.read");
function fileBody(rec: any, src: any): any {
  const body: any = { bytes: null, stream: null, used: false, file: true, src };
  $defineProperty(body, "bytes", {
    get() { return rec.bytes; },
    set(v: any) { $defineProperty(body, "bytes", { value: v, writable: true, enumerable: true, configurable: true }); },
    enumerable: true, configurable: true,
  });
  return body;
}

// bodyStreamType: the type of the Blob a body's stream was made from, "" when it has none
function bodyStreamType(b: any): string {
  return b !== null && b.streamSrc !== undefined ? String(b.streamSrc.type) : "";
}

function bodyStream(b: any): any {
  if (b.stream === null && b.used) {
    // a body consumed before its stream was asked for: the stream as its consumer left it, read to its end (closed and
    // disturbed) and locked by the consumer's reader, as the standard's body always reads its stream (JS11.4 QD; Bun's
    // body.test.ts, "a consumed body's stream is closed" and "stays locked")
    const o = blobStream(new $Uint8Array(0));
    blobStreamTake(o);
    b.stream = rsOf(o);
    acquireReadableStreamDefaultReader(b.stream);
  }
  if (b.stream === null) {
    b.stream = rsOf(blobStream(b.bytes));
  }
  return b.stream;
}

function bodyUsed(b: any): boolean {
  if (b === null) return false;
  return b.used || (b.stream !== null && b.stream.disturbed);
}

const asyncGeneratorFunctionProto = Object.getPrototypeOf(async function* () {});

// bunIterable: an async iterable body as Bun reads it (async-iterator-stream.test.ts): its iterator's next read once when the
// body is made and again for each chunk (a getter that throws then fails that chunk), its return and throw read when called
function bunIterable(init: any): any {
  return {
    [$Symbol.asyncIterator]() {
      const it = $apply(init[$Symbol.asyncIterator], init, []);
      if (!isObject(it)) return it;
      void it.next;
      return {
        next: (...a: any[]) => $apply(it.next, it, a),
        get return() { const f = it.return; return f === undefined || f === null ? f : (...a: any[]) => $apply(f, it, a); },
        get throw() { const f = it.throw; return f === undefined || f === null ? f : (...a: any[]) => $apply(f, it, a); },
      };
    },
  };
}

// bunMimeType: Bun's table names a few types with their charset (MimeType.json, .html, .text, .css, .javascript), and a Blob made
// from a response's Content-Type of one of them has it (client-fetch.test.ts); other types as they are
// JS11.4 F2: the table goes by the essence alone, the parameters dropped (fetch.test.ts, "should have expected content type": a
// Content-Type of text/html; charset=utf-8 is text/html;charset=utf-8, multipart/form-data;boundary=boundary as it is), and
// application/geo+json is the table's json
function bunMimeType(t: string): string {
  if (!bunSpelling) return t;
  const m = /^(application\/(?:json|geo\+json)|text\/(?:html|plain|css|javascript))(?:;|$)/.exec(t);
  if (m === null) return t;
  return (m[1] === "application/geo+json" ? "application/json" : m[1]) + ";charset=utf-8";
}

// extractBody: BodyInit's body and its Content-Type (null: none)
function extractBody(init: any, keepalive = false): [any, string | null] {
  if (typeof init === "string") return [bodyFromBytes(utf8Encode(init)), textPlainType];
  if (isBlob(init)) {
    const b = blobOf(init);
    // a host's file-backed Blob (Bun.file) marks the body as a file's (a server's static route makes it no ETag); its bytes are
    // the file's when the body is read, not when it is made (body-clone.test.ts, "both bodies see a file that grew")
    const body = b.file ? fileBody(b, init) : bodyFromBytes(b.bytes);
    return [body, b.type === "" ? null : b.type];
  }
  // Bun's: Bun.stdin as a body is read from the standard input when the body is, a stream (teed by a clone: both bodies see it all)
  if (bunSpelling && isObject(init) && !isBlob(init) && init === (host.global as any).Bun?.stdin && typeof init.stream === "function") {
    let reader: any = null;
    const lazy = new ReadableStream({
      pull(c: any) {
        if (reader === null) reader = init.stream().getReader();
        return then(reader.read(), (r: any) => { if (r.done) c.close(); else c.enqueue(r.value); });
      },
    }, { highWaterMark: 0 });
    return [bodyFromStream(rsSlot.get(lazy)), null];
  }
  if (isBufferSource(init)) return [bodyFromBytes(bytesCopy(init)), null];
  // Bun's: a SharedArrayBuffer is a body of its bytes (body.test.ts, "SharedArrayBuffer")
  if (bunSpelling && typeof SharedArrayBuffer === "function" && init instanceof SharedArrayBuffer) return [bodyFromBytes(new $Uint8Array(new $Uint8Array(init))), null];
  if (isObject(init) && formDataSlot.has(init)) {
    // Bun (WebKit) writes "----WebKitFormBoundary" and 16 random bytes in 32 lowercase hex digits (form-data-set-append.test.js)
    const boundary = (bunSpelling ? "----WebKitFormBoundary" : "----ArbaceFormBoundary") + Array.from(native.random(bunSpelling ? 16 : 8), (x: number) => (x < 16 ? "0" : "") + x.toString(16)).join("");
    return [bodyFromBytes(serializeMultipart(formDataSlot.get(init).list, boundary)), "multipart/form-data; boundary=" + boundary];
  }
  if (isObject(init) && paramsSlot.has(init)) {
    return [bodyFromBytes(utf8Encode(formURLEncodedSerialize(paramsSlot.get(init).list))), "application/x-www-form-urlencoded;charset=UTF-8"];
  }
  if (isObject(init) && rsSlot.has(init)) {
    const s = rsSlot.get(init);
    if (keepalive) throw new $TypeError(bunSpelling ? "keepalive" : "A keepalive request cannot have a ReadableStream body");
    if (s.disturbed || isReadableStreamLocked(s)) throw new $TypeError(bunSpelling ? "Body object should not be disturbed or locked" : "The ReadableStream body is disturbed or locked");
    const sb = bodyFromStream(s);
    // a stream a Blob made (Blob.stream(), a Bun.file's) keeps that Blob behind it: its type is the body's
    const srcBlob = streamSources.get(init);
    if (srcBlob !== undefined) sb.streamSrc = srcBlob;
    return [sb, null];
  }
  // Bun's: an async generator function is the body of the iterable it makes (async-iterator-stream.test.ts)
  if (bunSpelling && typeof init === "function" && Object.getPrototypeOf(init) === asyncGeneratorFunctionProto) init = { [$Symbol.asyncIterator]: init };
  // an async iterable (Bun's extension: a body of an async generator)
  if (isObject(init) && typeof init[$Symbol.asyncIterator] === "function") {
    return [bodyFromStream(readableStreamFromIterable(bunIterable(init), true)), null];
  }
  return [bodyFromBytes(utf8Encode(toUSVString(init))), textPlainType];
}

// bodyUsedError: the TypeError of a body read twice (Bun's code ERR_BODY_ALREADY_USED on it)
function bodyUsedError(): any {
  const e: any = new $TypeError("Body already used");
  if (bunSpelling) e.code = "ERR_BODY_ALREADY_USED";
  return e;
}

// consumeBody: the body's bytes (an empty array for none), a promise; a TypeError's rejection when it was used
function consumeBody(b: any, what: string): any {
  if (b === null) return resolvedWith(new $Uint8Array(0));
  if (bodyUsed(b) && !faults.has("body-twice")) return rejectedWith(bodyUsedError());
  if (b.stream === null) {
    if (!faults.has("body-twice")) b.used = true;
    // a file's body is read when it is asked, as the file reads: what it cannot read (a directory, a descriptor not open) rejects
    if (b.file && b.src !== undefined) {
      const rd = b.src[fileReadKey];
      if (typeof rd === "function") {
        let got: any;
        try {
          got = $apply(rd, b.src, []);
        } catch (e) {
          return rejectedWith(e);
        }
        if (got !== null && got !== undefined) return resolvedWith(got);
      }
    }
    // a fresh copy: what the reader gets is not shared with the body's source (a Blob, a clone)
    return resolvedWith(b.bytes.slice());
  }
  if (isReadableStreamLocked(b.stream)) return rejectedWith(new $TypeError("ReadableStream is locked"));
  // a stream its host can hand over whole (a fetched body of a known length, wholeBody): its queued chunks and the rest in
  // one buffer, the stream left as a consumer leaves it (disturbed, locked, closed at its end)
  // the deliberate fault fetch-body-whole-off (a control's): the chunks collected and joined as any stream's
  const take = faults.has("fetch-body-whole-off") ? undefined : wholeReaders.get(b.stream);
  if (take !== undefined && b.stream.state === "readable" && !b.stream.disturbed && b.stream.controller && Array.isArray(b.stream.controller.queue)) {
    const c = b.stream.controller;
    const queue = c.queue, size = c.queueTotalSize;
    resetQueue(c);
    const p = take(queue.map((q: any) => q.value));
    if (p !== undefined) {
      wholeReaders.delete(b.stream);
      acquireReadableStreamDefaultReader(b.stream);
      b.stream.disturbed = true;
      return p;
    }
    c.queue = queue;
    c.queueTotalSize = size;
  }
  return readAllBytes(b.stream, bunSpelling && what === "text");
}

// wholeReaders: a stream's host reading of the whole body (fetchSeam.wholeBody): take(chunks queued) is a promise of every
// byte in one Uint8Array, or undefined when it cannot take it
const wholeReaders = new WeakMap<object, (prefix: Uint8Array[]) => any>();

function cloneBody(b: any): any {
  if (b === null) return null;
  // Bun's: a clone takes an unread stream its bytes stand behind (a body's own, made when .body was asked) by its bytes, the
  // stream left as a consumer leaves it (closed, disturbed, locked) and both bodies their bytes again (JS11.4 QD; body.test.ts,
  // "clone() takes an unread native stream's content")
  if (bunSpelling && b.stream !== null && !b.file) {
    const taken = blobStreamTake(b.stream.obj);
    if (taken !== undefined) {
      acquireReadableStreamDefaultReader(b.stream);
      b.stream = null;
      b.bytes = taken;
    }
  }
  if (b.stream === null) {
    // a file's body stays the file's: the clone reads the file when it is read, as the original does
    if (b.file && b.src !== undefined && typeof b.src.name !== "number") return fileBody(blobOf(b.src), b.src);
    if (!b.file || b.src === undefined) {
      const c = bodyFromBytes(b.bytes);
      if (b.file) c.file = true;
      return c;
    }
    // a descriptor's file shares one offset: a read of the one is the other's loss, so its body is one stream, teed (an error it
    // gives, an EISDIR or an EBADF, errors both)
    b.stream = rsSlot.get(b.src.stream());
  }
  const [s1, s2] = readableStreamTee(b.stream, true);
  b.stream = s1;
  const c = bodyFromStream(s2);
  if (b.streamSrc !== undefined) c.streamSrc = b.streamSrc;
  if (b.src !== undefined) c.src = b.src;
  return c;
}

function mimeEssence(type: string | null): string {
  return (type || "").split(";")[0].trim().toLowerCase();
}

// textStream (Bun's, JS11.4d): the body as a stream of strings, decoded as text() decodes (UTF-8, a leading BOM dropped,
// invalid sequences replaced, a split sequence joined), the body used and its stream locked at once and released at the end;
// a chunk that is not a buffer source errors it and cancels the source. A chain of them reads, closes and cancels link by
// link through teeStep, without recursing through the chain.
function bodyTextStream(b: any): any {
  if (bodyUsed(b)) throw new $TypeError("Body already used");
  if (b !== null && b.stream !== null && isReadableStreamLocked(b.stream)) throw new $TypeError("ReadableStream is locked");
  if (b === null) {
    const empty = createReadableStream(() => undefined, () => resolvedWith(undefined), () => resolvedWith(undefined), 0);
    readableStreamDefaultControllerClose(empty.controller);
    return empty.obj;
  }
  const reader = acquireReadableStreamDefaultReader(bodyStream(b));
  b.used = true;
  let dec: any = null;
  let out: any = null;
  let done = false;
  const end = () => {
    if (done) return;
    done = true;
    readableStreamDefaultReaderRelease(reader);
  };
  const live = () => !done && readableStreamDefaultControllerCanCloseOrEnqueue(out.controller);
  const pull = (): any => {
    const p = cap();
    const step = () => readableStreamDefaultReaderRead(reader, {
      chunk: (chunk: any) => {
        if (!live()) return p.resolve(undefined);
        if (!isBufferSource(chunk)) {
          const e = new $TypeError("The body's stream gave a chunk that is not a BufferSource");
          readableStreamDefaultControllerError(out.controller, e);
          const r = readableStreamReaderGenericCancel(reader, e);
          end();
          markHandled(r);
          p.resolve(undefined);
          return;
        }
        const u = (isArrayBuffer(chunk) ? isDetached(chunk) : isDetached(viewBuffer(chunk))) ? new $Uint8Array(0) : bytesCopy(chunk);
        if (dec === null) dec = new TextDecoder();
        const t = dec.decode(u, { stream: true });
        if (t === "") {
          teeStep(step);
          return;
        }
        readableStreamDefaultControllerEnqueue(out.controller, t);
        p.resolve(undefined);
      },
      close: () => teeStep(() => {
        if (!live()) return p.resolve(undefined);
        const t = dec === null ? "" : dec.decode();
        if (t !== "") readableStreamDefaultControllerEnqueue(out.controller, t);
        readableStreamDefaultControllerClose(out.controller);
        end();
        p.resolve(undefined);
      }),
      error: (e: any) => teeStep(() => {
        if (!live()) return p.resolve(undefined);
        readableStreamDefaultControllerError(out.controller, e);
        end();
        p.resolve(undefined);
      }),
    });
    teeStep(step);
    return p.promise;
  };
  const cancel = (reason: any) => {
    const p = cap();
    teeStep(() => {
      if (done) return p.resolve(undefined);
      done = true;
      const r = readableStreamReaderGenericCancel(reader, reason);
      readableStreamDefaultReaderRelease(reader);
      p.resolve(r);
    });
    return p.promise;
  };
  out = createReadableStream(() => undefined, pull, cancel, 0);
  return out.obj;
}

function bodyMixin(C: any, name: string, slot: WeakMap<object, any>) {
  const rec = (self: any) => {
    const r = slot.get(self);
    if (!r) illegal(name);
    return r;
  };
  const consume = (self: any, what: string, f: (bytes: Uint8Array, r: any) => any) => {
    const r = slot.get(self);
    if (!r) return rejectedWith(new $TypeError("Illegal invocation: not a " + name));
    return then(consumeBody(r.body, what), (bytes: Uint8Array) => {
      const over = overLimit(bytes.length, what);
      if (over !== undefined) throw over;
      return f(bytes, r);
    });
  };
  const methods: Record<string, any> = {
    arrayBuffer() {
      return consume(this, "arrayBuffer", (b) => (b.byteOffset === 0 && b.byteLength === b.buffer.byteLength ? b.buffer : b.slice().buffer));
    },
    blob() {
      return consume(this, "blob", (b, r) => newBlob(b, bunMimeType(normalizeBlobType(headerListGet(r.headers.list, "content-type") || bodyStreamType(r.body)))));
    },
    bytes() {
      return consume(this, "bytes", (b) => b);
    },
    formData() {
      return consume(this, "formData", (b, r) => parseFormData(b, headerListGet(r.headers.list, "content-type")));
    },
    json() {
      return consume(this, "json", (b) => JSON.parse(utf8Decode(b)));
    },
    text() {
      return consume(this, "text", (b) => (typeof b === "string" ? b : utf8Decode(b)));
    },
  };
  for (const k of Object.keys(methods)) {
    $defineProperty(C.prototype, k, { value: methods[k], writable: true, enumerable: true, configurable: true });
  }
  if (bunSpelling) {
    $defineProperty(C.prototype, "textStream", {
      value: function textStream(this: any) {
        return bodyTextStream(rec(this).body);
      },
      writable: true, enumerable: true, configurable: true,
    });
  }
  $defineProperty(C.prototype, "body", {
    get(this: any) {
      const r = rec(this);
      return r.body === null ? null : bodyStream(r.body).obj;
    },
    enumerable: true, configurable: true,
  });
  $defineProperty(C.prototype, "bodyUsed", {
    get(this: any) {
      return bodyUsed(rec(this).body);
    },
    enumerable: true, configurable: true,
  });
}

// ---- multipart/form-data and FormData

function escapeMultipartName(s: string): string {
  return s.replace(/\n/g, "%0A").replace(/\r/g, "%0D").replace(/"/g, "%22");
}

function serializeMultipart(list: [string, any][], boundary: string): Uint8Array {
  const parts: Uint8Array[] = [];
  for (const [name, value] of list) {
    let head = "--" + boundary + "\r\nContent-Disposition: form-data; name=\"" + escapeMultipartName(name.replace(/\r\n|\r|\n/g, "\r\n")) + "\"";
    if (typeof value === "string") {
      parts.push(utf8Encode(head + "\r\n\r\n" + value.replace(/\r\n|\r|\n/g, "\r\n") + "\r\n"));
    } else {
      const b = blobOf(value);
      head += "; filename=\"" + escapeMultipartName(b.name) + "\"\r\nContent-Type: " + (b.type || "application/octet-stream") + "\r\n\r\n";
      parts.push(utf8Encode(head), b.bytes, utf8Encode("\r\n"));
    }
  }
  parts.push(utf8Encode("--" + boundary + "--\r\n"));
  return concatBytes(parts);
}

function indexOfBytes(h: Uint8Array, n: Uint8Array, from: number): number {
  outer: for (let i = from; i + n.length <= h.length; i++) {
    for (let j = 0; j < n.length; j++) if (h[i + j] !== n[j]) continue outer;
    return i;
  }
  return -1;
}

// formDataError: a body that is no form's, a TypeError (Bun's code ERR_FORMDATA_PARSE_ERROR on it)
function formDataError(msg: string): any {
  const e: any = new $TypeError(msg);
  if (bunSpelling) e.code = "ERR_FORMDATA_PARSE_ERROR";
  return e;
}

function parseFormData(b: Uint8Array, type: string | null): any {
  const essence = mimeEssence(type);
  const fd = new FormData();
  const list = formDataSlot.get(fd).list;
  if (essence === "application/x-www-form-urlencoded") {
    for (const [k, v] of formURLEncodedParse(utf8Decode(b))) list.push([k, v]);
    return fd;
  }
  if (essence !== "multipart/form-data") throw formDataError("Failed to parse body as FormData.");
  const m = /;\s*boundary=("([^"]*)"|[^;]*)/i.exec(type as string);
  if (!m) throw formDataError("Failed to parse body as FormData: no boundary");
  const boundary = utf8Encode("--" + (m[2] !== undefined ? m[2] : m[1].trim()));
  let pos = indexOfBytes(b, boundary, 0);
  if (pos < 0) throw formDataError(bunSpelling ? "FormData parse error missing final boundary" : "Failed to parse body as FormData.");
  const crlf2 = new $Uint8Array([13, 10, 13, 10]);
  for (;;) {
    pos += boundary.length;
    if (b[pos] === 45 && b[pos + 1] === 45) break;
    if (b[pos] === 13 && b[pos + 1] === 10) pos += 2;
    else throw formDataError("Failed to parse body as FormData.");
    const he = indexOfBytes(b, crlf2, pos);
    if (he < 0) throw formDataError("Failed to parse body as FormData.");
    const head = utf8Decode(b.subarray(pos, he));
    const next = indexOfBytes(b, concatBytes([new $Uint8Array([13, 10]), boundary]), he + 4);
    if (next < 0) throw formDataError("Failed to parse body as FormData.");
    const content = b.slice(he + 4, next);
    let name: string | null = null, filename: string | null = null, ctype = "";
    for (const line of head.split("\r\n")) {
      const i = line.indexOf(":");
      if (i < 0) continue;
      const k = line.slice(0, i).trim().toLowerCase(), v = line.slice(i + 1).trim();
      if (k === "content-disposition") {
        const nm = /(?:^|;)\s*name="([^"]*)"/i.exec(v) || /(?:^|;)\s*name=([^;]*)/i.exec(v);
        if (nm) name = nm[1];
        const fn = /;\s*filename="([^"]*)"/i.exec(v) || /;\s*filename=([^;]*)/i.exec(v);
        if (fn) filename = fn[1];
      } else if (k === "content-type") {
        ctype = v;
      }
    }
    if (name === null) throw formDataError("Failed to parse body as FormData: a part has no name");
    const unescape = (s: string) => s.replace(/%0A/gi, "\n").replace(/%0D/gi, "\r").replace(/%22/g, "\"");
    if (filename !== null) list.push([unescape(name), newFile(content, unescape(filename), normalizeBlobType(ctype, false), Date.now())]);
    else list.push([unescape(name), utf8Decode(content)]);
    pos = next + 2;
  }
  return fd;
}

const formDataSlot = new WeakMap<object, any>();

function formDataOf(o: any): any {
  const f = formDataSlot.get(o);
  if (!f) illegal("FormData");
  return f;
}

function formDataEntry(name: any, value: any, filename: any, argc: number): [string, any] {
  const n = toUSVString(name);
  if (isBlob(value)) {
    const b = blobOf(value);
    let fname = b.name !== undefined ? b.name : "blob";
    if (argc > 2 && filename !== undefined) fname = toUSVString(filename);
    if (b.name === undefined || (argc > 2 && filename !== undefined)) {
      return [n, newFile(b.bytes, fname, b.type, b.name !== undefined ? b.lastModified : Date.now())];
    }
    return [n, value];
  }
  if (argc > 2) throw new $TypeError("Failed to execute 'append' on 'FormData': parameter 2 is not of type 'Blob'.");
  return [n, toUSVString(value)];
}

class FormData {
  constructor(form: any = undefined) {
    if (form !== undefined) throw new $TypeError("Failed to construct 'FormData': parameter 1 is not of type 'HTMLFormElement'.");
    formDataSlot.set(this, { list: [] as [string, any][] });
  }
  append(name: any, value: any, filename: any = undefined) {
    if (arguments.length < 2) throw new $TypeError("Failed to execute 'append' on 'FormData': 2 arguments required, but only " + arguments.length + " present.");
    formDataOf(this).list.push(formDataEntry(name, value, filename, arguments.length));
  }
  delete(name: any) {
    const f = formDataOf(this);
    const n = toUSVString(name);
    f.list = f.list.filter(([k]: [string, any]) => k !== n);
  }
  get(name: any) {
    const n = toUSVString(name);
    const e = formDataOf(this).list.find(([k]: [string, any]) => k === n);
    return e ? e[1] : null;
  }
  getAll(name: any) {
    const n = toUSVString(name);
    return formDataOf(this).list.filter(([k]: [string, any]) => k === n).map(([, v]: [string, any]) => v);
  }
  has(name: any) {
    const n = toUSVString(name);
    return formDataOf(this).list.some(([k]: [string, any]) => k === n);
  }
  set(name: any, value: any, filename: any = undefined) {
    if (arguments.length < 2) throw new $TypeError("Failed to execute 'set' on 'FormData': 2 arguments required, but only " + arguments.length + " present.");
    const f = formDataOf(this);
    const e = formDataEntry(name, value, filename, arguments.length);
    const i = f.list.findIndex(([k]: [string, any]) => k === e[0]);
    if (i < 0) f.list.push(e);
    else {
      f.list[i] = e;
      f.list = f.list.filter(([k]: [string, any], j: number) => j <= i || k !== e[0]);
    }
  }
  forEach(callback: any, thisArg: any = undefined) {
    const f = formDataOf(this);
    if (typeof callback !== "function") throw new $TypeError("Failed to execute 'forEach' on 'FormData': parameter 1 is not of type 'Function'.");
    for (let i = 0; i < f.list.length; i++) $apply(callback, thisArg, [f.list[i][1], f.list[i][0], this]);
  }
  entries() {
    return pairIterator(this, formDataOf(this), "entries", "FormData Iterator");
  }
  keys() {
    return pairIterator(this, formDataOf(this), "keys", "FormData Iterator");
  }
  values() {
    return pairIterator(this, formDataOf(this), "values", "FormData Iterator");
  }
}
$defineProperty(FormData.prototype, $Symbol.iterator, { value: FormData.prototype.entries, writable: true, configurable: true });
idlEnumerable(FormData);
setToStringTag(FormData, "FormData");

// Bun's FormData extensions (the Bun host's alone; JS10.16, streams.test.js' readableStreamToFormData rows): toJSON, an object
// of the entries (a repeated name an array of its values), and FormData.from(data, boundary), data a string, a Blob or a buffer
// source parsed as multipart/form-data with that boundary (none: URL-encoded)
if (bunSpelling) {
  $defineProperty(FormData.prototype, "toJSON", {
    value: function toJSON(this: any) {
      const out: any = {};
      for (const [k, v] of formDataOf(this).list) {
        if (!Object.prototype.hasOwnProperty.call(out, k)) out[k] = v;
        else if (Array.isArray(out[k])) out[k].push(v);
        else out[k] = [out[k], v];
      }
      return out;
    },
    writable: true, configurable: true,
  });
  $defineProperty(FormData, "from", {
    value: function from(data: any, boundary: any = undefined) {
      const bytes = typeof data === "string" ? utf8Encode(data) : isBlob(data) ? blobBytes(data) : isBufferSource(data) ? bytesCopy(data) : utf8Encode(toUSVString(data));
      if (boundary === undefined || boundary === null) return parseFormData(bytes, "application/x-www-form-urlencoded");
      const b = isBufferSource(boundary) ? utf8Decode(bytesCopy(boundary)) : toUSVString(boundary);
      return parseFormData(bytes, "multipart/form-data; boundary=" + b);
    },
    writable: true, configurable: true,
  });
}

// ---- Response

const responseSlot = new WeakMap<object, any>();
const nullBodyStatus = [101, 103, 204, 205, 304];
const redirectStatus = [301, 302, 303, 307, 308];

// textType is the entry of the headers that a response's text body gave it (null: none). The headers of Bun's Response do not
// hold a text's type (a Blob's they do); a print leaves the entry out (99-install.ts)
function newResponseRecord(obj: any): any {
  const r = { type: "default", urlList: [] as string[], status: 200, statusText: "", headers: null as any, body: null as any, headersObj: null as any, aborted: false, textType: null as any };
  responseSlot.set(obj, r);
  return r;
}

function initializeResponse(r: any, init: any, body: [any, string | null] | null) {
  const status = init.status === undefined ? 200 : Number(init.status);
  // Bun's takes 101 too, alone of the 1xx (its server writes it as the response, JS11.4 QB1); the standard's range starts at 200
  if (!(bunSpelling && status === 101) && (!Number.isInteger(status) || status < 200 || status > 599)) {
    if (bunSpelling) throw new $RangeError("The status provided (" + String(init.status) + ") must be 101 or in the range of [200, 599]");
    throw new $RangeError("Failed to construct 'Response': The status provided (" + init.status + ") is outside the range [200, 599].");
  }
  const statusText = init.statusText === undefined ? "" : toByteString(init.statusText);
  if (/[\r\n]/.test(statusText)) throw new $TypeError("Failed to construct 'Response': Invalid statusText");
  r.status = status;
  r.statusText = statusText;
  if (init.headers !== undefined) fillHeaders(r.headers, init.headers);
  if (body !== null) {
    // Bun takes a body with a null body status (204, 205, 304), which its server never writes (serve.test.ts's "does not write
    // body bytes for null body statuses"); the standard refuses it
    if (nullBodyStatus.includes(status) && !bunSpelling) throw new $TypeError("Response with null body status cannot have body");
    r.body = body[0];
    if (body[1] !== null && headerListGet(r.headers.list, "content-type") === null) r.headers.list.push(r.textType = ["content-type", body[1]]);
  }
}

class Response {
  constructor(body: any = null, init: any = undefined) {
    if (init !== undefined && init !== null && !isObject(init)) throw new $TypeError("Failed to construct 'Response': The provided value is not of type 'ResponseInit'.");
    const r = newResponseRecord(this);
    r.headersObj = newHeaders([], "response");
    r.headers = headersSlot.get(r.headersObj);
    initializeResponse(r, init || {}, body === null || body === undefined ? null : extractBody(body));
    if (typeof body !== "string" || !bunSpelling || faults.has("response-text-type-listed")) r.textType = null;
  }
  static error() {
    const o = Object.create(Response.prototype);
    const r = newResponseRecord(o);
    r.type = "error";
    r.status = 0;
    r.headersObj = newHeaders([], "immutable");
    r.headers = headersSlot.get(r.headersObj);
    return o;
  }
  static redirect(url: any, status: any = 302) {
    const given = toUSVString(url);
    const parsed = parseURL(given, host.baseURL ? host.baseURL() : null);
    if (parsed === null && !bunSpelling) throw new $TypeError("Failed to execute 'redirect' on 'Response': Invalid URL");
    if (parsed === null && /[^\x00-\xff]|[\0\r\n]/.test(given)) throw new $TypeError("Header 'Location' has invalid value");
    // Bun takes a ResponseInit as the second argument too, and keeps 302 for one neither a number nor an object
    const st = !bunSpelling ? Number(status) : typeof status === "number" ? status : isObject(status) ? (status.status === undefined ? 302 : Number(status.status)) : 302;
    if (!redirectStatus.includes(st)) throw new $RangeError("Failed to execute 'redirect' on 'Response': Invalid status code");
    const o = Object.create(Response.prototype);
    const r = newResponseRecord(o);
    r.status = st;
    const loc = parsed === null ? given : serializeURL(parsed);
    r.headersObj = newHeaders([["location", loc]], "immutable");
    r.headers = headersSlot.get(r.headersObj);
    // Bun's ResponseInit (JS11.4 F2; fetch.test.ts, "Response.redirect supports headers"): its headers and statusText kept, the
    // Location the URL's whatever the headers name
    if (bunSpelling && isObject(status)) {
      r.headers.list.length = 0;
      r.headers.guard = "response";
      if (status.headers !== undefined) fillHeaders(r.headers, status.headers);
      r.headers.guard = "immutable";
      headerListSet(r.headers.list, "location", loc);
      if (status.statusText !== undefined) r.statusText = toByteString(status.statusText);
    }
    return o;
  }
  static json(data: any, init: any = undefined) {
    // Bun's (JS11.4 F2; fetch.test.ts, "Response.json"): no argument is an empty body; undefined, a symbol or a function at the top
    // refused by name and a BigInt with Node's message (JSON.stringify would give undefined or JSC's words); a number for init is
    // the status, unchecked (an int32 clamped to 0..65535)
    if (bunSpelling && arguments.length > 0) {
      if (data === undefined || typeof data === "symbol" || typeof data === "function") throw new $TypeError("Value is not JSON serializable");
      if (typeof data === "bigint") throw new $TypeError("Do not know how to serialize a BigInt");
    }
    const text = bunSpelling && arguments.length === 0 ? "" : JSON.stringify(data);
    if (text === undefined) throw new $TypeError("Failed to execute 'json' on 'Response': The data is not JSON-serializable");
    const o = Object.create(Response.prototype);
    const r = newResponseRecord(o);
    r.headersObj = newHeaders([], "response");
    r.headers = headersSlot.get(r.headersObj);
    initializeResponse(r, isObject(init) ? init : {}, [bodyFromBytes(utf8Encode(text)), jsonType]);
    r.textType = null;
    if (bunSpelling && typeof init === "number") r.status = Math.max(0, Math.min(65535, init | 0));
    return o;
  }
  get type() { return responseOf(this).type; }
  get url() {
    const l = responseOf(this).urlList;
    return l.length === 0 ? "" : l[l.length - 1].replace(/#.*$/, "");
  }
  get redirected() { return responseOf(this).urlList.length > 1; }
  get status() { return responseOf(this).status; }
  get ok() {
    const s = responseOf(this).status;
    return s >= 200 && s <= 299;
  }
  get statusText() { return responseOf(this).statusText; }
  get headers() { return responseOf(this).headersObj; }
  clone() {
    const r = responseOf(this);
    if (bodyUsed(r.body) || (r.body && r.body.stream && isReadableStreamLocked(r.body.stream))) throw new $TypeError(bunSpelling ? "Body is disturbed or locked" : "Response.clone: Body has already been consumed.");
    const o = Object.create(Object.getPrototypeOf(this));
    const c = newResponseRecord(o);
    c.type = r.type;
    c.urlList = r.urlList.slice();
    c.status = r.status;
    c.statusText = r.statusText;
    c.headersObj = newHeaders(r.headers.list.map((x: any) => x.slice()), r.headers.guard);
    c.headers = headersSlot.get(c.headersObj);
    c.textType = c.headers.list[r.headers.list.indexOf(r.textType)] ?? null;
    c.body = cloneBody(r.body);
    return o;
  }
}
function responseOf(o: any): any {
  const r = responseSlot.get(o);
  if (!r) illegal("Response");
  return r;
}
bodyMixin(Response, "Response", responseSlot);
// Bun's Blob extensions (the Bun host's alone; JS11.4f, utf8-bom.test.ts' rows): json() and formData(), the blob's bytes read
// as a Response's body whose Content-Type is the blob's type
if (bunSpelling) {
  const blobBody = (b: any) => new Response(b, { headers: { "content-type": blobOf(b).type } });
  $defineProperty(Blob.prototype, "json", {
    value: { json(this: any) {
      // a UTF-16LE byte order mark (FF FE): the rest is read as UTF-16LE code units, a trailing odd byte dropped, as Bun's text() reads
      // it (a byte at a time: the blob's bytes may sit at an odd offset of their buffer)
      const bytes = blobOf(this).bytes;
      if (bytes.length >= 2 && bytes[0] === 0xff && bytes[1] === 0xfe) {
        try {
          let text = "";
          for (let i = 2; i + 1 < bytes.length; i += 4096) {
            const end = Math.min(i + 4096, bytes.length - 1);
            const units: number[] = [];
            for (let j = i; j + 1 <= end; j += 2) units.push(bytes[j] | (bytes[j + 1] << 8));
            text += $String.fromCharCode(...units);
          }
          return resolvedWith(JSON.parse(text));
        } catch (e) {
          return rejectedWith(e);
        }
      }
      return blobBody(this).json();
    } }.json,
    writable: true, configurable: true,
  });
  $defineProperty(Blob.prototype, "formData", {
    value: { formData(this: any) { return blobBody(this).formData(); } }.formData,
    writable: true, configurable: true,
  });
}
idlEnumerable(Response);
setToStringTag(Response, "Response");

// ---- Request

const requestSlot = new WeakMap<object, any>();

function requestOf(o: any): any {
  const r = requestSlot.get(o);
  if (!r) illegal("Request");
  return r;
}

const requestEnums: Record<string, string[]> = {
  mode: ["navigate", "same-origin", "no-cors", "cors"],
  credentials: ["omit", "same-origin", "include"],
  cache: ["default", "no-store", "reload", "no-cache", "force-cache", "only-if-cached"],
  redirect: ["follow", "error", "manual"],
  referrerPolicy: ["", "no-referrer", "no-referrer-when-downgrade", "same-origin", "origin", "strict-origin", "origin-when-cross-origin", "strict-origin-when-cross-origin", "unsafe-url"],
  priority: ["high", "low", "auto"],
  duplex: ["half"],
};

class Request {
  constructor(input: any, init: any = undefined) {
    if (arguments.length === 0) throw new $TypeError("Failed to construct 'Request': 1 argument required, but only 0 present.");
    // Bun's: a RequestInit holding its url as the input (new Request({ url, method, body, headers })), the init's members over it
    let fromOne = false;
    if (bunSpelling && isObject(input) && !requestSlot.has(input) && !responseSlot.has(input) && typeof input.url === "string") {
      fromOne = true;
      if (init !== undefined && init !== null && !isObject(init)) throw new $TypeError("Failed to construct 'Request': The provided value is not of type 'RequestInit'.");
      init = { ...input, ...(init || {}) };
      input = input.url;
    }
    if (init !== undefined && init !== null && !isObject(init)) throw new $TypeError("Failed to construct 'Request': The provided value is not of type 'RequestInit'.");
    const o = init || {};
    // the init's signal converted first (WebIDL converts the RequestInit before the algorithm; Bun's leaks-test.test.ts builds a
    // thousand requests with a Symbol for signal, each over a 35 KB URL and a 16 MiB body, that must fail before any of that is read)
    const sigv = o.signal;
    if (sigv !== undefined && sigv !== null && !isAbortSignal(sigv)) throw new $TypeError("Failed to construct 'Request': member signal is not of type AbortSignal.");
    let req: any;
    let signal: any = null;
    let inputBody: any = null;
    const inputRec = isObject(input) ? requestSlot.get(input) : undefined;
    if (inputRec === undefined) {
      const s = toUSVString(input);
      const parsed = parseURL(s, host.baseURL ? host.baseURL() : null);
      if (parsed === null) throw new $TypeError("Failed to construct 'Request': Invalid URL \"" + s + "\"");
      // Bun's Request takes a URL with credentials (JS11.4 F2; fetch.test.ts, "URL userinfo is sent as Basic credentials"): its
      // fetch sends them as Basic and never on the request line
      if ((parsed.username !== "" || parsed.password !== "") && !bunSpelling) throw new $TypeError("Failed to construct 'Request': Request cannot be constructed from a URL that includes credentials: " + s);
      req = { method: "GET", url: serializeURL(parsed), headers: [], mode: "cors", credentials: "same-origin", cache: "default", redirect: "follow", referrer: "about:client", referrerPolicy: "", integrity: "", keepalive: false, destination: "", priority: "auto", duplex: "half" };
    } else {
      req = { ...inputRec.req, headers: inputRec.headers.list.map((x: any) => x.slice()) };
      signal = inputRec.signalObj;
      inputBody = inputRec.body;
      // Bun's: a subclass's Request is read through its url, method and headers as the subclass answers them (JS11.4k; Bun's
      // test/js/web/request/request-subclass.test.ts, its issue 4718), the headers' names and values checked as a Headers' are
      if (bunSpelling && Object.getPrototypeOf(input) !== Request.prototype) {
        const u = input.url;
        if (typeof u === "string" && u !== req.url) {
          const p = parseURL(u, host.baseURL ? host.baseURL() : null);
          if (p === null) throw new $TypeError("Failed to construct 'Request': Invalid URL \"" + u + "\"");
          req.url = serializeURL(p);
        }
        const m = input.method;
        if (typeof m === "string" && m !== req.method) req.method = m;
        const h = input.headers;
        if (isObject(h) && !(headersSlot.has(h) && headersSlot.get(h) === inputRec.headers)) {
          const t = { list: [] as [string, string][], guard: "request" };
          fillHeaders(t, h);
          req.headers = t.list;
        }
      }
    }
    if (o.window !== undefined && o.window !== null) throw new $TypeError("Failed to construct 'Request': 'window' must be null");
    if (o.referrer !== undefined) {
      const ref = toUSVString(o.referrer);
      if (ref === "") req.referrer = "no-referrer";
      else {
        const p = parseURL(ref, host.baseURL ? host.baseURL() : null);
        if (p === null) throw new $TypeError("Failed to construct 'Request': Invalid referrer URL");
        req.referrer = serializeURL(p);
      }
    }
    for (const k of Object.keys(requestEnums)) {
      if (o[k] !== undefined) {
        const v = toDOMString(o[k]);
        if (!requestEnums[k].includes(v)) throw new $TypeError("Failed to construct 'Request': The provided value '" + v + "' is not a valid enum value of type Request" + k[0].toUpperCase() + k.slice(1) + ".");
        req[k] = v;
      }
    }
    if (req.mode === "navigate") req.mode = "same-origin";
    if (o.integrity !== undefined) req.integrity = toDOMString(o.integrity);
    if (o.keepalive !== undefined) req.keepalive = !!o.keepalive;
    if (o.method !== undefined) {
      const m = toByteString(o.method);
      if (!headerNameRe.test(m)) throw new $TypeError("Failed to construct 'Request': '" + m + "' is not a valid HTTP method.");
      const up = m.toUpperCase();
      if (["CONNECT", "TRACE", "TRACK"].includes(up)) throw new $TypeError("Failed to construct 'Request': '" + m + "' HTTP method is unsupported.");
      req.method = ["DELETE", "GET", "HEAD", "OPTIONS", "POST", "PUT"].includes(up) ? up : m;
    }
    // the standard's step 27: a present signal replaces the input's, null among them (a request of no signal of its own)
    if (sigv === null) signal = null;
    else if (sigv !== undefined) signal = sigv;
    const r = { req, headers: null as any, headersObj: null as any, body: null as any, signalObj: null as any };
    requestSlot.set(this, r);
    r.signalObj = signal === null ? newSignal() : AbortSignal.any([signal]);
    r.headersObj = newHeaders([], "request");
    r.headers = headersSlot.get(r.headersObj);
    if (o.headers !== undefined) fillHeaders(r.headers, o.headers);
    else r.headers.list = req.headers;
    let initBody = o.body;
    // Bun accepts a Response as the init (a Request's body is moved to the new one, as the standard has it): its body is copied (teed), the source left readable (body-clone.test.ts)
    let initCopy: any = null;
    if (bunSpelling && isObject(o) && responseSlot.has(o)) {
      const rec = responseOf(o);
      initBody = undefined;
      if (rec.body !== null) {
        if (bodyUsed(rec.body) || (rec.body.stream && isReadableStreamLocked(rec.body.stream))) throw new $TypeError("Failed to construct 'Request': Cannot construct a Request with a Request object that has already been used.");
        initCopy = cloneBody(rec.body);
      }
    }
    // Bun's Request takes a body on GET and HEAD, a Request of one object (JS11.4d) among them, and its fetch refuses one (the
    // serve glue, JS11.4f); the standard's refuses it here
    if (!bunSpelling && (initBody !== undefined && initBody !== null || inputBody !== null) && (req.method === "GET" || req.method === "HEAD")) {
      throw new $TypeError("Failed to construct 'Request': Request with GET/HEAD method cannot have body.");
    }
    let body = initCopy !== null ? initCopy : inputBody;
    if (initBody !== undefined && initBody !== null) {
      const [b, type] = extractBody(initBody, req.keepalive);
      body = b;
      if (type !== null && headerListGet(r.headers.list, "content-type") === null) r.headers.list.push(["content-type", type]);
    }
    if (inputBody !== null && initCopy === null && (initBody === undefined || initBody === null)) {
      // Bun's tee of a body whose stream is locked, undisturbed: "Invalid state: ReadableStream is locked" (body-clone.test.ts)
      if (bunSpelling && inputBody.stream && !bodyUsed(inputBody) && isReadableStreamLocked(inputBody.stream)) throw new $TypeError("Invalid state: ReadableStream is locked");
      if (bodyUsed(inputBody) || (inputBody.stream && isReadableStreamLocked(inputBody.stream))) throw new $TypeError("Failed to construct 'Request': Cannot construct a Request with a Request object that has already been used.");
      // the input's body moves to the new request: the input is used; Bun's copies it, the input left readable (JS11.4k; Bun's
      // test/js/web/request/request.test.ts, "request can receive undefined signal")
      if (bunSpelling) body = cloneBody(inputBody);
      else {
        body = inputBody.stream === null ? bodyFromBytes(inputBody.bytes) : bodyFromStream(inputBody.stream);
        inputBody.used = true;
        if (inputBody.stream !== null) {
          inputBody.stream = null;
          inputBody.bytes = new $Uint8Array(0);
        }
      }
    }
    r.body = body;
  }
  get method() { return requestOf(this).req.method; }
  get url() { return requestOf(this).req.url; }
  get headers() { return requestOf(this).headersObj; }
  get destination() { return requestOf(this).req.destination; }
  get referrer() {
    const ref = requestOf(this).req.referrer;
    return ref === "no-referrer" ? "" : ref;
  }
  get referrerPolicy() { return requestOf(this).req.referrerPolicy; }
  get mode() { return requestOf(this).req.mode; }
  get credentials() { return requestOf(this).req.credentials; }
  get cache() { return requestOf(this).req.cache; }
  get redirect() { return requestOf(this).req.redirect; }
  get integrity() { return requestOf(this).req.integrity; }
  get keepalive() { return requestOf(this).req.keepalive; }
  get isReloadNavigation() { requestOf(this); return false; }
  get isHistoryNavigation() { requestOf(this); return false; }
  get signal() { return requestOf(this).signalObj; }
  get duplex() { return requestOf(this).req.duplex; }
  clone() {
    const r = requestOf(this);
    if (bodyUsed(r.body) || (r.body && r.body.stream && isReadableStreamLocked(r.body.stream))) throw new $TypeError(bunSpelling ? "Body is disturbed or locked" : "Request.clone: Body has already been consumed.");
    const o = Object.create(Object.getPrototypeOf(this));
    const c = { req: { ...r.req }, headers: null as any, headersObj: null as any, body: cloneBody(r.body), signalObj: AbortSignal.any([r.signalObj]) };
    c.headersObj = newHeaders(r.headers.list.map((x: any) => x.slice()), r.headers.guard);
    c.headers = headersSlot.get(c.headersObj);
    requestSlot.set(o, c);
    if (requestCloned !== null) requestCloned(this, o);
    return o;
  }
}
// requestCloned: the host server's own (fetchSeam.onRequestClone): what a clone takes of the members the server gave the request
let requestCloned: any = null;
bodyMixin(Request, "Request", requestSlot);
idlEnumerable(Request);
setToStringTag(Request, "Request");

// ---- fetch: data: and blob: URLs; the rest refused by name

function dataURLResponse(url: URLRecord): any {
  const s = serializeURL(url, true).slice(5);
  const comma = s.indexOf(",");
  if (comma < 0) return null;
  let mime = s.slice(0, comma).replace(/^[\t\n\f\r ]+|[\t\n\f\r ]+$/g, "");
  let body = percentDecodeString(s.slice(comma + 1));
  if (/;[ ]*base64$/i.test(mime)) {
    const bytes = forgivingBase64(utf8Decode(body));
    if (bytes === null) return null;
    body = bytes;
    mime = mime.replace(/;[ ]*base64$/i, "");
  }
  if (mime.startsWith(";")) mime = "text/plain" + mime;
  if (mime === "") mime = bunSpelling ? "text/plain;charset=utf-8" : "text/plain;charset=US-ASCII";
  // Bun's: a text type or application/json without a charset is utf-8 (fetch.test.ts, "fetch data urls")
  else if (bunSpelling && /^(text\/[^;]*|application\/json)[ ]*$/i.test(mime)) mime = mime.replace(/[ ]+$/, "") + ";charset=utf-8";
  return makeResponse(200, "OK", [["content-type", mime]], bodyFromBytes(body), [serializeURL(url)]);
}

function makeResponse(status: number, statusText: string, headers: [string, string][], body: any, urlList: string[]): any {
  const o = Object.create(Response.prototype);
  const r = newResponseRecord(o);
  r.type = "basic";
  r.status = status;
  r.statusText = statusText;
  // a fetched response's headers are the program's to change in Bun (serve.test.ts, "should support multiple Set-Cookie headers")
  r.headersObj = newHeaders(headers, bunSpelling ? "response" : "immutable");
  r.headers = headersSlot.get(r.headersObj);
  r.body = body;
  r.urlList = urlList;
  return o;
}

function fetch(input: any, init: any = undefined) {
  // Bun's fetch resolves a blob: URL of its own before it reads any option or body (fetch-args.test.ts: a POST of a 4 MiB string
  // to a registered one is a 200, to an unregistered one a refusal): no request is made for it, the body never encoded
  if (bunSpelling && typeof input === "string" && /^blob:/i.test(input)) {
    const bu = parseURL(input);
    if (bu !== null && bu.scheme === "blob") {
      const key = serializeURL(bu, true);
      const bo = blobURLStore.get(key);
      if (!bo) return rejectedWith(new $TypeError("Failed to resolve " + key));
      const bb = blobOf(bo);
      return resolvedWith(makeResponse(200, "OK", [["content-type", bb.type], ["content-length", $String(bb.bytes.length)]], bodyFromBytes(bb.bytes), [serializeURL(bu)]));
    }
  }
  let req: any;
  try {
    req = new Request(input, init);
  } catch (e) {
    return rejectedWith(e);
  }
  const r = requestSlot.get(req);
  const sig = signalOf(r.signalObj);
  if (sig.aborted) return rejectedWith(sig.reason);
  const url = parseURL(r.req.url) as URLRecord;
  if (url.scheme === "data") {
    const resp = dataURLResponse(url);
    return resp ? resolvedWith(resp) : rejectedWith(new $TypeError(bunSpelling ? "failed to fetch the data URL" : "fetch failed: an invalid data: URL"));
  }
  if (url.scheme === "blob") {
    const b = blobURLStore.get(serializeURL(url, true));
    if (!b || r.req.method !== "GET") return rejectedWith(new $TypeError(bunSpelling ? "Failed to resolve " + serializeURL(url, true) : "fetch failed: the blob URL is not in the store"));
    const bb = blobOf(b);
    return resolvedWith(makeResponse(200, "OK", [["content-type", bb.type], ["content-length", $String(bb.bytes.length)]], bodyFromBytes(bb.bytes), [serializeURL(url)]));
  }
  if (typeof host.fetch === "function") return host.fetch(req, r);
  return rejectedWith(new $TypeError("fetch of " + serializeURL(url) + " needs the network: the host binds no network client"));
}

// the seam: a host's network client reads a request's parts and makes a Response from its parts
// bodyPathFile: the file-backed Blob of a path that a body is, or whose unread stream it is, else null (a descriptor has one offset and
// is read once: its bytes are the body's)
function bodyPathFile(b: any): any {
  const src = b.stream === null ? (b.file ? b.src : undefined) : b.stream.disturbed || isReadableStreamLocked(b.stream) ? undefined : b.streamSrc;
  return src !== undefined && isBlob(src) && blobOf(src).file && typeof src.name !== "number" ? src : null;
}
const fetchSeam = {
  // a body of a host's file-backed Blob is that Blob (its bytes read when the client sends them: a file past memory is streamed)
  request(req: any) {
    const r = requestOf(req);
    return { method: r.req.method, url: r.req.url, headers: r.headers.list.map((x: any) => x.slice()), redirect: r.req.redirect, signal: r.signalObj, body: r.body === null ? null : r.body.stream === null ? (r.body.file ? r.body.src : r.body.bytes) : r.body.stream.obj };
  },
  // a response's parts as a server writes them: the header list as stored (names as given, in order), the body's bytes when
  // it has no stream yet (its length known) else its ReadableStream, and whether it was used; taking the bytes uses the body
  responseParts(res: any) {
    const r = responseOf(res);
    const b = r.body;
    const used = bodyUsed(b);
    if (b !== null && b.stream === null && !used) b.used = true;
    const headers = r.headers.list.map((x: any) => x.slice());
    // a body over a Blob's stream is sent as the Blob is: its type the Content-Type the headers do not name
    const st = bodyStreamType(b);
    if (st !== "" && headerListGet(r.headers.list, "content-type") === null) headers.push(["content-type", st]);
    return { status: r.status, statusText: r.statusText, headers, body: b === null ? null : b.stream === null ? (bodyPathFile(b) ?? b.bytes) : b.stream.obj, used, file: b !== null && !!b.file };
  },
  // the Bun.file behind a response's body, or behind the stream of one that is its unread body; null for another
  bodyFile(res: any) {
    const b = responseOf(res).body;
    return b === null || bodyUsed(b) ? null : bodyPathFile(b);
  },
  // f(request, clone) called as a request is cloned (the server's routed requests: params, cookies)
  onRequestClone(f: any) { requestCloned = f; },
  // a stream a Blob's bytes stand behind, not yet read (a Response's body of bytes, Blob.stream()): its bytes, taken (the stream
  // left closed and disturbed, as a read to its end leaves it), so that a client sends it as a body of a known size (Bun's
  // blob-backed stream, JS11.4 F1); undefined for any other stream
  streamBytes(stream: any) {
    return blobStreamTake(stream);
  },
  // a stream a destination takes whole (Bun's direct ReadableStream: its pull called once, directWhole); any other unchanged
  direct(stream: any) {
    if (isObject(stream) && rsSlot.has(stream)) directWhole(rsSlot.get(stream));
  },
  // a Headers' list as stored: [name, value] pairs, names as given
  headerList(h: any) {
    return headersOf(h).list.map((x: any) => x.slice());
  },
  // a name a server drops from a response it takes (Bun's Content-Length, which the server frames itself), as no script's change
  // (headersDropNative: the response's Headers' iterators stay on their names)
  dropHeader(res: any, name: string) {
    const r = responseSlot.get(res);
    if (r) headersDropNative(r.headersObj, name);
  },
  // a response a server's own fetch answered (Bun's server.fetch): its URL the request's when it has none
  setURL(res: any, url: string) {
    const r = responseOf(res);
    if (r.urlList.length === 0) r.urlList = [url];
  },
  // a request a server made: its url as the server gives it (Bun's request.url, the request-target's path alone when the Host
  // field holds no valid authority: a relative URL no Request constructor takes; JS11.4 QD)
  setRequestURL(req: any, url: string) {
    requestOf(req).req.url = url;
  },
  // a stream whose host can hand its whole body over in one buffer when a consumer reads it to its end (a fetched body of a
  // known length: JS11.4 QD, Bun reserves such a body once); take(chunks queued) as wholeReaders holds it
  wholeBody(stream: any, take: (prefix: Uint8Array[]) => any) {
    if (isObject(stream) && rsSlot.has(stream)) wholeReaders.set(rsSlot.get(stream), take);
  },
  response(status: number, statusText: string, headers: [string, string][], body: any, urlList: string[]) {
    let b: any = null;
    if (body !== null && body !== undefined) b = isObject(body) && rsSlot.has(body) ? bodyFromStream(rsSlot.get(body)) : bodyFromBytes(bytesCopy(body));
    return makeResponse(status, statusText, headers, b, urlList);
  },
};

exported("Headers", Headers);
exported("Request", Request);
exported("Response", Response);
exported("FormData", FormData);
exported("fetch", fetch);
exported("$fetch", fetchSeam);

// HTMLRewriter, parked (the survey's §10.2, doc/js/SPEC.md §17.3): the Bun host's global refuses by name when constructed,
// as the layer refuses every parked API (JS10.16)
if (bunSpelling) {
  class HTMLRewriter {
    constructor() {
      const e: any = new Error("Arbace's Bun layer does not provide HTMLRewriter (parked: survey §10.2)");
      e.code = "ERR_BUILTIN_NOT_PROVIDED";
      throw e;
    }
  }
  exported("HTMLRewriter", HTMLRewriter);
}
