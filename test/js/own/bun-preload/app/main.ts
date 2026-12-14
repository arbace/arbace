// JS11.4n: bunfig.toml's [test] preload as Bun's test command reads it (doc/js/SPEC.md §17's "As built: JS11.4n"): the working
// directory's bunfig.toml, its preload run before the test files (a matcher and the environment it sets, used without an
// import; the layout of Bun's repository, a root whose bunfig preloads test/setup.ts), and a preload that throws (no test
// file loaded, each failing with its error), each a child `bun test` run in a copy of fx/, its status and output printed
// (the times masked); then the process gaps: process.binding("uv") and process.getBuiltinModule.
import { cpSync, mkdirSync, readFileSync } from "node:fs";
const bun = process.execPath;
const mask = (s: string) => s.replace(/ \[[\d.]+m?s\]/g, " [TIME]");
async function run(args: string[], cwd: string) {
  await using p = Bun.spawn({ cmd: [bun, ...args], cwd, env: { CI: "false" }, stdout: "pipe", stderr: "pipe" });
  const [out, err, code] = await Promise.all([p.stdout.text(), p.stderr.text(), p.exited]);
  console.log("== bun " + args.join(" ") + " (in " + cwd.slice("/tmp/w/".length) + "): status " + code);
  if (out) console.log("stdout: " + JSON.stringify(out));
  if (err) console.log(mask(err));
}
mkdirSync("/tmp/w", { recursive: true });
cpSync("/app/fx", "/tmp/w", { recursive: true });
await run(["test", "uses.test.ts"], "/tmp/w/ok");
await run(["test", "test/even.test.ts"], "/tmp/w/sub");
await run(["test", "one.test.ts", "two.test.ts"], "/tmp/w/bad");

const uv = process.binding("uv");
console.log("UV_ENOENT", uv.UV_ENOENT, "UV_EACCES", uv.UV_EACCES, "UV_EEXIST", uv.UV_EEXIST);
console.log("errname", uv.errname(-2), uv.errname(-17), uv.errname(-99999));
try {
  readFileSync("/app/no-such-file");
} catch (e) {
  console.log("a missing file's errno is UV_ENOENT:", (e as NodeJS.ErrnoException).errno === uv.UV_ENOENT);
}
try {
  process.binding("no_such_binding");
} catch (e) {
  console.log("binding:", (e as Error).message);
}
console.log("getBuiltinModule node:path", process.getBuiltinModule("node:path") === require("node:path"));
console.log("getBuiltinModule fs", process.getBuiltinModule("fs") === require("fs"));
console.log("getBuiltinModule node:module", process.getBuiltinModule("node:module") === require("module"));
console.log("getBuiltinModule no-such-module", process.getBuiltinModule("no-such-module"));
try {
  process.getBuiltinModule(1 as any);
} catch (e) {
  console.log("getBuiltinModule(1):", (e as Error).message, (e as any).code);
}
