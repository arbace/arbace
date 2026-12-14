// JS11.4 QA: SIGPIPE ignored, as Bun's driver ignores it (src/runtime/bin_entry/mod.rs: SIGPIPE to SIG_IGN): a child whose standard
// output's reader left gets EPIPE from its writes (Bun.write to Bun.stdout rejects with it, a FileSink on Bun.stdout fails with
// it) and lives on to report it and exit 0; it is never ended by the signal.
const child = `
  const line = Buffer.alloc(16 * 1024, "x");
  let code = "none";
  for (let i = 0; i < 4000 && code === "none"; i++) {
    await Bun.write(Bun.stdout, line).catch(e => { code = e.code + " " + e.syscall; });
    await Bun.sleep(1);
  }
  const w = Bun.stdout.writer();
  let sink = "none";
  try { w.write(line); w.flush(); await Bun.sleep(20); w.write(line); w.flush(); } catch (e) { sink = e.code; }
  console.error("write:", code, "sink:", sink);
`;
const proc = Bun.spawn({ cmd: [process.execPath, "-e", child], stdout: "pipe", stderr: "pipe" });
const reader = proc.stdout.getReader();
const first = await reader.read();
console.log("read a chunk:", !first.done);
await reader.cancel();
const [stderr, exitCode] = await Promise.all([proc.stderr.text(), proc.exited]);
console.log("child said:", stderr.trim());
console.log("child exit:", exitCode, "signal:", proc.signalCode);
