// JS10.9: what the sandbox refuses a child: every executable but Arbace's Bun driver (process.execPath, or bun) as a missing
// one (ENOENT, Bun.spawn and Bun.spawnSync alike), a working directory outside the mounts, an IPC channel, a descriptor of
// the parent's; the driver's own command line refuses bun's other commands (status 1); kill's arguments checked as Bun's.
// A refused flag is tried on a file that does not exist, never on this one: once the flag is provided, a child that ran this file
// would start its own, without end.
const bun = process.execPath;
for (const exe of ["/bin/sh", "sh", "node", "/usr/bin/env", "./main.ts", bun + "x"]) {
  try { Bun.spawn([exe, "-c", "echo escaped"]); console.log(exe, "ran"); } catch (e: any) { console.log(exe, e.code, e.message, e.path); }
  try { Bun.spawnSync({ cmd: [exe] }); console.log(exe, "ran sync"); } catch (e: any) { console.log(exe, "sync", e.code); }
}
for (const [name, f] of [["cwd outside", () => Bun.spawnSync({ cmd: [bun, "-e", "1"], cwd: "/etc" })],
  ["ipc", () => Bun.spawn({ cmd: [bun, "-e", "1"], ipc() {} })], ["fd", () => Bun.spawn({ cmd: [bun, "-e", "1"], stdout: 99 })],
  ["empty", () => Bun.spawn([])], ["timeout", () => Bun.spawnSync({ cmd: [bun, "-e", "1"], timeout: -1 })]] as const) {
  try { f(); console.log(name, "did not refuse"); } catch (e: any) { console.log(name, e.name, e.code, e.message); }
}
for (const args of [["install"], ["build", "main.ts"], ["x", "cowsay"], ["--watch", "none.ts"], ["test", "--coverage", "a.test.ts"], ["run"]]) {
  const r = Bun.spawnSync([bun, ...args]);
  console.log("bun " + args.join(" ") + ":", r.exitCode, r.stderr.toString().trim());
}
const p = Bun.spawn([bun, "-e", "await Bun.sleep(100000)"]);
for (const sig of [{}, "SIGNOPE", 1.5, Symbol("s")]) {
  try { p.kill(sig as any); console.log("kill", String(sig), "accepted"); } catch (e: any) { console.log("kill", typeof sig, e.name, e.code); }
}
p.kill("SIGKILL");
console.log("killed", await p.exited, p.exitCode, p.signalCode, p.killed);
