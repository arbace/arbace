// Queue 695: a run's drivers have at most --procs children living at once, the whole tree's (here 3; by default 64): past it a
// spawn fails as where no process can be made (EAGAIN), by Bun.spawn and Bun.spawnSync, in the run's first process as in a child,
// and a child that has ended gives its place back. The tokens travel in the driver's own environment, never the guest's.
const mode = process.argv[2];
const self = (m: string) => [process.execPath, import.meta.path, m];
const why = (e: any) => [e.name, e.code, e.errno, e.syscall].join(" ");
if (mode === "wait") {
  await Bun.stdin.text();
  process.exit(0);
}
if (mode === "nest") {
  try {
    const r = Bun.spawnSync({ cmd: self("wait"), stdin: "ignore" });
    console.log("grandchild started, status", r.exitCode);
  } catch (e: any) {
    console.log("grandchild refused:", why(e));
  }
  console.log("the guest sees JSI_BUN_PROCS:", "JSI_BUN_PROCS" in process.env);
  process.exit(0);
}
const waiting = (label: string) => {
  try {
    const p = Bun.spawn({ cmd: self("wait"), stdin: "pipe", stdout: "ignore" });
    console.log(label, "started");
    return p;
  } catch (e: any) {
    console.log(label, "refused:", why(e));
    return null;
  }
};
const c1 = waiting("c1"), c2 = waiting("c2");
const c3 = Bun.spawn({ cmd: self("nest"), stdin: "ignore", stdout: "pipe" });
console.log("c3:", (await c3.stdout.text()).trimEnd().split("\n").join("; "), "status", await c3.exited);
const c4 = waiting("c4 (c3's place)");
waiting("c5");
try {
  Bun.spawnSync({ cmd: self("wait"), stdin: "ignore" });
  console.log("spawnSync started");
} catch (e: any) {
  console.log("spawnSync refused:", why(e));
}
c1!.stdin.end();
console.log("c1 ended, status", await c1!.exited);
const c6 = waiting("c6 (c1's place)");
for (const p of [c2, c4, c6]) {
  p?.stdin.end();
  await p?.exited;
}
console.log("the guest sees JSI_BUN_PROCS:", "JSI_BUN_PROCS" in process.env);
