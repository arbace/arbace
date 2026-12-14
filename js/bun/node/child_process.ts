// node:child_process (doc/js/SPEC.md §17.2's JS10.9) as Node's documentation states it (child_process.md), over Bun.spawn and
// Bun.spawnSync (go/arbace/js/bun's spawn.go): spawn, spawnSync, exec, execSync, execFile and execFileSync for the one
// executable the sandbox allows, Arbace's Bun driver (process.execPath, or bun); every other refused as a missing one is
// (ENOENT: an 'error' event for spawn, exec and execFile, a result's error for spawnSync, a throw for execSync and
// execFileSync). No shell: exec's and execSync's command is split into words (quotes kept as a shell's), its operators
// refused; fork refused by name. Arbace's own, from the documentation.
import EventEmitter from "node:events";
import { Buffer } from "node:buffer";
import { Readable, Writable } from "node:stream";
import { argType, nodeError, validateFunction, validateString } from "arbace:layer/internal/errors";

const B: any = (globalThis as any).Bun;

function refused(name: string) {
  return function () {
    throw nodeError(Error, "ERR_BUILTIN_NOT_PROVIDED", "Arbace's Bun layer does not provide node:child_process's " + name + " (JS10.9: no IPC child)");
  };
}

// words: a command line's words as a shell splits them (quotes and backslashes), its operators refused
function words(cmd: string): string[] {
  const out: string[] = [];
  let cur = "", has = false;
  for (let i = 0; i < cmd.length; i++) {
    const c = cmd[i];
    if (c === "'") {
      const j = cmd.indexOf("'", i + 1);
      if (j < 0) throw nodeError(Error, "ERR_INVALID_ARG_VALUE", "Arbace's Bun layer runs no shell: an unterminated quote in " + JSON.stringify(cmd));
      cur += cmd.slice(i + 1, j); i = j; has = true;
    } else if (c === '"') {
      let j = i + 1;
      for (; j < cmd.length && cmd[j] !== '"'; j++) {
        if (cmd[j] === "\\" && j + 1 < cmd.length && "\"\\$`".includes(cmd[j + 1])) j++;
        cur += cmd[j];
      }
      if (j >= cmd.length) throw nodeError(Error, "ERR_INVALID_ARG_VALUE", "Arbace's Bun layer runs no shell: an unterminated quote in " + JSON.stringify(cmd));
      i = j; has = true;
    } else if (c === "\\" && i + 1 < cmd.length) {
      cur += cmd[++i]; has = true;
    } else if (c === " " || c === "\t" || c === "\n") {
      if (has) { out.push(cur); cur = ""; has = false; }
    } else if ("|&;<>()$`*?".includes(c)) {
      throw nodeError(Error, "ERR_INVALID_ARG_VALUE", "Arbace's Bun layer runs no shell: the command's " + JSON.stringify(c) + " is a shell's (JS10.9)");
    } else {
      cur += c; has = true;
    }
  }
  if (has) out.push(cur);
  return out;
}

function normalize(file: any, args: any, options: any) {
  validateString(file, "file");
  if (file.length === 0) throw nodeError(Error, "ERR_INVALID_ARG_VALUE", "The argument 'file' cannot be empty. Received ''");
  if (Array.isArray(args)) args = args.slice();
  else if (args === undefined || args === null) args = [];
  else if (typeof args === "object") { options = args; args = []; }
  else throw argType("args", "an instance of Array", args);
  if (options === undefined || options === null) options = {};
  else if (typeof options !== "object") throw argType("options", "of type object", options);
  if (options.shell) {
    throw nodeError(Error, "ERR_BUILTIN_NOT_PROVIDED", "Arbace's Bun layer runs no shell (JS10.9: options.shell)");
  }
  return { file, args: args.map((a: any) => String(a)), options };
}

function stdioOf(options: any): any[] {
  let s = options.stdio;
  if (typeof s === "string") s = [s, s, s];
  if (!Array.isArray(s)) s = ["pipe", "pipe", "pipe"];
  return [0, 1, 2].map(i => {
    const v = s[i];
    if (v === undefined || v === null || v === "pipe" || v === "overlapped") return "pipe";
    if (v === "ignore" || v === "inherit") return v;
    if (v === "ipc") throw nodeError(Error, "ERR_BUILTIN_NOT_PROVIDED", "Arbace's Bun layer does not provide an IPC channel (JS10.9)");
    // a descriptor of the process's, its number or a stream over it (process.stderr, an fs stream that is open)
    const fd = typeof v === "number" ? v : v !== null && typeof v === "object" ? v.fd : undefined;
    if (fd === i) return "inherit";
    if (typeof fd === "number" && Number.isInteger(fd) && fd >= 0) return fd;
    throw nodeError(Error, "ERR_BUILTIN_NOT_PROVIDED", "Arbace's Bun layer gives a child pipes, inherit, ignore and open descriptors (JS10.9)");
  });
}

function envOf(options: any) {
  return options.env === undefined || options.env === null ? process.env : options.env;
}

function spawnErr(e: any, file: string, args: string[], sync: boolean) {
  const code = e && e.code || "ENOENT";
  const err: any = new Error((sync ? "spawnSync " : "spawn ") + file + " " + code);
  err.errno = -2;
  err.code = code;
  err.syscall = (sync ? "spawnSync " : "spawn ") + file;
  err.path = file;
  err.spawnargs = args;
  return err;
}

export function ChildProcess(this: any) {
  if (!(this instanceof ChildProcess)) throw new TypeError("Class constructor ChildProcess cannot be invoked without 'new'");
  EventEmitter.call(this);
  this.pid = undefined;
  this.exitCode = null;
  this.signalCode = null;
  this.killed = false;
  this.connected = false;
  this.stdin = null;
  this.stdout = null;
  this.stderr = null;
  this.stdio = [null, null, null];
  this.spawnfile = undefined;
  this.spawnargs = [];
}
Object.setPrototypeOf(ChildProcess.prototype, EventEmitter.prototype);
Object.setPrototypeOf(ChildProcess, EventEmitter);
ChildProcess.prototype.kill = function (sig?: any) {
  if (!this._proc || this.exitCode !== null || this.signalCode !== null) return false;
  this._proc.kill(sig === undefined ? "SIGTERM" : sig);
  this.killed = true;
  return true;
};
ChildProcess.prototype.ref = function () { if (this._proc) this._proc.ref(); };
ChildProcess.prototype.unref = function () { if (this._proc) this._proc.unref(); };
ChildProcess.prototype.disconnect = function () {};
ChildProcess.prototype.send = refused("ChildProcess.send");
ChildProcess.prototype[Symbol.dispose] = function () { if (this.exitCode === null && this.signalCode === null) this.kill(); };

// readableOf: a Node Readable over a web ReadableStream of the child's
function readableOf(stream: any, onEnd: () => void) {
  const r = new Readable({ read() {} });
  (async () => {
    const reader = stream.getReader();
    for (;;) {
      const { done, value } = await reader.read();
      if (done) break;
      r.push(Buffer.from(value.buffer, value.byteOffset, value.byteLength));
    }
    r.push(null);
  })().then(onEnd, (e: any) => { r.destroy(e); onEnd(); });
  return r;
}

export function spawn(file: any, args?: any, options?: any) {
  const a = normalize(file, args, options);
  const cp: any = new (ChildProcess as any)();
  const stdio = stdioOf(a.options);
  cp.spawnfile = a.file;
  cp.spawnargs = [a.file, ...a.args];
  let proc: any;
  try {
    proc = B.spawn({
      cmd: [a.file, ...a.args], cwd: a.options.cwd, env: envOf(a.options), stdin: stdio[0], stdout: stdio[1], stderr: stdio[2],
      timeout: a.options.timeout || undefined, killSignal: a.options.killSignal,
    });
  } catch (e: any) {
    if (e && (e.code === "ENOENT" || e.code === "EACCES")) {
      const err = spawnErr(e, a.file, a.args, false);
      process.nextTick(() => { cp.emit("error", err); cp.emit("close", -2, null); });
      return cp;
    }
    throw e;
  }
  cp._proc = proc;
  cp.pid = proc.pid;
  let pending = 1;
  const closed = () => { if (--pending === 0) cp.emit("close", cp.exitCode, cp.signalCode); };
  if (stdio[0] === "pipe") {
    const sink = proc.stdin;
    cp.stdin = new Writable({
      write(chunk: any, enc: any, cb: any) { try { sink.write(chunk); cb(); } catch (e) { cb(e); } },
      final(cb: any) { try { sink.end(); cb(); } catch (e) { cb(e); } },
    });
  }
  if (stdio[1] === "pipe" && proc.stdout) { pending++; cp.stdout = readableOf(proc.stdout, closed); }
  if (stdio[2] === "pipe" && proc.stderr) { pending++; cp.stderr = readableOf(proc.stderr, closed); }
  cp.stdio = [cp.stdin, cp.stdout, cp.stderr];
  proc.exited.then(() => {
    cp.exitCode = proc.exitCode;
    cp.signalCode = proc.signalCode;
    cp.emit("exit", cp.exitCode, cp.signalCode);
    closed();
  });
  if (a.options.signal) {
    const sig = a.options.signal;
    const abort = () => { cp.kill(a.options.killSignal); };
    if (sig.aborted) process.nextTick(abort);
    else sig.addEventListener("abort", abort, { once: true });
  }
  process.nextTick(() => cp.emit("spawn"));
  return cp;
}

function decode(b: any, encoding: any) {
  if (b === undefined || b === null) return b;
  const buf = Buffer.isBuffer(b) ? b : Buffer.from(b);
  return encoding && encoding !== "buffer" ? buf.toString(encoding) : buf;
}

export function spawnSync(file: any, args?: any, options?: any) {
  const a = normalize(file, args, options);
  const stdio = stdioOf(a.options);
  let input: any = a.options.input;
  if (typeof input === "string") input = Buffer.from(input, a.options.encoding && a.options.encoding !== "buffer" ? a.options.encoding : "utf8");
  let r: any;
  try {
    r = B.spawnSync({
      cmd: [a.file, ...a.args], cwd: a.options.cwd, env: envOf(a.options), stdin: input !== undefined ? input : stdio[0] === "pipe" ? "ignore" : stdio[0],
      stdout: stdio[1], stderr: stdio[2], timeout: a.options.timeout || undefined, killSignal: a.options.killSignal,
      maxBuffer: a.options.maxBuffer,
    });
  } catch (e: any) {
    if (e && (e.code === "ENOENT" || e.code === "EACCES")) {
      return { error: spawnErr(e, a.file, a.args, true), status: null, signal: null, output: null, pid: 0, stdout: null, stderr: null };
    }
    throw e;
  }
  const enc = a.options.encoding;
  const stdout = stdio[1] === "pipe" ? decode(r.stdout || Buffer.alloc(0), enc) : null;
  const stderr = stdio[2] === "pipe" ? decode(r.stderr || Buffer.alloc(0), enc) : null;
  const res: any = {
    status: r.exitCode, signal: r.signalCode === undefined ? null : r.signalCode, output: [null, stdout, stderr], pid: r.pid, stdout, stderr,
  };
  if (r.exitedDueToTimeout) {
    const err: any = new Error("spawnSync " + a.file + " ETIMEDOUT");
    err.code = "ETIMEDOUT"; err.errno = -110; err.syscall = "spawnSync " + a.file; err.path = a.file; err.spawnargs = a.args;
    res.error = err;
  }
  if (r.maxBufferExceeded) {
    const err: any = new RangeError("spawnSync " + a.file + " ENOBUFS");
    err.code = "ENOBUFS";
    res.error = err;
  }
  return res;
}

function checkFailed(res: any, cmd: string) {
  if (res.error) throw res.error;
  if (res.status !== 0) {
    let msg = "Command failed: " + cmd;
    if (res.stderr && res.stderr.length) msg += "\n" + res.stderr.toString();
    const err: any = new Error(msg);
    err.status = res.status;
    err.signal = res.signal;
    err.output = res.output;
    err.pid = res.pid;
    err.stdout = res.stdout;
    err.stderr = res.stderr;
    throw err;
  }
}

export function execFileSync(file: any, args?: any, options?: any) {
  const a = normalize(file, args, options);
  const o = Object.assign({}, a.options);
  if (o.stdio === undefined) o.stdio = ["pipe", "pipe", "inherit"];
  const res = spawnSync(a.file, a.args, o);
  checkFailed(res, [a.file, ...a.args].join(" "));
  return res.stdout;
}

export function execSync(command: any, options?: any) {
  validateString(command, "command");
  const w = words(command);
  if (w.length === 0) throw nodeError(Error, "ERR_INVALID_ARG_VALUE", "The argument 'command' cannot be empty. Received ''");
  const o = Object.assign({}, options || {});
  if (o.stdio === undefined) o.stdio = ["pipe", "pipe", "inherit"];
  delete o.shell;
  const res = spawnSync(w[0], w.slice(1), o);
  checkFailed(res, command);
  return res.stdout;
}

export function execFile(file: any, args?: any, options?: any, callback?: any) {
  if (typeof args === "function") { callback = args; args = undefined; options = undefined; }
  else if (typeof options === "function") { callback = options; options = undefined; }
  if (!Array.isArray(args) && args !== null && typeof args === "object") { options = args; args = undefined; }
  if (callback !== undefined) validateFunction(callback, "callback");
  const o = Object.assign({ encoding: "utf8" }, options || {});
  const cp: any = spawn(file, args || [], Object.assign({}, o, { stdio: ["pipe", "pipe", "pipe"] }));
  const out: any[] = [], err: any[] = [];
  let failed: any = null;
  if (cp.stdout) cp.stdout.on("data", (c: any) => out.push(c));
  if (cp.stderr) cp.stderr.on("data", (c: any) => err.push(c));
  cp.on("error", (e: any) => { failed = e; });
  cp.on("close", (code: any, signal: any) => {
    const stdout = decode(Buffer.concat(out), o.encoding), stderr = decode(Buffer.concat(err), o.encoding);
    let e = failed;
    if (!e && (code !== 0 || signal)) {
      const cmd = [file, ...(args || [])].join(" ");
      e = new Error("Command failed: " + cmd + "\n" + String(stderr));
      e.code = code; e.killed = cp.killed; e.signal = signal; e.cmd = cmd;
    }
    if (callback) callback(e, stdout, stderr);
  });
  return cp;
}

export function exec(command: any, options?: any, callback?: any) {
  if (typeof options === "function") { callback = options; options = undefined; }
  validateString(command, "command");
  const w = words(command);
  const o = Object.assign({}, options || {});
  delete o.shell;
  return execFile(w[0] || "", w.slice(1), o, callback);
}

// util.promisify's forms of exec and execFile: {stdout, stderr}, the error carrying them; the promise's child the ChildProcess
const kCustom = Symbol.for("nodejs.util.promisify.custom");
for (const fn of [exec, execFile] as any[]) {
  Object.defineProperty(fn, kCustom, {
    value: (...args: any[]) => {
      let child: any;
      const p: any = new Promise((resolve, reject) => {
        child = fn(...args, (e: any, stdout: any, stderr: any) => e ? reject(Object.assign(e, { stdout, stderr })) : resolve({ stdout, stderr }));
      });
      p.child = child;
      return p;
    },
    configurable: true,
  });
}

export const fork = refused("fork");
export const _forkChild = refused("_forkChild");

const exportsObj: any = { ChildProcess, spawn, spawnSync, exec, execSync, execFile, execFileSync, fork, _forkChild };
export default exportsObj;
