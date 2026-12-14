// JS11.4 QE (bun-main-entry-point.test.ts): bun:main, the wrapper Bun runs an entry through: import("bun:main") is its namespace,
// with no exports, its evaluation the entry's. bun --preload MODULE (-r, --require, --import): the modules loaded in order before
// the entry, each to its end; one that imports bun:main runs the entry first; one missing or failing ends the run.
import { mkdirSync, writeFileSync } from "node:fs";
mkdirSync("/tmp/p/node_modules/pre", { recursive: true });
const files: Record<string, string> = {
  "one.mjs": `console.log("one, main", Bun.main, "evaluated before it:", typeof globalThis.entry); await Bun.sleep(5); console.log("one, done");`,
  "two.ts": `const n: number = 2; console.log("two", n); globalThis.two = n;`,
  "three.cjs": `exports.x = 1; console.log("three", require.main === module);`,
  "node_modules/pre/package.json": `{"name":"pre","main":"index.js"}`,
  "node_modules/pre/index.js": `console.log("the package pre");`,
  "entry.mjs": `globalThis.entry = 1; console.log("entry", globalThis.two, JSON.stringify(process.execArgv), JSON.stringify(process.argv.slice(2)));`,
  "entry.cjs": `module.exports = 1; console.log("entry.cjs", require.main === module);`,
  "main-first.mjs": `const m = await import("bun:main"); console.log("namespace", m[Symbol.toStringTag], Object.keys(m).length, m === await import("bun:main"));`,
  "self.mjs": `export const x = 1; import("bun:main").then(m => console.log("from the entry", m[Symbol.toStringTag], Object.keys(m).length)); console.log("self ends");`,
  "odd ?#name.mjs": `import("bun:main").then(m => console.log("odd", Object.keys(m).length));`,
  "throws.mjs": `throw new Error("the preload's");`,
  "exits.mjs": `process.exit(5);`,
};
for (const [n, t] of Object.entries(files)) writeFileSync("/tmp/p/" + n, t);
async function run(...args: string[]) {
  await using p = Bun.spawn({ cmd: [process.execPath, ...args], cwd: "/tmp/p", stdout: "pipe", stderr: "pipe" });
  const [out, err, code] = await Promise.all([p.stdout.text(), p.stderr.text(), p.exited]);
  console.log("$ bun", args.join(" "), "->", code);
  console.log(out + err.split("\n").filter(l => /^error/.test(l)).map(l => "! " + l + "\n").join(""));
}
await run("--preload", "./one.mjs", "./entry.mjs", "arg");
await run("--preload", "./one.mjs", "--preload=./two.ts", "entry.mjs");
await run("-r", "./three.cjs", "--import", "pre", "--require=./two.ts", "run", "entry.mjs");
await run("run", "--preload", "./two.ts", "entry.mjs");
await run("--preload", "node:fs", "-e", "console.log('evaluated')");
await run("--preload", "./main-first.mjs", "./entry.mjs");
await run("--preload", "./main-first.mjs", "./entry.cjs");
await run("self.mjs");
await run("./odd ?#name.mjs");
await run("--preload", "./missing.mjs", "entry.mjs");
await run("--preload", "./throws.mjs", "--preload", "./one.mjs", "entry.mjs");
await run("--preload", "./exits.mjs", "entry.mjs");
