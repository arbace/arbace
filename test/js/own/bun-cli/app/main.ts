// JS11.4j: Arbace's Bun driver's command line and reporter as Bun's (doc/js/SPEC.md §17's "As built: JS11.4j"): the
// runtime flags kept as process.execArgv, -p and -e, an unhandled rejection's report, and `bun test`'s options and lines
// (--todo, --bail, --preload, -t with --dots, a file that does not load, -u, inline snapshots written), each a child of the
// driver run in /tmp, its status, standard output and error printed (the times masked).
import { mkdirSync, writeFileSync, readFileSync, cpSync } from "node:fs";
const bun = process.execPath;
// the times masked, and the version note's architecture when it is the platform's (process.arch), so the statement holds on
// amd64 and arm64
const mask = (s: string) => s.replace(/ \[[\d.]+m?s\]/g, " [TIME]").replace(` (Linux ${process.arch})`, " (Linux ARCH)");
async function run(args: string[], cwd = "/tmp/w", env: Record<string, string> = {}) {
  await using p = Bun.spawn({ cmd: [bun, ...args], cwd, env: { CI: "false", ...env }, stdout: "pipe", stderr: "pipe" });
  const [out, err, code] = await Promise.all([p.stdout.text(), p.stderr.text(), p.exited]);
  console.log("== bun " + args.join(" ") + ": status " + code);
  if (out) console.log("stdout: " + JSON.stringify(out));
  if (err) console.log(mask(err));
}
mkdirSync("/tmp/w", { recursive: true });
cpSync("/app/fx", "/tmp/w", { recursive: true });
writeFileSync("/tmp/w/argv.js", "console.log(JSON.stringify([process.argv.slice(2), process.execArgv]));\n");
await run(["--bun", "run", "--smol", "argv.js", "--bun", "x"]);
await run(["-p", "[1, 2].map(x => x * 2)"]);
await run(["--eval=console.log(typeof require)"]);
await run(["-e", "Promise.reject(new RangeError('never handled'))"]);
await run(["-e", "process.on('unhandledRejection', r => console.log('took', r.message)); Promise.reject(new Error('handled late'))"]);
await run(["test", "todo.test.ts", "--todo"]);
await run(["test", "--bail=2", "bad"]);
await run(["test", "--preload", "./setup.ts", "hooks.test.ts"]);
await run(["test", "dots.test.ts", "--dots", "-t", "kept"]);
await run(["test", "snap.test.ts"]);
console.log(readFileSync("/tmp/w/snap.test.ts", "utf8"));
await run(["test", "snap.test.ts"]);
