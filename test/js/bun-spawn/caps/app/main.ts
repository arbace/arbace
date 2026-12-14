// JS10.9: the sandbox's caps on a child (the driver's --child-wall 3 in args): a child that loops is stopped by its wall-clock
// cap, its status 124 and its standard error saying so; Bun's own timeout and killSignal on spawn and spawnSync (the child
// looping, ended by the signal, exited 128 + its number, exitedDueToTimeout).
const bun = process.execPath;
const start = Date.now();
const loop = Bun.spawn({ cmd: [bun, "-e", "console.error('looping'); for (;;) {}"], stderr: "pipe" });
const [err, code] = await Promise.all([loop.stderr.text(), loop.exited]);
console.log("looping child:", code, loop.exitCode, loop.signalCode, JSON.stringify(err));
const sync = Bun.spawnSync({ cmd: [bun, "-e", "for (;;) {}"] });
console.log("looping child, spawnSync:", sync.exitCode, sync.success, sync.stderr.toString().trim());

const t = Bun.spawn({ cmd: [bun, "-e", "for (;;) {}"], timeout: 200 });
console.log("timeout:", await t.exited, t.exitCode, t.signalCode);
const k = Bun.spawn({ cmd: [bun, "-e", "for (;;) {}"], timeout: 200, killSignal: "SIGINT" });
console.log("killSignal:", await k.exited, k.signalCode);
const s = Bun.spawnSync({ cmd: [bun, "-e", "for (;;) {}"], timeout: 200, killSignal: "SIGHUP" });
console.log("spawnSync timeout:", s.exitedDueToTimeout, s.exitCode, s.signalCode, s.success);
const ac = new AbortController();
const a = Bun.spawn({ cmd: [bun, "-e", "for (;;) {}"], signal: ac.signal });
ac.abort();
console.log("abort:", await a.exited, a.signalCode);
