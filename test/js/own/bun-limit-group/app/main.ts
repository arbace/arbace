// The limit of a test that runs beside others, as `bun test` counts it for a program: Bun's accounting, each charged the whole of what they
// all compute. Eight tests at once, each computing 150 ms in steps under a limit of 600 ms, 1.2 s in all, all end at their limits, and so do
// one that waits too long and one alone that computes too long; three at once, 0.45 s in all, pass. (The check of Bun's tests alone has them
// share that time: doc/js/SPEC.md, "a test's limit among others"; test/js/bun-apps/tests/limitshare.test.ts.)
for (const f of ["group.test.ts", "alone.test.ts", "few.test.ts"]) {
  const p = Bun.spawn({ cmd: [process.execPath, "test", f], cwd: import.meta.dir, env: { ...process.env, NO_COLOR: "1" }, stdout: "pipe", stderr: "pipe" });
  const err = await p.stderr.text();
  console.log(f, await p.exited);
  for (const l of err.split("\n")) if (/^\((pass|fail)\)/.test(l)) console.log(l.replace(/ \[.*\]$/, ""));
}
