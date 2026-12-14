// jsi's loader in the page (doc/js/SPEC.md §16.2, JS8.1; JSS69 (a)): the page's own script that starts jsi.wasm, Arbace's
// JavaScript engine built for js/wasm (go/arbace/jsi/web, bin/jsi build --wasm). Beside it in the page: Go's wasm_exec.js
// (the pinned TamaGo go1.27.1's lib/wasm/wasm_exec.js, unedited), jsi.wasm and the manifest engine.json:
//
//   {"key": KEY, "wasm": "jsi.wasm", "files": [PATH, ...], "entry": PATH, "runs": [RUN, ...]}
//
// KEY is jsi's key the page was made for (jsi.wasm refuses another); JS8.3: in its place "keyFile": PATH, a file (the
// page build's engine.edn) whose `:key "KEY"` names it, so that the manifest holds nothing of jsi's key. The files (the
// app's) are fetched here, each by its URL relative to this script, and served to jsi.wasm as a read-only file system,
// Node's fs as wasm_exec.js calls it, each at its URL's path; with them one more file, the page file (key, origin,
// entry and runs, their paths made URL paths the same way), whose path is jsi.wasm's one argument. jsi evaluates the
// app's modules (or a run's scripts), import.meta.url their URLs; its standard output (print's and console's lines) is
// appended to the page's <pre id="console">, its standard error goes to the browser's console. Without runs the entry
// is the app (JS8.2): jsi evaluates its module with the page's objects reached through jsi's bridge, the import module
// "jsi" below (a handle table of the page's values, jsi's functions called back through jsi.wasm's export jsi_callback),
// and jsi.wasm stays paused between the page's callbacks; the manifest's "control": "drop-bytes" (a negative control's)
// makes the bridge drop a buffer's bytes on their way into the page. A nonzero exit of jsi.wasm is this module's
// error. No file of the app is evaluated by the browser's engine: only this loader and wasm_exec.js are.
const base = new URL(".", import.meta.url);
const get = async (path) => {
  const r = await fetch(new URL(path, base));
  if (!r.ok) throw new Error(`jsi's loader: ${path}: ${r.status} ${r.statusText}`);
  return r;
};
const pathOf = (path) => new URL(path, base).pathname;

const manifest = await (await get("engine.json")).json();
const key = manifest.key ?? (await (await get(manifest.keyFile)).text()).match(/:key "([0-9a-f]+)"/)?.[1];
const files = new Map();
const encoder = new TextEncoder();
for (const path of manifest.files ?? []) files.set(pathOf(path), new Uint8Array(await (await get(path)).arrayBuffer()));
const pageFile = "/.jsi/page.json";
files.set(pageFile, encoder.encode(JSON.stringify({
  key,
  origin: base.origin,
  entry: manifest.entry ? pathOf(manifest.entry) : "",
  runs: (manifest.runs ?? []).map((r) => ({ ...r, files: r.files.map(pathOf) })),
})));

// the file system jsi.wasm reads (wasm_exec.js's calls: open, fstat, read, close, write and the rest refused)
const fail = (code) => Object.assign(new Error(code), { code });
const stat = (size) => ({
  dev: 0, ino: 0, mode: 0o100444, nlink: 1, uid: 0, gid: 0, rdev: 0, size, blksize: 4096, blocks: Math.ceil(size / 512),
  atimeMs: 0, mtimeMs: 0, ctimeMs: 0, isDirectory: () => false,
});
const open = new Map();
let nextFd = 3;
const pre = document.getElementById("console");
const decoders = [null, new TextDecoder("utf-8"), new TextDecoder("utf-8")];
const refuse = (cb) => cb(fail("EROFS"));
globalThis.fs = {
  constants: { O_WRONLY: 1, O_RDWR: 2, O_CREAT: 64, O_TRUNC: 512, O_APPEND: 1024, O_EXCL: 128, O_DIRECTORY: 65536 },
  writeSync(fd, buf) {
    const text = decoders[fd]?.decode(buf, { stream: true }) ?? "";
    if (fd === 1 && pre) pre.textContent += text;
    else if (text) console.error(text.replace(/\n$/, ""));
    return buf.length;
  },
  write(fd, buf, offset, length, position, cb) {
    if (fd !== 1 && fd !== 2) return cb(fail("EBADF"));
    cb(null, this.writeSync(fd, buf.subarray(offset, offset + length)));
  },
  open(path, flags, mode, cb) {
    if (flags & 3) return refuse(cb);
    const bytes = files.get(path);
    if (!bytes) return cb(fail("ENOENT"));
    open.set(nextFd, { bytes, pos: 0 });
    cb(null, nextFd++);
  },
  fstat(fd, cb) {
    const f = open.get(fd);
    f ? cb(null, stat(f.bytes.length)) : cb(fail("EBADF"));
  },
  stat(path, cb) {
    const bytes = files.get(path);
    bytes ? cb(null, stat(bytes.length)) : cb(fail("ENOENT"));
  },
  lstat(path, cb) { this.stat(path, cb); },
  read(fd, buf, offset, length, position, cb) {
    const f = open.get(fd);
    if (!f) return cb(fail("EBADF"));
    const at = position ?? f.pos;
    const n = Math.max(0, Math.min(length, f.bytes.length - at));
    buf.set(f.bytes.subarray(at, at + n), offset);
    if (position === null || position === undefined) f.pos += n;
    cb(null, n);
  },
  close(fd, cb) { open.delete(fd) ? cb(null) : cb(fail("EBADF")); },
  fsync(fd, cb) { cb(null); },
  readdir(path, cb) { cb(fail("ENOTDIR")); },
  readlink(path, cb) { cb(fail("EINVAL")); },
  chmod: (p, m, cb) => refuse(cb), chown: (p, u, g, cb) => refuse(cb), fchmod: (fd, m, cb) => refuse(cb),
  fchown: (fd, u, g, cb) => refuse(cb), ftruncate: (fd, l, cb) => refuse(cb), lchown: (p, u, g, cb) => refuse(cb),
  link: (p, l, cb) => refuse(cb), mkdir: (p, m, cb) => refuse(cb), rename: (f, t, cb) => refuse(cb),
  rmdir: (p, cb) => refuse(cb), symlink: (p, l, cb) => refuse(cb), truncate: (p, l, cb) => refuse(cb),
  unlink: (p, cb) => refuse(cb), utimes: (p, a, m, cb) => refuse(cb),
};

// The page's objects in jsi (JS8.2): the import module "jsi", jsi.wasm's bridge of its own (go/arbace/jsi/web's bridge.go,
// where the records are described: 24 bytes, kind u32, a u32, b u32, f f64). The page's values jsi holds are kept here by
// handle, one handle an object (handle 1 globalThis); a string or bytes going to jsi by a handle released when jsi read it,
// a copy jsi made by a handle released when its call returns. jsi's functions are called through one wrapper each, which
// calls the export jsi_callback; jsi's job queue is drained there, after the outermost call into jsi.
let inst = null;
const vals = [undefined, globalThis];
const handles = new Map([[globalThis, 1]]);
const freed = [];
const wrappers = new Map();
const wrapped = new WeakMap();
let result;
const bytesKinds = ["ArrayBuffer", "Int8Array", "Uint8Array", "Uint8ClampedArray", "Int16Array", "Uint16Array", "Int32Array",
  "Uint32Array", "Float16Array", "Float32Array", "Float64Array", "BigInt64Array", "BigUint64Array", "DataView"];
const mem = () => new DataView(inst.exports.mem.buffer);
const temp = (v) => {
  const h = freed.length ? freed.pop() : vals.length;
  vals[h] = v;
  return h;
};
const hold = (v) => {
  let h = handles.get(v);
  if (h === undefined) {
    h = temp(v);
    handles.set(v, h);
  }
  return h;
};
const release = (h) => {
  if (h <= 1) return;
  if (handles.get(vals[h]) === h) handles.delete(vals[h]);
  vals[h] = undefined;
  freed.push(h);
};
const units = (p, n) => {
  const u = new Uint16Array(inst.exports.mem.buffer, p, n);
  let s = "";
  for (let i = 0; i < n; i += 4096) s += String.fromCharCode.apply(null, u.subarray(i, i + 4096));
  return s;
};
const isConstructor = (f) => {
  try {
    Reflect.construct(String, [], f);
    return true;
  } catch {
    return false;
  }
};
const wrap = (id) => {
  let f = wrappers.get(id);
  if (!f) {
    f = function (...args) {
      const h = temp([this, ...args]);
      const st = inst.exports.jsi_callback(id, h);
      release(h);
      const r = result;
      result = undefined;
      if (st !== 0) throw r;
      return r;
    };
    wrappers.set(id, f);
    wrapped.set(f, id);
  }
  return f;
};
// put writes v into the record at p (into jsi)
const put = (p, v) => {
  const m = mem();
  let kind = 0, a = 0, b = 0, f = 0;
  switch (typeof v) {
    case "undefined": break;
    case "boolean": kind = 2; f = v ? 1 : 0; break;
    case "number": kind = 3; f = v; break;
    case "string": kind = 4; a = temp(v); f = v.length; break;
    case "symbol": kind = 6; a = hold(v); break;
    case "bigint": { const s = String(v); kind = 7; a = temp(s); f = s.length; break; }
    default:
      if (v === null) { kind = 1; break; }
      if (typeof v === "function" && wrapped.has(v)) { kind = 8; a = wrapped.get(v); break; }
      if (v instanceof ArrayBuffer || ArrayBuffer.isView(v)) {
        kind = 9; a = temp(v); f = v.byteLength;
        b = v instanceof ArrayBuffer ? 0 : Math.max(0, bytesKinds.indexOf(v.constructor?.name));
        break;
      }
      kind = 5; a = hold(v);
      if (typeof v === "function") b = isConstructor(v) ? 3 : 1;
  }
  m.setUint32(p, kind, true);
  m.setUint32(p + 4, a, true);
  m.setUint32(p + 8, b, true);
  m.setFloat64(p + 16, f, true);
};
// take is the record at p's value (from jsi)
const take = (p) => {
  const m = mem();
  const kind = m.getUint32(p, true), a = m.getUint32(p + 4, true), f = m.getFloat64(p + 16, true);
  switch (kind) {
    case 1: return null;
    case 2: return f !== 0;
    case 3: return f;
    case 4: return units(a, f);
    case 5: case 6: return vals[a];
    case 7: return BigInt(units(a, f));
    case 8: return wrap(a);
    case 10: return Symbol[units(a, f)];
  }
  return undefined;
};
const args = (p, n) => {
  const xs = [];
  for (let i = 0; i < n; i++) xs.push(take(p + 24 * i));
  return xs;
};
const attempt = (out, fn) => {
  try {
    put(out, fn());
    return 0;
  } catch (e) {
    put(out, e);
    return 1;
  }
};
const jsiImports = {
  get: (h, k, out) => attempt(out, () => { const v = vals[h]; return v[take(k)]; }),
  set: (h, k, v) => {
    try {
      return Reflect.set(Object(vals[h]), take(k), take(v)) ? 0 : 2;
    } catch (e) {
      put(v, e);
      return 1;
    }
  },
  call: (fn, self, p, n, out) => attempt(out, () => Reflect.apply(vals[fn], take(self), args(p, n))),
  new: (c, p, n, out) => attempt(out, () => Reflect.construct(vals[c], args(p, n))),
  object: (array) => temp(array ? [] : {}),
  bytes: (kind, p, n) => {
    const bytes = new Uint8Array(n);
    if (n > 0) bytes.set(new Uint8Array(inst.exports.mem.buffer, p, n));
    if (manifest.control === "drop-bytes") bytes.fill(0);
    const C = globalThis[bytesKinds[kind]];
    return temp(kind === 0 ? bytes.buffer : kind === 13 ? new DataView(bytes.buffer) : new C(bytes.buffer));
  },
  read: (h, p) => {
    const v = vals[h];
    release(h);
    if (typeof v === "string") {
      const u = new Uint16Array(inst.exports.mem.buffer, p, v.length);
      for (let i = 0; i < v.length; i++) u[i] = v.charCodeAt(i);
    } else {
      const b = v instanceof ArrayBuffer ? new Uint8Array(v) : new Uint8Array(v.buffer, v.byteOffset, v.byteLength);
      new Uint8Array(inst.exports.mem.buffer, p, b.length).set(b);
    }
  },
  elements: (h, p, n) => {
    const xs = vals[h];
    for (let i = 0; i < Math.min(n, xs.length); i++) put(p + 24 * i, xs[i]);
    return xs.length;
  },
  release,
  result: (p) => { result = take(p); },
};

// wasm_exec.js after the file system (it puts placeholders where none is), then jsi.wasm
await import("./wasm_exec.js");
const go = new Go();
go.argv = ["jsi.wasm", pageFile];
go.importObject.jsi = jsiImports;
const { instance } = await WebAssembly.instantiateStreaming(get(manifest.wasm ?? "jsi.wasm"), go.importObject);
inst = instance;
let exitCode = 0;
go.exit = (code) => { exitCode = code; };
await go.run(instance);
// a timeout the Go runtime scheduled and did not clear before it exited would resume an exited program (wasm_exec.js's
// "Go program has already exited"): the run is over, so none is left
for (const t of go._scheduledTimeouts.values()) clearTimeout(t);
go._scheduledTimeouts.clear();
// a status other than 0 is the page's uncaught error, never silence (JS8.2)
if (exitCode !== 0) throw new Error(`jsi.wasm exited with status ${exitCode}`);
