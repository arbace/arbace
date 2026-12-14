// node:net (doc/js/SPEC.md §17.2's JS10.13) as Node's documentation states it (net.md): Socket (a Duplex over a TCP
// connection: connect, write with its callback, end as the half-close, allowHalfOpen, pause and resume as the reader's
// backpressure, setEncoding, setTimeout and 'timeout', setNoDelay, setKeepAlive, address, the remote and local addresses,
// bytesRead and bytesWritten, ref and unref, resetAndDestroy, 'connect', 'ready', 'close' with hadError), Server (listen
// on a port with its host, backlog and callback, 'listening', 'connection', 'close', address, close with its callback,
// getConnections, maxConnections, ref and unref), createServer, connect and createConnection, isIP, isIPv4, isIPv6,
// SocketAddress, BlockList, the auto-select-family defaults. Over the natives of node_net.go (arbace:native/nodenet): TCP on
// the loopback alone (JSS75 (a)); a host beyond it is ERR_ACCESS_DENIED; a path a unix socket inside the sandbox's mounts (JS11.4 U,
// JSS87 (a): a server's in a read-write mount, a client's resolving inside the mounts, ENOENT outside). Arbace's own, from
// the documentation.
import EventEmitter from "node:events";
import { Buffer } from "node:buffer";
import { Duplex } from "node:stream";
import nn from "arbace:native/nodenet";
import { argType, nodeError, nextTick, outOfRange, validateFunction } from "arbace:layer/internal/errors";

// ---- addresses ---------------------------------------------------------------------------------------------------------

const v4seg = "(?:25[0-5]|2[0-4][0-9]|1[0-9][0-9]|[1-9][0-9]|[0-9])";
const v4re = new RegExp("^" + v4seg + "(?:\\." + v4seg + "){3}$");

export function isIPv4(s: any): boolean {
  return typeof s === "string" && v4re.test(s);
}

export function isIPv6(s: any): boolean {
  if (typeof s !== "string") return false;
  let t = s;
  const pct = t.indexOf("%");
  if (pct >= 0) {
    // Node's zone id: one or more of letters, digits, "-", "." and ":"
    if (!/^[0-9a-zA-Z.:-]+$/.test(t.slice(pct + 1))) return false;
    t = t.slice(0, pct);
  }
  if (t.length < 2) return false;
  const dbl = t.indexOf("::");
  if (dbl >= 0 && t.indexOf("::", dbl + 1) >= 0) return false;
  let parts = t.split(":");
  let groups = 0;
  for (let i = 0; i < parts.length; i++) {
    const p = parts[i];
    if (p === "") continue;
    if (i === parts.length - 1 && p.includes(".")) {
      if (!isIPv4(p)) return false;
      groups += 2;
      continue;
    }
    if (!/^[0-9a-fA-F]{1,4}$/.test(p)) return false;
    groups++;
  }
  if (dbl >= 0) {
    if ((t.startsWith(":") && !t.startsWith("::")) || (t.endsWith(":") && !t.endsWith("::"))) return false;
    return groups <= 7;
  }
  if (t.startsWith(":") || t.endsWith(":")) return false;
  return groups === 8;
}

export function isIP(s: any): number {
  if (isIPv4(s)) return 4;
  if (isIPv6(s)) return 6;
  return 0;
}

let autoSelect = true;
let autoSelectTimeout = 250;
export function getDefaultAutoSelectFamily(): boolean {
  return autoSelect;
}
export function setDefaultAutoSelectFamily(v: any): void {
  if (typeof v !== "boolean") throw argType("value", "of type boolean", v);
  autoSelect = v;
}
export function getDefaultAutoSelectFamilyAttemptTimeout(): number {
  return autoSelectTimeout;
}
export function setDefaultAutoSelectFamilyAttemptTimeout(v: any): void {
  if (typeof v !== "number" || !Number.isInteger(v)) throw argType("value", "of type number", v);
  if (v < 1) throw outOfRange("value", ">= 1", v);
  autoSelectTimeout = v < 10 ? 10 : v;
}

export class SocketAddress {
  #address: string;
  #port: number;
  #family: string;
  #flowlabel: number;
  constructor(options: any = {}) {
    if (options === null || typeof options !== "object") throw argType("options", "of type object", options);
    const family = options.family ?? "ipv4";
    if (family !== "ipv4" && family !== "ipv6") throw nodeError(TypeError, "ERR_INVALID_ARG_VALUE", "The property 'options.family' must be one of: 'ipv4', 'ipv6'. Received '" + family + "'");
    const address = options.address ?? (family === "ipv4" ? "127.0.0.1" : "::");
    if (typeof address !== "string") throw argType("options.address", "of type string", address);
    const port = options.port ?? 0;
    if (typeof port !== "number" || !Number.isInteger(port) || port < 0 || port > 65535) {
      throw nodeError(RangeError, "ERR_SOCKET_BAD_PORT", "options.port should be >= 0 and < 65536. Received " + port + ".");
    }
    this.#address = address;
    this.#port = port;
    this.#family = family;
    this.#flowlabel = options.flowlabel ?? 0;
  }
  get address() { return this.#address; }
  get port() { return this.#port; }
  get family() { return this.#family; }
  get flowlabel() { return this.#flowlabel; }
  toJSON() { return { address: this.#address, port: this.#port, family: this.#family, flowlabel: this.#flowlabel }; }
  static isSocketAddress(v: any): boolean { return v instanceof SocketAddress; }
  static parse(input: string): SocketAddress | undefined {
    try {
      const u = new URL("http://" + input);
      const host = u.hostname.startsWith("[") ? u.hostname.slice(1, -1) : u.hostname;
      return new SocketAddress({ address: host, port: u.port ? Number(u.port) : 0, family: isIPv6(host) ? "ipv6" : "ipv4" });
    } catch {
      return undefined;
    }
  }
}

function v4num(a: string): number {
  return a.split(".").reduce((n, p) => n * 256 + Number(p), 0);
}
function v6big(a: string): bigint {
  let t = a;
  const pct = t.indexOf("%");
  if (pct >= 0) t = t.slice(0, pct);
  let tail: number[] = [];
  const last = t.slice(t.lastIndexOf(":") + 1);
  if (last.includes(".")) {
    const n = v4num(last);
    tail = [n >>> 16, n & 0xffff];
    t = t.slice(0, t.lastIndexOf(":") + 1) + "0:0";
  }
  const [h, l] = t.includes("::") ? t.split("::") : [t, undefined];
  const hs = h ? h.split(":") : [];
  const ls = l !== undefined && l ? l.split(":") : [];
  const fill = 8 - hs.length - ls.length;
  const all = [...hs, ...(l !== undefined ? Array(fill).fill("0") : []), ...ls].map(x => parseInt(x || "0", 16));
  if (tail.length) { all[6] = tail[0]; all[7] = tail[1]; }
  return all.reduce((n, g) => (n << 16n) | BigInt(g), 0n);
}

function addrKey(a: string, fam: string): [bigint, number] {
  if (fam === "ipv6") {
    if (isIPv4(a)) return [0xffff00000000n | BigInt(v4num(a)), 128];
    return [v6big(a), 128];
  }
  if (isIPv6(a)) {
    const b = v6big(a);
    if (b >> 32n === 0xffffn) return [b & 0xffffffffn, 32];
    return [-1n, 32];
  }
  return [BigInt(v4num(a)), 32];
}

export class BlockList {
  #rules: any[] = [];
  #addr(a: any, family: any): [string, string] {
    if (a instanceof SocketAddress) return [a.address, a.family];
    if (typeof a !== "string") throw argType("address", "of type string or an instance of SocketAddress", a);
    const f = family ?? "ipv4";
    if (f !== "ipv4" && f !== "ipv6") throw nodeError(TypeError, "ERR_INVALID_ARG_VALUE", "The argument 'family' must be one of: 'ipv4', 'ipv6'. Received '" + f + "'");
    return [a, f];
  }
  addAddress(address: any, family?: any) {
    const [a, f] = this.#addr(address, family);
    this.#rules.unshift({ kind: "address", a, f, text: `Address: ${f === "ipv6" ? "IPv6" : "IPv4"} ${a}` });
  }
  addRange(start: any, end: any, family?: any) {
    const [s, f] = this.#addr(start, family);
    const [e] = this.#addr(end, family);
    if (addrKey(s, f)[0] > addrKey(e, f)[0]) throw nodeError(RangeError, "ERR_INVALID_ARG_VALUE", "The argument 'start' must come before end. Received " + s);
    this.#rules.unshift({ kind: "range", s, e, f, text: `Range: ${f === "ipv6" ? "IPv6" : "IPv4"} ${s}-${e}` });
  }
  addSubnet(net: any, prefix: any, family?: any) {
    const [n, f] = this.#addr(net, family);
    const max = f === "ipv6" ? 128 : 32;
    if (typeof prefix !== "number") throw argType("prefix", "of type number", prefix);
    if (!Number.isInteger(prefix) || prefix < 0 || prefix > max) throw outOfRange("prefix", ">= 0 && <= " + max, prefix);
    this.#rules.unshift({ kind: "subnet", n, p: prefix, f, text: `Subnet: ${f === "ipv6" ? "IPv6" : "IPv4"} ${n}/${prefix}` });
  }
  check(address: any, family?: any): boolean {
    let a: string, f: string;
    try {
      [a, f] = this.#addr(address, family);
    } catch (e) {
      throw e;
    }
    if (f === "ipv4" ? !isIPv4(a) : !isIPv6(a)) return false;
    for (const r of this.#rules) {
      const [k, bits] = addrKey(a, r.f);
      if (k < 0n) continue;
      if (r.kind === "address") {
        if (addrKey(r.a, r.f)[0] === k) return true;
      } else if (r.kind === "range") {
        if (k >= addrKey(r.s, r.f)[0] && k <= addrKey(r.e, r.f)[0]) return true;
      } else {
        const shift = BigInt(bits - r.p);
        if (addrKey(r.n, r.f)[0] >> shift === k >> shift) return true;
      }
    }
    return false;
  }
  get rules(): string[] {
    return this.#rules.map(r => r.text);
  }
  toJSON() {
    return this.rules;
  }
  static isBlockList(v: any): boolean {
    return v instanceof BlockList;
  }
}

// ---- Socket ------------------------------------------------------------------------------------------------------------

const kId = Symbol("arbace.socket.id");
const kOnEvent = Symbol("arbace.socket.event");
const kWrites = Symbol("arbace.socket.writes");
const kTimeout = Symbol("arbace.socket.timeout");
const kServer = Symbol("arbace.socket.server");

function errAccess(host: string): any {
  return nodeError(Error, "ERR_ACCESS_DENIED", "the sandbox allows only loopback addresses (127.0.0.1, ::1, localhost): " + host);
}

function validPort(p: any, allowZero = true): number {
  let n = p;
  if (typeof p === "string" && p.trim() !== "" && /^[0-9]+$/.test(p.trim())) n = Number(p);
  if (typeof n !== "number" || !Number.isInteger(n) || n < 0 || n > 65535 || (!allowZero && n === 0)) {
    throw nodeError(RangeError, "ERR_SOCKET_BAD_PORT", (allowZero ? "Port" : "Port") + " should be >= 0 and < 65536. Received " +
      (typeof p === "string" ? "type string ('" + p + "')" : typeof p === "number" ? "type number (" + p + ")" : String(p)) + ".");
  }
  return n;
}

export function Socket(this: any, options?: any): any {
  if (!(this instanceof Socket)) return new (Socket as any)(options);
  if (typeof options === "number") options = { fd: options };
  options = Object.assign({}, options || {});
  const halfOpen = !!options.allowHalfOpen;
  (Duplex as any).call(this, {
    allowHalfOpen: true,
    emitClose: false,
    autoDestroy: true,
    decodeStrings: false,
    highWaterMark: options.highWaterMark,
    readableHighWaterMark: options.readableHighWaterMark,
    writableHighWaterMark: options.writableHighWaterMark,
    // a socket made not readable or not writable (Node's net.Socket takes them as the Duplex does; an agent that replays a proxy's
    // answer into a detached `new net.Socket({ writable: false })` relies on it)
    ...(options.readable === false ? { readable: false } : null),
    ...(options.writable === false ? { writable: false } : null),
  });
  this.allowHalfOpen = halfOpen;
  this[kId] = 0;
  this[kWrites] = [];
  this[kTimeout] = null;
  this._timeoutMs = 0;
  this.connecting = false;
  this._hadError = false;
  this.bytesRead = 0;
  this._bytesWritten = 0;
  this._addrs = null;
  this._host = null;
  this._unref = false;
  this._pendingData = null;
  this.server = null;
  this._server = null;
  this[kOnEvent] = (kind: string, id: number, a: any, b: any) => onEvent(this, kind, a, b);
  if (options.handle && typeof options.handle === "object" && options.handle[kId]) {
    adopt(this, options.handle[kId]);
  }
  if (!halfOpen) {
    this.on("end", () => nextTick(() => {
      const w = this._writableState;
      if (!w.ended && !w.ending && !this.destroyed) this.end();
    }));
  }
  if (options.signal) {
    const sig = options.signal;
    const abort = () => this.destroy(new (globalThis as any).DOMException("The operation was aborted", "AbortError"));
    if (sig.aborted) nextTick(abort);
    else sig.addEventListener("abort", abort, { once: true });
  }
}
Object.setPrototypeOf(Socket.prototype, Duplex.prototype);
Object.setPrototypeOf(Socket, Duplex);
const SP: any = Socket.prototype;

function adopt(sock: any, id: number): void {
  sock[kId] = id;
  nn.start(id, sock[kOnEvent]);
  sock._addrs = nn.addrs(id);
  if (sock._unref) nn.refSocket(id, false);
}

function touch(sock: any): void {
  if (sock[kTimeout] !== null) {
    clearTimeout(sock[kTimeout]);
    sock[kTimeout] = null;
  }
  if (sock._timeoutMs > 0 && !sock.destroyed) {
    sock[kTimeout] = setTimeout(() => {
      sock[kTimeout] = null;
      if (!sock.destroyed) sock.emit("timeout");
    }, sock._timeoutMs);
    if (typeof sock[kTimeout]?.unref === "function") sock[kTimeout].unref();
  }
}

function onEvent(sock: any, kind: string, a: any, b: any): void {
  switch (kind) {
    case "connect": {
      sock.connecting = false;
      sock._addrs = nn.addrs(sock[kId]);
      if (sock._unref) nn.refSocket(sock[kId], false);
      touch(sock);
      const pend = sock._pendingData;
      sock._pendingData = null;
      if (pend) for (const p of pend) p.go();
      if (sock._writableState.ending && !sock._writableState.finished && sock._finalPending) {
        const f = sock._finalPending;
        sock._finalPending = null;
        f();
      }
      sock.emit("connect");
      sock.emit("ready");
      if (sock._readableState.flowing !== false && !sock.isPaused?.()) nn.resume(sock[kId]);
      break;
    }
    case "data": {
      const buf = Buffer.from(a.buffer, a.byteOffset, a.byteLength);
      sock.bytesRead += buf.length;
      touch(sock);
      if (!sock.push(buf)) nn.pause(sock[kId]);
      break;
    }
    case "end":
      sock.push(null);
      // as Node's onStreamRead does: a socket nobody reads, with nothing buffered, ends at once (and closes)
      sock.read(0);
      break;
    case "error":
      sock.connecting = false;
      sock._hadError = true;
      sock.destroy(a);
      break;
    case "written": {
      const cb = sock[kWrites].shift();
      if (b) {
        sock._hadError = true;
        if (cb) cb(b);
        else sock.destroy(b);
      } else {
        sock._bytesWritten += a;
        touch(sock);
        if (cb) cb();
      }
      break;
    }
    case "ended": {
      const cb = sock._endCb;
      sock._endCb = null;
      if (cb) cb(a || null);
      break;
    }
  }
}

SP._read = function (this: any) {
  if (this[kId] && !this.connecting) nn.resume(this[kId]);
};

SP._write = function (this: any, chunk: any, encoding: any, cb: any) {
  if (this.connecting || !this[kId]) {
    (this._pendingData ??= []).push({ go: () => this._write(chunk, encoding, cb), cb });
    return;
  }
  const bytes = typeof chunk === "string" ? Buffer.from(chunk, encoding) : chunk;
  this[kWrites].push(cb);
  if (!nn.write(this[kId], bytes)) {
    this[kWrites].pop();
    cb(nodeError(Error, "EPIPE", "This socket has been ended by the other party"));
  }
};

SP._final = function (this: any, cb: any) {
  if (this.connecting || !this[kId]) {
    this._finalPending = () => this._final(cb);
    return;
  }
  this._endCb = cb;
  if (!nn.end(this[kId])) {
    this._endCb = null;
    cb();
  }
};

SP._destroy = function (this: any, err: any, cb: any) {
  if (this[kTimeout] !== null) {
    clearTimeout(this[kTimeout]);
    this[kTimeout] = null;
  }
  const id = this[kId];
  this.connecting = false;
  if (id) nn.destroy(id, !!this._reset);
  const srv = this._server;
  if (srv) srv._dropConnection(this);
  const writes = this[kWrites], waiting = this._pendingData;
  this[kWrites] = [];
  this._pendingData = null;
  cb(err);
  const hadError = !!err || this._hadError;
  nextTick(() => {
    // the writes the connection had not taken: each one's callback is called before 'close', as Node's are when the handle's
    // close cancels them; a write that waited for a connection that never came is told so
    for (const w of writes) if (w) w(null);
    if (waiting) for (const w of waiting) w.cb(err ?? nodeError(Error, "ERR_SOCKET_CLOSED_BEFORE_CONNECTION", "Socket closed before the connection was established"));
    this.emit("close", hadError);
    if (srv) srv._maybeClosed();
  });
};

SP.connect = function (this: any, ...args: any[]) {
  let opts: any, cb: any;
  if (args.length && typeof args[args.length - 1] === "function") cb = args.pop();
  if (args[0] !== null && typeof args[0] === "object") opts = args[0];
  else if (typeof args[0] === "string" && !/^[0-9]+$/.test(args[0])) opts = { path: args[0] };
  else opts = { port: args[0], host: args[1] };
  if (cb) this.once("connect", cb);
  if (this.destroyed) {
    this._readableState.destroyed = this._writableState.destroyed = false;
    (this as any)._undestroy?.();
  }
  // a path: a unix socket (JS11.4 U, the user's JSS87 (a)), reached when it resolves inside the sandbox's mounts (ENOENT outside)
  if (opts.path != null) {
    const p = String(opts.path);
    if (opts.timeout) this.setTimeout(opts.timeout);
    this._path = p;
    this.connecting = true;
    this[kId] = nn.connect("", 0, this[kOnEvent], p);
    return this;
  }
  if (opts.port === undefined || opts.port === null) {
    throw nodeError(TypeError, "ERR_MISSING_ARGS", 'The "options" or "port" or "path" argument must be specified');
  }
  const port = validPort(opts.port);
  let host = opts.host == null || opts.host === "" ? "localhost" : String(opts.host);
  if (host === "::" || host === "0.0.0.0") host = "localhost";
  if (opts.timeout) this.setTimeout(opts.timeout);
  if (opts.noDelay) this._noDelay = true;
  if (opts.keepAlive) this._keepAlive = [true, opts.keepAliveInitialDelay ?? 0];
  this._host = host;
  this.connecting = true;
  if (!nn.isLoopback(host)) {
    this.connecting = false;
    nextTick(() => this.destroy(errAccess(host)));
    return this;
  }
  const lookup = isIP(host) ? host : host === "localhost" ? "127.0.0.1" : host;
  nextTick(() => this.emit("lookup", null, lookup, isIP(lookup) || 4, host));
  this[kId] = nn.connect(host, port, this[kOnEvent]);
  return this;
};

SP.setTimeout = function (this: any, ms: any, cb?: any) {
  if (typeof ms !== "number" || ms < 0 || !Number.isFinite(ms)) {
    if (typeof ms !== "number") throw argType("msecs", "of type number", ms);
    throw outOfRange("msecs", "a non-negative finite number", ms);
  }
  this._timeoutMs = ms;
  if (cb !== undefined) {
    validateFunction(cb, "callback");
    if (ms === 0) this.removeListener("timeout", cb);
    else this.once("timeout", cb);
  }
  touch(this);
  return this;
};

SP.setNoDelay = function (this: any, on = true) {
  if (this[kId] && !this.connecting) nn.setNoDelay(this[kId], !!on);
  return this;
};

SP.setKeepAlive = function (this: any, on = false, delay = 0) {
  if (this[kId] && !this.connecting) nn.setKeepAlive(this[kId], !!on, Number(delay) || 0);
  return this;
};

// the socket's buffers in the kernel, as bun:internal-for-testing's setSocketOptions sets them (net.go's connBuffer)
Object.defineProperty(SP, Symbol.for("arbace.socket.buffer"), {
  value(this: any, option: number, size: number): boolean { return !!this[kId] && !this.connecting && nn.setBuffer(this[kId], option, size); },
  writable: true, configurable: true,
});

SP.address = function (this: any) {
  const a = this._addrs;
  if (!a) return {};
  return { address: a[0], family: a[4], port: a[1] };
};

SP.ref = function (this: any) {
  this._unref = false;
  if (this[kId]) nn.refSocket(this[kId], true);
  return this;
};

SP.unref = function (this: any) {
  this._unref = true;
  if (this[kId]) nn.refSocket(this[kId], false);
  return this;
};

SP.resetAndDestroy = function (this: any) {
  this._reset = true;
  return this.destroy();
};

SP.destroySoon = function (this: any) {
  if (this.writable) this.end();
  if (this._writableState.finished) this.destroy();
  else this.once("finish", () => this.destroy());
};

SP.pause = function (this: any) {
  (Duplex.prototype as any).pause.call(this);
  if (this[kId] && !this.connecting) nn.pause(this[kId]);
  return this;
};

SP.resume = function (this: any) {
  (Duplex.prototype as any).resume.call(this);
  if (this[kId] && !this.connecting) nn.resume(this[kId]);
  return this;
};

SP.flush = function (this: any) {
  return true;
};

const getter = (name: string, fn: (this: any) => any) =>
  Object.defineProperty(SP, name, { get: fn, configurable: true, enumerable: false });
getter("remoteAddress", function () { return this._addrs?.[2]; });
getter("remotePort", function () { return this._addrs?.[3]; });
getter("remoteFamily", function () { return this._addrs?.[4]; });
getter("localAddress", function () { return this._addrs?.[0]; });
getter("localPort", function () { return this._addrs?.[1]; });
getter("localFamily", function () { return this._addrs?.[4]; });
getter("bytesWritten", function () { return this._bytesWritten + (this._writableState?.length ?? 0); });
getter("pending", function () { return !this[kId] || this.connecting; });
getter("timeout", function () { return this._timeoutMs || undefined; });
getter("bufferSize", function () { return this._writableState?.length ?? 0; });
getter("readyState", function () {
  if (this.connecting) return "opening";
  if (this.readable && this.writable) return "open";
  if (this.readable && !this.writable) return "readOnly";
  if (!this.readable && this.writable) return "writeOnly";
  return "closed";
});
Object.defineProperty(SP, "_handle", {
  get(this: any) { return this[kId] && !this.destroyed ? { fd: -1 } : null; },
  set(_v: any) {},
  configurable: true,
});
getter("_peername", function () { return this._addrs ? { address: this._addrs[2], family: this._addrs[4], port: this._addrs[3] } : undefined; });

// ---- Server ------------------------------------------------------------------------------------------------------------

export function Server(this: any, options?: any, listener?: any): any {
  if (!(this instanceof Server)) return new (Server as any)(options, listener);
  (EventEmitter as any).call(this);
  if (typeof options === "function") {
    listener = options;
    options = {};
  }
  options = options || {};
  if (typeof options !== "object") throw argType("options", "of type object", options);
  this._opts = options;
  this._ids = [];
  this._conns = new Set();
  this._addr = null;
  this._unref = false;
  this._closeCbs = [];
  this._closing = false;
  this.maxConnections = undefined;
  if (listener) this.on("connection", listener);
}
Object.setPrototypeOf(Server.prototype, EventEmitter.prototype);
Object.setPrototypeOf(Server, EventEmitter);
const VP: any = Server.prototype;

Object.defineProperty(VP, "listening", { get(this: any) { return this._ids.length > 0; }, configurable: true });
Object.defineProperty(VP, "connections", { get(this: any) { return this._conns.size; }, configurable: true });

// Under bun --hot (doc/js/SPEC.md §17.2, hot.go) a node:http or node:https server that listens where one of a run before it still
// does takes its listeners over, connections from then on its own (Bun's hot map; a plain node:net server is not in it).
const hotServers = new Map<string, any>();
function takeOver(server: any, at: string): boolean {
  if (!server._hotRun) return false;
  const was = hotServers.get(at);
  hotServers.set(at, server);
  if (was === undefined || was === server || was._hotRun >= server._hotRun || !was._ids.length) return false;
  server._ids = was._ids;
  server._addr = was._addr;
  was._ids = [];
  was._heir = server;
  for (const id of server._ids) nn.refServer(id, !server._unref);
  nextTick(() => server._emitListening());
  return true;
}
// acceptOn: a listener's connections go to the server that holds it now
const acceptOn = (server: any) => (id: number) => {
  while (server._heir) server = server._heir;
  server._accept(id);
};

VP.listen = function (this: any, ...args: any[]) {
  let cb: any;
  if (args.length && typeof args[args.length - 1] === "function") cb = args.pop();
  let port: any, host: any, path: any;
  const a0 = args[0];
  if (a0 !== null && typeof a0 === "object") {
    if (a0._handle || a0.fd !== undefined && a0.port === undefined && a0.path === undefined) {
      throw nodeError(Error, "ERR_INVALID_ARG_VALUE", "Arbace's Bun layer listens on a port alone (no handle or descriptor)");
    }
    port = a0.port;
    host = a0.host;
    path = a0.path;
    if (port === undefined && path === undefined && !("port" in a0)) {
      throw nodeError(TypeError, "ERR_INVALID_ARG_VALUE", "The argument 'options' must have the property \"port\" or \"path\". Received " + JSON.stringify(a0));
    }
  } else if (typeof a0 === "string" && !/^[0-9]+$/.test(a0)) {
    path = a0;
  } else {
    port = a0;
    if (typeof args[1] === "string") host = args[1];
  }
  if (cb) this.once("listening", cb);
  if (this._ids.length) throw nodeError(Error, "ERR_SERVER_ALREADY_LISTEN", "Listen method has been called more than once without closing.");
  // a path: a unix socket inside one of the sandbox's read-write mounts (JS11.4 U, the user's JSS87 (a)); EROFS in a read-only one,
  // ENOENT outside them; address() the path, as Node's
  if (path !== undefined) {
    const p = String(path);
    if (takeOver(this, "unix:" + p)) return this;
    let r: any;
    try {
      r = nn.listen("", 0, acceptOn(this), p);
    } catch (e: any) {
      nextTick(() => this.emit("error", e));
      return this;
    }
    this._ids.push(r[0]);
    this._addr = p;
    if (this._unref) nn.refServer(r[0], false);
    nextTick(() => this._emitListening());
    return this;
  }
  const p = port === undefined || port === null ? 0 : validPort(port);
  const h = host === undefined || host === null || host === "" ? "" : String(host);
  let dual = false, bindHost = h;
  if (h === "" || h === "::" || h === "0.0.0.0") {
    dual = h !== "0.0.0.0";
    bindHost = h === "0.0.0.0" ? "127.0.0.1" : "127.0.0.1";
  }
  if (!nn.isLoopback(bindHost)) {
    nextTick(() => this.emit("error", errAccess(bindHost)));
    return this;
  }
  if (takeOver(this, h + ":" + p)) return this;
  const onConn = acceptOn(this);
  let r: any;
  try {
    r = nn.listen(bindHost, p, onConn);
  } catch (e: any) {
    nextTick(() => this.emit("error", e));
    return this;
  }
  this._ids.push(r[0]);
  if (dual) {
    try {
      const r6 = nn.listen("::1", r[1], onConn);
      this._ids.push(r6[0]);
    } catch {}
  }
  if (h === "") this._addr = { address: "::", family: "IPv6", port: r[1] };
  else if (h === "::") this._addr = { address: "::", family: "IPv6", port: r[1] };
  else if (h === "0.0.0.0") this._addr = { address: "0.0.0.0", family: "IPv4", port: r[1] };
  else this._addr = { address: r[2], family: r[3], port: r[1] };
  if (this._unref) for (const id of this._ids) nn.refServer(id, false);
  nextTick(() => this._emitListening());
  return this;
};

// _emitListening: 'listening', unless close() ran before it was announced (Node's emitListeningNT and Bun's: nothing to
// announce for a server already closed; JS11.4 QD, fetch-leak.test.ts's "do not leak", whose callback reads address())
VP._emitListening = function (this: any) {
  if (this._ids.length) this.emit("listening");
};

VP._accept = function (this: any, id: number) {
  if (!this._ids.length || (this.maxConnections !== undefined && this._conns.size >= this.maxConnections)) {
    nn.destroy(id, false);
    if (this.maxConnections !== undefined) this.emit("drop", {});
    return;
  }
  const o = this._opts;
  const sock = new (Socket as any)({ allowHalfOpen: !!o.allowHalfOpen, highWaterMark: o.highWaterMark });
  sock.server = this;
  sock._server = this;
  this._conns.add(sock);
  adopt(sock, id);
  if (o.noDelay) sock.setNoDelay(true);
  if (o.keepAlive) sock.setKeepAlive(true, o.keepAliveInitialDelay ?? 0);
  if (o.pauseOnConnect) sock.pause();
  this.emit("connection", sock);
};

VP._dropConnection = function (this: any, sock: any) {
  this._conns.delete(sock);
};

VP._maybeClosed = function (this: any) {
  if (this._closing && this._conns.size === 0 && !this._ids.length) {
    this._closing = false;
    const cbs = this._closeCbs;
    this._closeCbs = [];
    nextTick(() => {
      for (const cb of cbs) cb();
      this.emit("close");
    });
  }
};

VP.close = function (this: any, cb?: any) {
  if (typeof cb === "function") {
    if (!this._ids.length && !this._closing) {
      nextTick(() => cb(nodeError(Error, "ERR_SERVER_NOT_RUNNING", "Server is not running.")));
    } else this._closeCbs.push(cb);
  }
  if (this._ids.length) {
    for (const id of this._ids) nn.close(id);
    this._ids = [];
    this._closing = true;
    this._maybeClosed();
  }
  return this;
};

VP[Symbol.asyncDispose] = function (this: any) {
  if (!this._ids.length) return Promise.resolve();
  return new Promise<void>(resolve => this.close(() => resolve()));
};

VP.address = function (this: any) {
  if (!this._ids.length) return null;
  return typeof this._addr === "string" ? this._addr : Object.assign({}, this._addr);
};

VP.getConnections = function (this: any, cb: any) {
  if (typeof cb === "function") nextTick(() => cb(null, this._conns.size));
  return this;
};

VP.ref = function (this: any) {
  this._unref = false;
  for (const id of this._ids) nn.refServer(id, true);
  return this;
};

VP.unref = function (this: any) {
  this._unref = true;
  for (const id of this._ids) nn.refServer(id, false);
  return this;
};

// ---- factories ---------------------------------------------------------------------------------------------------------

export function createServer(options?: any, listener?: any): any {
  return new (Server as any)(options, listener);
}

export function connect(...args: any[]): any {
  let opts: any = {};
  if (args[0] !== null && typeof args[0] === "object") opts = args[0];
  const sock = new (Socket as any)(opts);
  if (opts.timeout) sock.setTimeout(opts.timeout);
  return sock.connect(...args);
}
export const createConnection = connect;

export const Stream = Socket;

// node:tls's way in (JS10.15, js/bun/node/tls.ts): a TLSSocket is a Socket whose id names a TLS socket of the natives
Object.defineProperty(Socket, Symbol.for("arbace.net.internal"), {
  value: Object.freeze({ kId, kOnEvent, onEvent, validPort, errAccess, adopt }),
});

const exportsObj: any = {
  BlockList, Server, Socket, SocketAddress, Stream, connect, createConnection, createServer, getDefaultAutoSelectFamily,
  setDefaultAutoSelectFamily, getDefaultAutoSelectFamilyAttemptTimeout, setDefaultAutoSelectFamilyAttemptTimeout, isIP,
  isIPv4, isIPv6,
};
export default exportsObj;
