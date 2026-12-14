// JS10.9: Bun.spawn and Bun.spawnSync of `bun run FILE` and `bun FILE` (Arbace's Bun driver as the child): the child in the
// parent's sandbox (its mounts, the environment as given, no other), its working directory the option cwd, its status and
// its uncaught error read back.
const bun = process.execPath;
const a = Bun.spawnSync([bun, "run", "child.ts", "x", "y z"], { env: { ONLY: "this" } });
console.log("run:", a.exitCode, a.stdout.toString().trim().split("\n").join(" | "), JSON.stringify(a.stderr.toString()));
const b = Bun.spawn([bun, "/app/child.ts", "throw"], { env: {}, stderr: "pipe" });
const [out, err, code] = await Promise.all([b.stdout.text(), b.stderr.text(), b.exited]);
// the version note names the platform's own architecture (process.arch): stated as ARCH, so the statement holds on amd64 and arm64
console.log("file:", code, out.trim().split("\n").length, "lines;", err.trim().replace(` (Linux ${process.arch})`, " (Linux ARCH)"));
const c = Bun.spawnSync({ cmd: [bun, "sub.ts"], cwd: "/app/sub" });
console.log("cwd:", c.exitCode, c.stdout.toString().trim());
const d = Bun.spawnSync({ cmd: [bun, "run", "missing.ts"] });
console.log("missing:", d.exitCode, d.stderr.toString().trim().split("\n")[0]);
