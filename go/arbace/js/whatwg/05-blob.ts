// The File API's Blob and File (their bytes held whole), and the blob URL store URL.createObjectURL uses.

const blobSlot = new WeakMap<object, any>();

// The synthetic allocation limit (the Bun host's alone, JS11.4p): Bun's hook for its allocation failures in tests, in bytes,
// set by bun:internal-for-testing's setSyntheticAllocationLimitForTesting (the seam $syntheticAllocationLimit, which returns the
// limit it replaces) or, when unset, by the environment's BUN_FEATURE_FLAG_SYNTHETIC_MEMORY_LIMIT; none by default. What would
// allocate more fails as at the real limits (Bun's blob-oom.test.ts and headers.test.ts): a body's or a Blob's text() with
// ERR_STRING_TOO_LONG, its json() in JSON's words, its bytes() with RangeError "Out of memory" (arrayBuffer() has no such limit);
// a header value joined past it, or a Set-Cookie list of more than a limit's worth of 8-byte entries, with "Out of memory".
let syntheticLimit: number | undefined;
function allocationLimit(): number {
  if (!host.bun) return Infinity;
  if (syntheticLimit !== undefined) return syntheticLimit;
  const p = (globalThis as any).process;
  if (!isObject(p)) return Infinity;
  const v = isObject(p.env) ? p.env.BUN_FEATURE_FLAG_SYNTHETIC_MEMORY_LIMIT : undefined;
  const n = Number(v);
  syntheticLimit = typeof v === "string" && v !== "" && n > 0 ? n : Infinity;
  return syntheticLimit;
}
exported("$syntheticAllocationLimit", (n: any) => {
  const old = allocationLimit();
  if (n !== undefined) syntheticLimit = Number(n) > 0 ? Number(n) : Infinity;
  return old;
});
function stringTooLong(json: boolean): any {
  const e: any = new Error(json ? "Cannot parse a JSON string longer than 2147483647 characters" : "Cannot create a string longer than 2147483647 characters");
  e.code = "ERR_STRING_TOO_LONG";
  return e;
}
// overLimit: the bytes a reader asks for as what reading them must refuse (undefined: within the limit)
function overLimit(n: number, what: string): any {
  if (n <= allocationLimit() || what === "arrayBuffer") return undefined;
  if (what === "text") return stringTooLong(false);
  if (what === "json") return stringTooLong(true);
  if (what === "bytes") return new $RangeError("Out of memory");
  return undefined;
}

// bunBlobText: a Blob's text as Bun's Blob.text() gives it (the Bun host's alone, JS11.4s): a UTF-16LE byte order mark (FF FE)
// makes the rest UTF-16LE code units, a trailing odd byte dropped, each unit as it is; else UTF-8 with its mark dropped, by the
// host's decoder (the Encoding standard's, encoding.go's); the deliberate fault blob-text-utf8-only: no UTF-16LE
const $Uint16Array = Uint16Array;
let bunUtf8: any;
function bunBlobText(b: Uint8Array): string {
  if (b.length >= 2 && b[0] === 0xff && b[1] === 0xfe && !faults.has("blob-text-utf8-only")) {
    let out = "";
    const n = (b.length - 2) & ~1;
    for (let i = 0; i < n; i += 16384) {
      const units = new $Uint16Array(Math.min(8192, (n - i) >> 1));
      for (let j = 0; j < units.length; j++) units[j] = b[2 + i + 2 * j] | (b[3 + i + 2 * j] << 8);
      out += $String.fromCharCode.apply(null, units);
    }
    return out;
  }
  if (b.length >= 3 && b[0] === 0xef && b[1] === 0xbb && b[2] === 0xbf) b = b.subarray(3);
  if (bunUtf8 === undefined) bunUtf8 = host.encoding.decoder("utf-8", false, false);
  return bunUtf8(viewBuffer(b), viewByteOffset(b), viewByteLength(b), true, true);
}

function blobOf(o: any): any {
  const b = blobSlot.get(o);
  if (!b) illegal("Blob");
  return b;
}

function isBlob(v: any): boolean {
  return isObject(v) && blobSlot.has(v);
}

function blobBytes(v: any): Uint8Array {
  return blobOf(v).bytes;
}

// interned: whether the type is one a program states (a multipart body's file keeps the type its part names)
function normalizeBlobType(t: any, interned = true): string {
  const s = toDOMString(t);
  for (let i = 0; i < s.length; i++) {
    const c = s.charCodeAt(i);
    if (c < 0x20 || c > 0x7e) return "";
  }
  // Bun's interned types, spelled as the argument is: a few stand for their canonical spelling (application/json is its
  // application/json;charset=utf-8), so a Blob's type is that; any other is lowercased (the deliberate fault blob-type-as-stated)
  if (host.bun && interned && bunBlobTypes[s] !== undefined && !faults.has("blob-type-as-stated")) return bunBlobTypes[s];
  return s.toLowerCase();
}

const bunBlobTypes: any = {
  __proto__: null,
  "application/webassembly": "application/wasm",
  "application/javascript": "text/javascript;charset=utf-8",
  "text/javascript": "text/javascript;charset=utf-8",
  "text/jsx": "text/javascript;charset=utf-8",
  "application/json": "application/json;charset=utf-8",
  "application/x-www-form-urlencoded": "application/x-www-form-urlencoded;charset=UTF-8",
  "text/css": "text/css;charset=utf-8",
  "text/html": "text/html;charset=utf-8",
  "text/plain": "text/plain;charset=utf-8",
};

function blobPartsBytes(parts: any, endings: string): Uint8Array {
  if (parts === undefined) return new $Uint8Array(0);
  // Bun's host takes a lone buffer source as the one part (JS11.4o; Bun's issue 13049), where the standard wants a sequence
  if (host.bun && isBufferSource(parts)) return bytesCopy(parts);
  if (!isObject(parts) || typeof parts[$Symbol.iterator] !== "function") {
    throw new $TypeError("Failed to construct 'Blob': The provided value cannot be converted to a sequence.");
  }
  const out: Uint8Array[] = [];
  // each part's bytes defined on the list, not set (JS11.4s): an indexed accessor a script put on Array.prototype is not
  // called for the list's own elements (Bun's blob-array-fast-path.test.ts; the deliberate fault blob-parts-set sets them)
  const add = (b: Uint8Array) => {
    if (faults.has("blob-parts-set")) out.push(b);
    else $defineProperty(out, out.length, { value: b, writable: true, enumerable: true, configurable: true });
  };
  for (const p of parts) {
    // Bun's host skips an undefined part (a hole of a sparse array; JS11.4o), where the standard writes "undefined"
    if (p === undefined && host.bun) continue;
    if (isBufferSource(p)) add(bytesCopy(p));
    else if (isBlob(p)) add(blobBytes(p));
    else {
      let s = toUSVString(p);
      if (endings === "native") s = s.replace(/\r\n|\r|\n/g, "\n");
      add(utf8Encode(s));
    }
  }
  return concatBytes(out);
}

function newBlob(bytes: Uint8Array, type: string): any {
  const b = Object.create(Blob.prototype);
  blobSlot.set(b, { bytes, type });
  return b;
}

function cloneBlob(v: any): any {
  const b = blobOf(v);
  // a host's file-backed Blob (Bun.file, its slices) clones as a Blob of its bytes as they are now (JS11.4o), Bun's name kept
  // (JS11.4s: a Bun.file's its path, the record's bunName)
  const out = Object.create(b.file ? (b.name !== undefined ? File.prototype : Blob.prototype) : Object.getPrototypeOf(v));
  blobSlot.set(out, { bytes: b.bytes, type: b.type, name: b.name, lastModified: b.lastModified, bunName: b.bunName });
  return out;
}

// bunSliceArgs: Bun's slice arguments (JS11.4o; Bun's Blob.slice): a string among them is the content type, a number a bound,
// anything else no bound
function bunSliceArgs(start: any, end: any, contentType: any): any[] {
  if (typeof start === "string") return [undefined, undefined, start];
  const bound = (v: any) => (typeof v === "number" ? v : undefined);
  if (typeof end === "string") return [bound(start), undefined, end];
  return [bound(start), bound(end), contentType];
}

class Blob {
  constructor(blobParts: any = undefined, options: any = undefined) {
    if (options !== undefined && options !== null && !isObject(options)) throw new $TypeError("Failed to construct 'Blob': The provided value is not of type 'BlobPropertyBag'.");
    const o = options || {};
    const endings = o.endings === undefined ? "transparent" : toDOMString(o.endings);
    if (endings !== "transparent" && endings !== "native") throw new $TypeError("Failed to construct 'Blob': The provided value '" + endings + "' is not a valid enum value of type EndingType.");
    blobSlot.set(this, { bytes: blobPartsBytes(blobParts, endings), type: o.type === undefined ? "" : normalizeBlobType(o.type) });
  }
  get size() {
    return blobOf(this).bytes.length;
  }
  get type() {
    return blobOf(this).type;
  }
  slice(start: any = undefined, end: any = undefined, contentType: any = undefined) {
    const b = blobOf(this);
    if (host.bun) [start, end, contentType] = bunSliceArgs(start, end, contentType);
    const n = b.bytes.length;
    const rel = (v: any, d: number) => {
      if (v === undefined) return d;
      let x = Math.trunc(Number(v)) || 0;
      if (x < 0) x = Math.max(n + x, 0);
      return Math.min(x, n);
    };
    const s = rel(start, 0), e = rel(end, n);
    return newBlob(b.bytes.slice(s, Math.max(s, e)), contentType === undefined ? "" : normalizeBlobType(contentType));
  }
  stream() {
    const b = blobOf(this);
    const out = blobStream(b.bytes, host.bun ? arguments[0] : undefined);
    streamSources.set(out, streamSource(this, b));
    return out;
  }
  text() {
    const b = blobSlot.get(this);
    if (!b) return rejectedWith(new $TypeError("Illegal invocation: not a Blob"));
    const over = overLimit(b.bytes.length, "text");
    if (over !== undefined) return rejectedWith(over);
    return resolvedWith(host.bun ? bunBlobText(b.bytes) : utf8Decode(b.bytes));
  }
  arrayBuffer() {
    const b = blobSlot.get(this);
    if (!b) return rejectedWith(new $TypeError("Illegal invocation: not a Blob"));
    return resolvedWith(b.bytes.slice().buffer);
  }
  bytes() {
    const b = blobSlot.get(this);
    if (!b) return rejectedWith(new $TypeError("Illegal invocation: not a Blob"));
    const over = overLimit(b.bytes.length, "bytes");
    if (over !== undefined) return rejectedWith(over);
    return resolvedWith(b.bytes.slice());
  }
}
idlEnumerable(Blob);
setToStringTag(Blob, "Blob");
// Bun's Blob of bytes refuses its file methods (the Bun host's alone, JS11.4o; a BunFile, Bun.file's, has its own): write,
// unlink, delete and writer throw, stat resolves to undefined
if (host.bun) {
  const readOnly = () => new $TypeError("Cannot write to a Blob backed by bytes, which are always read-only");
  const methods: any = {
    write() { throw readOnly(); },
    unlink() { throw readOnly(); },
    delete() { throw readOnly(); },
    writer() { throw readOnly(); },
    stat() { return resolvedWith(undefined); },
  };
  for (const k of Object.keys(methods)) $defineProperty(Blob.prototype, k, { value: methods[k], writable: true, configurable: true });
}
// Bun's Blob name (the Bun host's alone, JS11.4o): undefined until a string is set, any other value ignored
if (host.bun) {
  $defineProperty(Blob.prototype, "name", {
    get: function name(this: any) {
      return blobOf(this).bunName;
    },
    set: function name(this: any, v: any) {
      if (typeof v === "string") blobOf(this).bunName = v;
    },
    configurable: true,
  });
}

// blobStream: a byte stream of the bytes, a chunk of at most 64 KiB a pull; each kept with its position for the Bun host's
// whole read ($blobStreamBytes). On the Bun host in Bun's pieces (JS11.4 STR): at most 16 KiB first, then a buffer's, which
// begins at the CHUNK asked for (at least 256 KiB, at most 2 MiB; none asked: 2 MiB) and doubles once, when a pull fills it; the
// deliberate fault blob-stream-64k: the other hosts' pieces
const blobStreams = new WeakMap<object, { bytes: Uint8Array; off: number }>();
// streamSources: what a stream keeps of the Blob it was made from (Blob.stream(), a Bun.file's, through $blob.fromStream); a body
// over such a stream keeps the Blob's type for its blob() and a server's Content-Type (JS11.4 K2: body-clone.test.ts), and a
// file-backed Blob itself (a body of a file's unread stream is the file's, fetch's bodyPathFile)
const streamSources = new WeakMap<object, any>();
// streamSource(B, REC): what a stream of the Blob B (its record REC) keeps of it: a host's file-backed Blob itself (its file is
// the store), else a record of its type alone, so the stream holds the bytes and not the Blob, as Bun's stream holds the Blob's
// store and not the Blob: a Blob nothing else references is collected while its stream is read (Bun's blob.test.ts,
// "consuming a slice's stream after the Blobs were collected"; the deliberate fault blob-stream-keeps-blob keeps the Blob)
function streamSource(o: any, b: any): any {
  if (b.file || faults.has("blob-stream-keeps-blob")) return o;
  return { type: b.type };
}
function blobStream(bytes: Uint8Array, chunk: any = undefined): any {
  const st = { bytes, off: 0 };
  const most = 2 * 1024 * 1024;
  let piece = 65536, first = host.bun && !faults.has("blob-stream-64k"), grows = first;
  if (first) piece = chunk === undefined || chunk === null ? most : Math.min(most, Math.max(256 * 1024, Math.trunc(Number(chunk)) || 0));
  let s: any;
  s = createReadableByteStream(() => undefined, () => {
    const c = s.controller;
    if (st.off >= bytes.length) {
      readableByteStreamControllerClose(c);
      if (c.pendingPullIntos.length > 0) readableByteStreamControllerRespond(c, 0);
      return resolvedWith(undefined);
    }
    const n = Math.min(first ? 16384 : piece, bytes.length - st.off);
    if (first) first = false;
    else if (grows && n === piece) {
      piece = Math.min(most, 2 * piece);
      grows = false;
    }
    readableByteStreamControllerEnqueue(c, bytes.slice(st.off, st.off + n));
    st.off += n;
    return resolvedWith(undefined);
  }, () => resolvedWith(undefined));
  blobStreams.set(s.obj, st);
  return s.obj;
}
// $blobStreamBytes (the Bun host's seam, JS11.4o: Bun's ByteBlobLoader): a Blob's stream not yet read, locked or disturbed
// gives its bytes whole at once, a copy, and is left closed and disturbed as a read to its end leaves it; undefined for
// any other stream, which the caller reads as it would
exported("$blobStreamBytes", (o: any) => blobStreamTake(o));
function blobStreamTake(o: any): any {
  const st = isObject(o) ? blobStreams.get(o) : undefined;
  const s = st !== undefined ? rsSlot.get(o) : undefined;
  if (!s || s.state !== "readable" || s.disturbed || s.reader !== undefined || st!.off !== 0) return undefined;
  if (s.controller.queueTotalSize > 0) return undefined;
  st!.off = st!.bytes.length;
  s.disturbed = true;
  readableByteStreamControllerClose(s.controller);
  return st!.bytes.slice();
}

class File extends Blob {
  constructor(fileBits: any, fileName: any, options: any = undefined) {
    if (arguments.length < 2) throw new $TypeError("Failed to construct 'File': 2 arguments required, but only " + arguments.length + " present.");
    super(fileBits, options);
    const b = blobSlot.get(this);
    b.name = toUSVString(fileName);
    const lm = isObject(options) && options.lastModified !== undefined ? Number(options.lastModified) : Date.now();
    b.lastModified = Number.isFinite(lm) ? Math.trunc(lm) : 0;
  }
  get name() {
    const b = blobOf(this);
    if (b.name === undefined) illegal("File");
    return b.name;
  }
  get lastModified() {
    const b = blobOf(this);
    if (b.name === undefined) illegal("File");
    return b.lastModified;
  }
  get webkitRelativePath() {
    blobOf(this);
    return "";
  }
}
idlEnumerable(File);
setToStringTag(File, "File");

function newFile(bytes: Uint8Array, name: string, type: string, lastModified: number): any {
  const f = Object.create(File.prototype);
  blobSlot.set(f, { bytes, type, name, lastModified });
  return f;
}

// the blob URL store (URL.createObjectURL, revokeObjectURL; fetch of a blob: URL)
const blobURLStore = new Map<string, any>();

exported("Blob", Blob);
exported("File", File);
// The Blob seam a host binds (exports.$blob, JS10.5's Bun.file): define(O, RECORD) makes O a Blob whose record is RECORD
// ({bytes, type}, read through its properties each time: a file's bytes when they are asked), bytes(B) a Blob's bytes,
// record(B) its record (undefined for any other value).
exported("$blob", {
  define(o: any, rec: any) { blobSlot.set(o, rec); },
  bytes(b: any) { return blobBytes(b); },
  record(b: any) { return isObject(b) ? blobSlot.get(b) : undefined; },
  // fromStream(S, B): the stream S is B's (a host's file stream)
  fromStream(s: any, b: any) { if (isObject(s) && isBlob(b)) streamSources.set(s, streamSource(b, blobOf(b))); },
  // clone(B): B as structured clone makes it (JS11.4s: the Bun host's structuredClone, its prelude's, asks it for a Blob;
  // the deliberate fault blob-clone-plain: a plain object)
  clone(b: any) { return faults.has("blob-clone-plain") ? {} : cloneBlob(b); },
});
