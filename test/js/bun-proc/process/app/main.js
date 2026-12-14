// process as Bun gives it (JS10.3): the facts the driver declares, Node's versions as Bun 1.4.5 reports them, the events.
const p = process;
console.log("platform", p.platform, "arch known", ["x64", "arm64"].includes(p.arch));
console.log("argv", p.argv, "argv0", p.argv0, "execArgv", p.execArgv);
console.log("execPath", p.execPath, "cwd", p.cwd(), "title", p.title);
console.log("env", p.env, "same as Bun.env", p.env === Bun.env);
console.log("version", p.version, p.versions.node, p.versions.bun, p.versions.modules, p.versions.v8);
console.log("release", p.release.name, "isBun", p.isBun, "exitCode", p.exitCode);
console.log("ids", p.getuid(), p.geteuid(), p.getgid(), typeof p.pid, typeof p.ppid);
const [s, ns] = p.hrtime();
console.log("hrtime", Number.isInteger(s), Number.isInteger(ns), typeof p.hrtime.bigint(), p.hrtime([s, ns]).length);
const mu = p.memoryUsage();
console.log("memoryUsage", Object.keys(mu), mu.rss > 0, typeof p.memoryUsage.rss());
const header = p.report.getReport().header;
console.log("report", header.nodejsVersion, header.platform, "glibcVersionRuntime" in header, header.componentVersions.bun);
console.log("toString", Object.prototype.toString.call(p), "uptime", typeof p.uptime());
// the order of the queues: the script, then the next-tick queue, then the promise jobs, then the timers
setTimeout(() => console.log("5 timer"), 0);
Promise.resolve().then(() => console.log("3 promise job"));
p.nextTick((a, b) => console.log("2 tick", a, b), "x", "y");
queueMicrotask(() => console.log("4 microtask"));
console.log("1 script");
// the events
const seen = [];
const on = (v) => seen.push("on " + v);
p.on("custom", on);
p.once("custom", (v) => seen.push("once " + v));
p.emit("custom", 1);
p.emit("custom", 2);
p.off("custom", on);
console.log("emit after off", p.emit("custom", 3), seen, p.listenerCount("custom"));
try { p.nextTick(42); } catch (e) { console.log("nextTick refuses", e.code); }
try { p.exitCode = "x"; } catch (e) { console.log("exitCode refuses", e.code); }
p.on("beforeExit", (code) => console.log("beforeExit", code));
p.on("exit", (code) => console.log("exit", code));
