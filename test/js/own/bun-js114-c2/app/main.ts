// JS11.4 C2 (bun:test's reporter, timers and matchers; the module registry's cycles; node:module's ESM; a file: URL's
// resolve message; bunfig.toml's logLevel; -e's builtin modules as globals): each a child of the driver run in /tmp/w, its status, standard output and error
// printed (the times masked). Written from Bun's behaviour as its tests check it (test-test.test.ts, test-timers.test.ts,
// expect-extend-matcher-utils-throw.test.ts, toHaveReturnedWith.test.ts, require-esm-evaluating-cycle.test.ts,
// builtin-esm-lazy-exports.test.ts, mock-module.test.ts, highlighter.test.ts).
import { mkdirSync, cpSync } from "node:fs";
const bun = process.execPath;
const mask = (s: string) => s.replace(/ \[[\d.]+m?s\]/g, " [TIME]").replace(` (Linux ${process.arch})`, " (Linux ARCH)");
async function run(args: string[], cwd = "/tmp/w") {
  await using p = Bun.spawn({ cmd: [bun, ...args], cwd, env: { CI: "false" }, stdout: "pipe", stderr: "pipe" });
  const [out, err, code] = await Promise.all([p.stdout.text(), p.stderr.text(), p.exited]);
  console.log("== bun " + args.join(" ") + ": status " + code);
  if (out) console.log("stdout: " + JSON.stringify(out));
  if (err) console.log(mask(err));
}
mkdirSync("/tmp/w", { recursive: true });
cpSync("/app/fx", "/tmp/w", { recursive: true });
await run(["test", "hooks.test.js"]);
await run(["test", "matchers.test.js"]);
await run(["a.mjs"]);
await run(["getter.mjs"]);
await run(["run", "hi.js"], "/tmp/w/cfg");
await run(["-e", "assert.strictEqual(typeof fs.existsSync, 'function'); fs = 1; console.log(typeof path.join, fs)"]);
