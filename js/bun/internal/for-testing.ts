// bun:internal-for-testing (doc/js/SPEC.md §17.2, JS11.4): the hooks Bun's own tests reach its internals by, as far as a
// runtime of Arbace's kind has them: the string and byte-search kernels (highway_strings.cpp's, in script), escapeRegExp, the
// syntax highlighter the error printer colors source with, xxHash3's hook, hasNonReifiedStatic, bun:sqlite's column name
// transform (JS11.4l), decodeURIComponentSIMD, lowercaseHeaderNameSIMD and the synthetic allocation limit (JS11.4p), and the
// harness's two facts (no ASAN build, a release build). The hooks that read a native allocator's or a socket library's
// counters have no counterpart here and refuse by name when called. Arbace's own, from the tests' statements.
import { highlightJavaScript, highlightJavaScriptRedacted } from "arbace:layer/bun/highlight";
import { liveSinks } from "arbace:layer/bun/io";
import fsn from "arbace:native/fs";
import * as nodefs from "node:fs";
import sub from "arbace:native/subprocess";
import un from "arbace:native/util";
import sq from "arbace:native/sqlite";
import web from "arbace:native/web";
import { exposedInternals } from "arbace:layer/internal/exposed";

function notProvided(name: string): any {
  const f = function (..._args: any[]): never {
    const e: any = new Error("Arbace's Bun layer does not provide bun:internal-for-testing's " + name);
    e.code = "ERR_BUILTIN_NOT_PROVIDED";
    throw e;
  };
  Object.defineProperty(f, "name", { value: name });
  return f;
}

export function isASANEnabled(): boolean {
  return false;
}

export const crash_handler = {
  getFeatureData() {
    return { is_canary: false };
  },
};

// jscInternals.isUTF16String(s): whether the string is held in two bytes a code unit (harness.ts's String.prototype.isUTF16;
// JS11.4's encoding: node_util.go's isOneByte, false for a non-string)
export const jscInternals = {
  isUTF16String(s: any): boolean {
    return typeof s === "string" && !un.isOneByte(s);
  },
};

// timerInternals: the clock the timers are set by (a test's fake one while it is in use), the real one, and the next timer's id
export const timerInternals = {
  timerClockMs: (): number => un.timerClockMs(),
  monotonicNowMs: (): number => un.monotonicNowMs(),
  setNextTimerId(id: number): void {
    un.setNextTimerId(id);
  },
};

// escapeRegExp: the pattern metacharacters backslashed and "-" as \x2d (so a class may hold the result)
export function escapeRegExp(s: any): string {
  return String(s).replace(/[\\^$*+?.()|{}\[\]]/g, "\\$&").replace(/-/g, "\\x2d");
}

// the package-name patterns' form: "*" matches any run of characters
export function escapeRegExpForPackageNameMatching(s: any): string {
  return String(s)
    .replace(/[\\^$+?.()|{}\[\]]/g, "\\$&")
    .replace(/-/g, "\\x2d")
    .replace(/\*/g, ".*");
}

// xxHash3ForTesting(input, seed?): the dispatched kernel's answer, the one Bun.hash.xxHash3 gives (the seed a number or a
// bigint, none meaning 0)
export function xxHash3ForTesting(input: any, seed?: any): any {
  if (seed !== undefined && typeof seed !== "number" && typeof seed !== "bigint") {
    throw new TypeError("seed must be a number or bigint");
  }
  return (Bun as any).hash.xxHash3(input, seed === undefined ? 0 : seed);
}

// hasNonReifiedStatic(object): whether the object still holds a lazily made member (an accessor not yet read)
export function hasNonReifiedStatic(o: any): boolean {
  for (const k of Reflect.ownKeys(o)) {
    const d = Object.getOwnPropertyDescriptor(o, k)!;
    if (d.get && !d.set) return true;
  }
  return false;
}

// the refcount probes: a managed string has no reference count to leak
export function BunString_threadIsolatedCopyRefCountDelta(): number {
  return 0;
}
export function BunString_makeThreadShareableRefCountDelta(): number {
  return 0;
}

// decodeURIComponentSIMD(input): Bun's percent-decoder of a URL's parts (bun:internal-for-testing; the tests' statements in
// decodeURIComponentSIMD.test.ts): the input's UTF-8 bytes (a string encoded, a view's bytes as they are), each "%HH" the byte
// it names and a "%" not followed by two hex digits one U+FFFD that takes the "%" and the two code units after it; the bytes
// then decoded as UTF-8, each bad sequence a U+FFFD. Never throws on its input.
export function decodeURIComponentSIMD(input: any): string {
  const src: Uint8Array = ArrayBuffer.isView(input)
    ? new Uint8Array(input.buffer, input.byteOffset, input.byteLength)
    : input instanceof ArrayBuffer
      ? new Uint8Array(input)
      : new TextEncoder().encode(String(input));
  const out = new Uint8Array(src.length * 3);
  let n = 0;
  const hex = (c: number) => (c >= 0x30 && c <= 0x39 ? c - 0x30 : c >= 0x41 && c <= 0x46 ? c - 0x37 : c >= 0x61 && c <= 0x66 ? c - 0x57 : -1);
  for (let i = 0; i < src.length; ) {
    const c = src[i];
    if (c !== 0x25) {
      out[n++] = c;
      i++;
      continue;
    }
    const hi = i + 1 < src.length ? hex(src[i + 1]) : -1;
    const lo = i + 2 < src.length ? hex(src[i + 2]) : -1;
    if (hi >= 0 && lo >= 0) out[n++] = (hi << 4) | lo;
    else {
      out[n++] = 0xef;
      out[n++] = 0xbf;
      out[n++] = 0xbd;
    }
    i += 3;
  }
  return new TextDecoder("utf-8", { ignoreBOM: true }).decode(out.subarray(0, n));
}

// lowercaseHeaderNameSIMD(name): a header name lowercased as Headers stores it, ASCII A-Z alone (every other code unit,
// Latin-1's and beyond, as it is)
export function lowercaseHeaderNameSIMD(name: any): string {
  return String(name).replace(/[A-Z]+/g, (m: string) => m.toLowerCase());
}

// isModuleResolveFilenameSlowPathEnabled(): whether a function of the program's stands in place of Module._resolveFilename
export function isModuleResolveFilenameSlowPathEnabled(): boolean {
  return un.resolveFilenameReplaced();
}

// setSyntheticAllocationLimitForTesting(n): the limit in bytes past which an allocation fails as at the real limits, one value
// held in two places and set in both: the global object's (a symbol key, not enumerable), which the layer's own allocating
// functions read (Bun.wrapAnsi's rows and output, errors' checkAllocation, the URL layer's IDNA buffer), and the WHATWG
// layer's seam $syntheticAllocationLimit (JS11.4p: bodies' and Blobs' text, json and bytes, Bun.file's, a Headers' joined
// values); the one it replaces returned, the seam's (the environment's BUN_FEATURE_FLAG_SYNTHETIC_MEMORY_LIMIT, else none),
// so that setting it back restores both
const SYNTH = Symbol.for("arbace.syntheticAllocationLimit");
const syntheticLimit = web.get("$syntheticAllocationLimit");
export function setSyntheticAllocationLimitForTesting(n: any): number {
  const v = n === undefined ? Infinity : Number(n);
  Object.defineProperty(globalThis, SYNTH, { value: v, writable: true, configurable: true, enumerable: false });
  return syntheticLimit(v);
}

// createStatsForIno(ino, bigint): a Stats (BigIntStats when bigint) whose other fields are zero and whose ino is the unsigned
// 64-bit value as Node's stat has it from libuv: a double for Stats (static_cast<double>(uint64_t), no clamp to INT64_MAX),
// the int64 with the same bits for BigIntStats (static_cast<int64_t>(uint64_t)), 2^63 and above negative
export function createStatsForIno(ino: any, bigint?: any): any {
  const u = BigInt.asUintN(64, BigInt(ino));
  if (bigint) {
    const o: any = {};
    for (const k of ["dev", "mode", "nlink", "uid", "gid", "rdev", "blksize", "size", "blocks", "atimeMs", "mtimeMs", "ctimeMs", "birthtimeMs"]) o[k] = 0;
    o.ino = BigInt.asIntN(64, u);
    return new (nodefs as any).BigIntStats(o);
  }
  return new (nodefs as any).Stats(0, 0, 0, 0, 0, 0, 0, Number(u), 0, 0, 0, 0, 0, 0);
}

// memfd_create(size): the descriptor of an anonymous file of that many bytes, read and write, held by no name: Linux's memfd as
// the guest has it, a file of the guest's temporary directory made, opened and unlinked at once (its bytes go with the
// descriptor), so no path of the guest or the host stays
let memfdCount = 0;
export function memfd_create(size?: any): number {
  const dir = (globalThis as any).process.env.TMPDIR || "/tmp";
  const path = dir + "/.memfd-" + (globalThis as any).process.pid + "-" + ++memfdCount + "-" + Math.floor(Math.random() * 1e9);
  const fd = nodefs.openSync(path, "wx+");
  nodefs.unlinkSync(path);
  if (size > 0) nodefs.ftruncateSync(fd, Number(size));
  return fd;
}

// translateUVErrorToE(code) and translateNtStatusToE(status): libuv's and NT's error tables are Windows' alone; on any other
// system they answer undefined, as Bun's hooks do
export function translateUVErrorToE(_code: any): undefined {
  return undefined;
}
export function translateNtStatusToE(_status: any): undefined {
  return undefined;
}

export const stringsInternals = {
  // bun.strings.toUTF16AllocForReal(..., sentinel = true): UTF-8 read as UTF-16, each bad sequence one U+FFFD
  toUTF16AllocSentinel(bytes: any): string {
    return new TextDecoder().decode(bytes);
  },
};

// socketFaultInjection: the build without the fault hooks answers available() false and nothing else
export const socketFaultInjection = {
  available(): boolean {
    return false;
  },
  set(_rule: any): never {
    throw new Error("socketFaultInjection is not compiled into this build");
  },
  clear(): never {
    throw new Error("socketFaultInjection is not compiled into this build");
  },
};

// fileSinkInternals.liveCount(): the FileSinks holding their resources (Bun's native FileSinks alive): the layer's sinks not yet
// ended, closed or failed (bun/io.ts)
export const fileSinkInternals = { liveCount: (): number => liveSinks() };

// proxyInternals (queue 695; proxy.test.ts's "proxy resolution"): noProxyMatches(list, hostname, port), whether fetch's NO_PROXY
// reading of list exempts the host on that port; proxyFor(env, url), the value of the variable fetch's environment proxy takes for
// url under an environment of exactly env, or null; both fetch's own (the serve glue's, by fetch's hidden hooks). parseURL(href):
// the userinfo, host and port of an HTTP client's URL as the test states them, without the URL standard's normalising: a scheme
// starts the authority only when `://` follows it; the authority ends at /, ? or #, and at \ too for http, https, ws, wss, ftp
// and file; the userinfo ends at its last @ and splits at its first :; the host keeps an IPv6 address's brackets, the port is
// what follows the host's first :, as written. Nothing fetch reads goes through it: a request's URL is the URL standard's first.
const fetchProxy = (): any => {
  const f: any = (globalThis as any).Bun?.fetch ?? globalThis.fetch;
  const hooks = f?.[Symbol.for("arbace.fetch.proxyInternals")];
  if (!hooks) throw new Error("proxyInternals: fetch's hooks are not installed");
  return hooks;
};
const specialSchemes = ["http", "https", "ws", "wss", "ftp", "file"];
export const proxyInternals = {
  noProxyMatches: (list: string, hostname: string, port: number): boolean => fetchProxy().noProxyMatches(list, hostname, port),
  proxyFor: (env: Record<string, string>, url: string): string | null => fetchProxy().proxyFor(env, url),
  parseURL(href: string): { username: string; password: string; hostname: string; port: string; pathname: string } {
    const s = String(href);
    const m = /^([A-Za-z][A-Za-z0-9+.-]*):\/\//.exec(s);
    const rest = m ? s.slice(m[0].length) : s;
    const ends = m && specialSchemes.includes(m[1].toLowerCase()) ? /[\/?#\\]/ : /[\/?#]/;
    const end = rest.search(ends);
    const auth = end < 0 ? rest : rest.slice(0, end);
    const tail = end < 0 ? "" : rest.slice(end);
    const at = auth.lastIndexOf("@");
    const info = at < 0 ? "" : auth.slice(0, at), hostport = auth.slice(at + 1);
    const colon = info.indexOf(":");
    const bracket = hostport.startsWith("[") ? hostport.indexOf("]") : -1;
    const hostEnd = bracket >= 0 ? bracket + 1 : hostport.indexOf(":") < 0 ? hostport.length : hostport.indexOf(":");
    return {
      username: colon < 0 ? info : info.slice(0, colon),
      password: colon < 0 ? "" : info.slice(colon + 1),
      hostname: hostport.slice(0, hostEnd),
      port: hostport[hostEnd] === ":" ? hostport.slice(hostEnd + 1) : "",
      pathname: tail.replace(/[?#].*$/s, ""),
    };
  },
};
// subprocessInternals.closeStdinWriter(PROC): the pipe to a Bun.spawn child's stdin closed, as its end() would, whether the script
// read proc.stdin or not (false when there is none open); injectStdioReadError breaks Bun's native pipe reader: refused
export const subprocessInternals = {
  closeStdinWriter: (p: any): boolean => sub.closeStdinWriter(p),
  injectStdioReadError: notProvided("subprocessInternals.injectStdioReadError"),
};
// createSocketPair(): a connected pair of non-blocking Unix stream sockets, two descriptors of the guest's own ([a, b])
export const createSocketPair = (): [number, number] => fsn.socketPair();

// setSocketOptions(socket, 1 | 2, size): the size of the send (1) or the receive buffer (2) the kernel keeps for a connection of
// the guest's own: a socket of Bun.connect or Bun.listen, a ServerWebSocket, a WebSocket, a node:net socket (a node:http request's
// among them), or a WebSocket of the ws package by its stream
export function setSocketOptions(socket: any, option: any, size: any): void {
  if (arguments.length < 3) throw new TypeError("setSocketOptions takes a socket, 1 or 2, and a size");
  const s = socket?._socket ?? socket;
  const set = s?.[Symbol.for("arbace.socket.buffer")];
  if (option !== 1 && option !== 2) throw new TypeError("setSocketOptions: the option is 1 (the send buffer) or 2 (the receive buffer)");
  if (typeof set !== "function" || !set.call(s, option, size | 0)) throw new Error("setSocketOptions: not a connected socket");
}

// highwayStringsForTesting(name, haystack, ...): the byte-search kernels of the string library, by name. Positions are in
// bytes (code units for the 16-bit ones); an absent byte is the haystack's length, an absent needle -1.
const hwKernels: Record<string, (h: Uint8Array, a: any, b?: any) => number> = {
  indexOfChar(h, c) {
    const i = h.indexOf(c);
    return i < 0 ? h.length : i;
  },
  lastIndexOfChar(h, c) {
    const i = h.lastIndexOf(c);
    return i < 0 ? h.length : i;
  },
  countChar(h, c) {
    let n = 0;
    for (let i = h.indexOf(c); i >= 0; i = h.indexOf(c, i + 1)) n++;
    return n;
  },
  indexOfNotChar(h, c) {
    for (let i = 0; i < h.length; i++) if (h[i] !== c) return i;
    return h.length;
  },
  indexOfAny(h, set) {
    const t = new Uint8Array(256);
    for (let i = 0; i < set.length; i++) t[set[i]] = 1;
    for (let i = 0; i < h.length; i++) if (t[h[i]]) return i;
    return h.length;
  },
  lastIndexOfAny(h, set) {
    const t = new Uint8Array(256);
    for (let i = 0; i < set.length; i++) t[set[i]] = 1;
    for (let i = h.length - 1; i >= 0; i--) if (t[h[i]]) return i;
    return h.length;
  },
  memmem(h, n) {
    if (n.length === 0) return 0;
    return Buffer.prototype.indexOf.call(h, n);
  },
  memrmem(h, n) {
    if (n.length === 0) return h.length;
    return Buffer.prototype.lastIndexOf.call(h, n);
  },
  memmem16(h, n) {
    return find16(h, n, false);
  },
  memrmem16(h, n) {
    return find16(h, n, true);
  },
  // scannerRunStops(text, out): three bitmaps (a name's run, a blank's run, a string's run), a bit a byte of the text
  // padded to 64, set where the run stops; the end of the text stops every run
  scannerRunStops(text, out) {
    const planeLen = Math.ceil(text.length / 64) * 8;
    if (out.length < planeLen * 3) throw new RangeError("output buffer too small");
    out.fill(0, 0, planeLen * 3);
    const bits = planeLen * 8;
    for (let i = 0; i < bits; i++) {
      const b = i < text.length ? text[i] : -1;
      const name = (b >= 0x30 && b <= 0x39) || (b >= 0x41 && b <= 0x5a) || (b >= 0x61 && b <= 0x7a) || b === 0x5f || b === 0x24;
      const m = 1 << (i & 7);
      const at = i >> 3;
      if (!name) out[at] |= m;
      if (b !== 0x20 && b !== 0x09) out[planeLen + at] |= m;
      if (b === -1 || b === 0x22 || b === 0x27 || b === 0x60 || b === 0x24 || b === 0x5c || b < 0x20 || b >= 0x80) {
        out[2 * planeLen + at] |= m;
      }
    }
    return 0;
  },
  // lineStarts(text, out): the offset after each line feed, as 32-bit words; the count
  lineStarts(text, out) {
    const dv = new DataView(out.buffer, out.byteOffset, out.byteLength);
    const cap = out.byteLength >> 2;
    let n = 0;
    for (let i = text.indexOf(0x0a); i >= 0; i = text.indexOf(0x0a, i + 1)) {
      if (n >= cap) throw new RangeError("output buffer too small");
      dv.setUint32(n * 4, i + 1, true);
      n++;
    }
    return n;
  },
  // oddBlocks(text, out): a 64-bit word per 4096 bytes, a bit per block of 64 holding a byte that is not plain text
  oddBlocks(text, out) {
    const words = Math.ceil(text.length / 4096);
    if (out.byteLength < words * 8) throw new RangeError("output buffer too small");
    const lo = new Uint32Array(words * 2);
    for (let i = 0; i < text.length; i++) {
      const b = text[i];
      if ((b >= 0x20 && b <= 0x7e && b !== 0x5c) || b === 0x09 || b === 0x0a || b === 0x0d) continue;
      const bit = (i >> 6) & 63;
      lo[(i >> 12) * 2 + (bit >> 5)] |= 1 << (bit & 31);
      i = ((i >> 6) + 1) * 64 - 1;
    }
    const dv = new DataView(out.buffer, out.byteOffset, out.byteLength);
    for (let w = 0; w < words * 2; w++) dv.setUint32(w * 4, lo[w] >>> 0, true);
    return 0;
  },
};

// find16: the first (last) place the little-endian 16-bit units of n are in those of h, in units, -1 for none; the bytes may
// start at an odd address (copied out)
function find16(h: Uint8Array, n: Uint8Array, last: boolean): number {
  const hu = units16(h);
  const nu = units16(n);
  const m = nu.length;
  if (m === 0) return last ? hu.length : 0;
  const c = last ? -1 : 1;
  const from = last ? hu.length - m : 0;
  const first = nu[0];
  for (let i = from; i >= 0 && i + m <= hu.length; i += c) {
    if (hu[i] !== first) continue;
    let j = 1;
    while (j < m && hu[i + j] === nu[j]) j++;
    if (j === m) return i;
  }
  return -1;
}

function units16(b: Uint8Array): Uint16Array {
  const n = b.length >> 1;
  const out = new Uint16Array(n);
  for (let i = 0; i < n; i++) out[i] = b[2 * i] | (b[2 * i + 1] << 8);
  return out;
}

export function highwayStringsForTesting(name: string, a: any, b?: any, c?: any): number {
  const k = hwKernels[name];
  if (!k) throw new TypeError("unknown kernel: " + String(name));
  return k(a, b, c);
}

// setSQLiteColumnNameTransform(statement, fn): what Bun.sql's SQLite adapter uses for transform.column.from (JS11.4l): fn
// turns each column name of a bun:sqlite Statement into its rows' key, called once a name until the names change, its result
// converted to a string, what it throws ending the run; null or undefined removes it, another value is a TypeError
export function setSQLiteColumnNameTransform(statement: any, fn: any): void {
  sq.setColumnNameTransform(statement, fn);
}

export { highlightJavaScript, highlightJavaScriptRedacted };

// The hooks with no counterpart here (Bun's bundler, shell, installer, CSS, HTTP/2 and HTTP/3 clients, its module cache, its timer
// heap, Windows's errors): a test file that imports one loads, and what uses it refuses by name, so the file's other tests run
// (JS11.4). Its value stands for a function and for an object of functions alike: a member read off it refuses in its turn.
function parked(name: string): any {
  const refuse = (): never => {
    const e: any = new Error("Arbace's Bun layer does not provide bun:internal-for-testing's " + name + " (parked: Bun's own internals)");
    e.code = "ERR_BUILTIN_NOT_PROVIDED";
    throw e;
  };
  return new Proxy(function () {}, {
    get: (t: any, k) => (typeof k === "symbol" || k === "then" || k in t ? t[k] : parked(name + "." + k)),
    apply: refuse,
    construct: refuse,
  });
}
const parkedHooks = Object.fromEntries(`
  Dequeue SQL addBlockedSPKIForTesting arrayBufferViewHasBuffer bindgen bundlerWorkerLiveCount byteStreamInternals
  bytecodeOrderNames canonicalizeIP clearBlockedSPKIsForTesting cssInternals dgramInternals
  dnsCacheSeed dnsGetaddrinfoError dnsIsAllLoopbackOfOneFamily dnsIsLocalhostName duplexTLSInternals emitMemoryPressure
  escapePowershell fetchH2Internals fetchH3Internals frameworkRouterInternals getCounters
  getDevServerDeinitCount getEventLoopStats getWebStreamState hostedGitInfo iniInternals install_test_helpers
  internalModuleBytecode internalModulesLoadedFromBytecode internalSourceMap isArchitectureMatch
  isMemoryPressureWatcherInstalled isOperatingSystemMatch
  isolatedModuleCacheSourceType linearFifoOrderedRemoveProbe memoryPressurePsiFilter
  memoryPressurePsiTrigger memoryPressureWatcherHasOsBackend namedPipeInternals napiThreadsafeFunctionLiveCount
  nativeFrameForTesting noOpForTesting npm_manifest_test_helpers patchInternals readTarball
  semverIntersects setMaxMarkdownBlockBytesForTesting shellInternals sigactionLayout
  sourceHasLineStarts spawnThreadsForTesting sslCtxLiveCount structuredCloneAdvanced
  upgrade_test_helpers
`.trim().split(/\s+/).map(name => [name, parked(name)]));

export default {
  ...parkedHooks,
  exposedInternals,
  isASANEnabled,
  crash_handler,
  jscInternals,
  timerInternals,
  escapeRegExp,
  escapeRegExpForPackageNameMatching,
  xxHash3ForTesting,
  hasNonReifiedStatic,
  BunString_threadIsolatedCopyRefCountDelta,
  BunString_makeThreadShareableRefCountDelta,
  decodeURIComponentSIMD,
  lowercaseHeaderNameSIMD,
  setSyntheticAllocationLimitForTesting,
  isModuleResolveFilenameSlowPathEnabled,
  createStatsForIno, memfd_create, translateUVErrorToE, translateNtStatusToE,
  stringsInternals,
  setSocketOptions,
  socketFaultInjection,
  fileSinkInternals,
  proxyInternals,
  createSocketPair, subprocessInternals,
  highwayStringsForTesting,
  highlightJavaScript,
  highlightJavaScriptRedacted,
  setSQLiteColumnNameTransform,
};
