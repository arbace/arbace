// node:os (doc/js/SPEC.md §17.2's JS10.4): fixed answers, the same on every host (§17.4: a run is a function of its
// inputs): a Linux machine (its arch and platform process's) named localhost, one user bun in /home/bun, 4 CPUs, 8 GiB of which 4 free, up an hour.
// The constants are Linux's (signals, errno, priorities, dlopen) as Node's documentation lists them (os.md). Arbace's
// own, from the documentation. JS10.14: tmpdir from TMPDIR, TMP or TEMP as Node documents it; the priorities checked as
// Node's (integers, -20 to 19, a pid other than this process's ESRCH as libuv's SystemError); each function converts to
// its answer ([Symbol.toPrimitive], as Node's do) and has Node's length and constructor behaviour (the four Node binds
// natively are no constructors).
import { getSystemErrorMap } from "node:util";
import { nodeError, validateInteger } from "arbace:layer/internal/errors";

export const EOL = "\n";
export const devNull = "/dev/null";
// arch and platform are process's (JS10.3: Go's GOARCH, the driver's --platform), one source; linux x64 without it.
const proc = (): any => (globalThis as any).process;
function arch(): string {
  return proc()?.arch ?? "x64";
}
function platform(): string {
  return proc()?.platform ?? "linux";
}
function type(): string {
  return "Linux";
}
function machine(): string {
  return arch() === "arm64" ? "aarch64" : "x86_64";
}
function hostname(): string {
  return "localhost";
}
function homedir(): string {
  return "/home/bun";
}
function tmpdir(): string {
  const env = proc()?.env ?? {};
  let d = env.TMPDIR || env.TMP || env.TEMP || "/tmp";
  if (d.length > 1 && d.endsWith("/")) d = d.slice(0, -1);
  return d;
}
function endianness(): string {
  return "LE";
}
function uptime(): number {
  return 3600;
}
function loadavg(): number[] {
  return [0, 0, 0];
}
function availableParallelism(): number {
  return 4;
}
// release, version, totalmem and freemem: no constructors (methods), their source shown as a native function's
const natives = {
  release(): string {
    return "6.0.0";
  },
  version(): string {
    return "#1 SMP";
  },
  totalmem(): number {
    return 8 * 1024 ** 3;
  },
  freemem(): number {
    return 4 * 1024 ** 3;
  },
};
for (const [k, f] of Object.entries(natives)) {
  Object.defineProperty(f, "toString", { value: () => "function " + k + "() { [native code] }", writable: true, configurable: true });
}
const { release, version, totalmem, freemem } = natives;
function cpus(): any[] {
  const out = [];
  for (let i = 0; i < 4; i++) {
    out.push({ model: "Arbace virtual CPU", speed: 2000, times: { user: 0, nice: 0, sys: 0, idle: 0, irq: 0 } });
  }
  return out;
}
function networkInterfaces(): any {
  return {
    lo: [
      { address: "127.0.0.1", netmask: "255.0.0.0", family: "IPv4", mac: "00:00:00:00:00:00", internal: true, cidr: "127.0.0.1/8" },
    ],
  };
}
function userInfo(options: any): any {
  // an options argument that is not an object is ignored, as Node does
  const enc = options !== null && typeof options === "object" ? options.encoding : undefined;
  const u: any = { uid: 1000, gid: 1000, username: "bun", homedir: "/home/bun", shell: "/bin/sh" };
  if (enc === "buffer") {
    const { Buffer } = (globalThis as any);
    for (const k of ["username", "homedir", "shell"]) u[k] = Buffer.from(u[k]);
  }
  return u;
}

// the priorities: this process's (pid 0 or its own), any other pid absent (ESRCH, as libuv reports it)
let ownPriority = 0;
function esrch(syscall: string): any {
  const info = { errno: -3, code: "ESRCH", message: "no such process", syscall };
  const e = nodeError(Error, "ERR_SYSTEM_ERROR", "A system error occurred: " + syscall + " returned ESRCH (no such process)");
  Object.defineProperty(e, "name", { value: "SystemError", writable: true, configurable: true });
  for (const [k, v] of [["info", info], ["errno", -3], ["syscall", syscall]] as [string, any][]) {
    Object.defineProperty(e, k, { value: v, writable: true, enumerable: true, configurable: true });
  }
  return e;
}
function own(pid: number): boolean {
  return pid === 0 || pid === proc()?.pid;
}
function getPriority(pid: any): number {
  if (pid === undefined) pid = 0;
  validateInteger(pid, "pid");
  if (!own(pid)) throw esrch("uv_os_getpriority");
  return ownPriority;
}
function setPriority(pid: any, priority: any): void {
  if (priority === undefined) {
    priority = pid;
    pid = 0;
  }
  validateInteger(pid, "pid");
  validateInteger(priority, "priority", -20, 19);
  if (!own(pid)) throw esrch("uv_os_setpriority");
  ownPriority = priority;
}

// each function converts to its answer, as Node's do
for (const f of [arch, availableParallelism, endianness, freemem, homedir, hostname, platform, release, tmpdir, totalmem, type, uptime, version, machine] as any[]) {
  Object.defineProperty(f, Symbol.toPrimitive, { value: () => f(), writable: true, configurable: true });
}

export {
  arch, platform, type, release, version, machine, hostname, homedir, tmpdir, endianness, uptime, loadavg, totalmem, freemem,
  availableParallelism, cpus, networkInterfaces, userInfo, getPriority, setPriority,
};

const signals: any = {
  SIGHUP: 1, SIGINT: 2, SIGQUIT: 3, SIGILL: 4, SIGTRAP: 5, SIGABRT: 6, SIGIOT: 6, SIGBUS: 7, SIGFPE: 8, SIGKILL: 9,
  SIGUSR1: 10, SIGSEGV: 11, SIGUSR2: 12, SIGPIPE: 13, SIGALRM: 14, SIGTERM: 15, SIGCHLD: 17, SIGSTKFLT: 16, SIGCONT: 18,
  SIGSTOP: 19, SIGTSTP: 20, SIGTTIN: 21, SIGTTOU: 22, SIGURG: 23, SIGXCPU: 24, SIGXFSZ: 25, SIGVTALRM: 26, SIGPROF: 27,
  SIGWINCH: 28, SIGIO: 29, SIGPOLL: 29, SIGPWR: 30, SIGSYS: 31,
};
const errno: any = {};
for (const [n, [name]] of getSystemErrorMap() as Map<number, [string, string]>) errno[name] = -n;
const priority = {
  PRIORITY_LOW: 19, PRIORITY_BELOW_NORMAL: 10, PRIORITY_NORMAL: 0, PRIORITY_ABOVE_NORMAL: -7, PRIORITY_HIGH: -14,
  PRIORITY_HIGHEST: -20,
};
const dlopen = { RTLD_LAZY: 1, RTLD_NOW: 2, RTLD_GLOBAL: 256, RTLD_LOCAL: 0, RTLD_DEEPBIND: 8 };
export const constants = Object.freeze({
  UV_UDP_REUSEADDR: 4, dlopen: Object.freeze(dlopen), errno: Object.freeze(errno), signals: Object.freeze(signals),
  priority: Object.freeze(priority),
});

export default {
  EOL, devNull, arch, platform, type, release, version, machine, hostname, homedir, tmpdir, endianness, uptime, loadavg,
  totalmem, freemem, availableParallelism, cpus, networkInterfaces, userInfo, getPriority, setPriority, constants,
};
