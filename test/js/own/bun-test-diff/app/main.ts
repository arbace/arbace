// JS11.4 last-T round 2: toEqual's failure diff as Bun prints it (src/runtime/test_runner/diff/printDiff.rs, src/text_diff/lib.rs
// of bun-v1.4.5): the line diff in Myers' middle-snake search with Bun's tie-breaks, the hunks of `@@ -a,b +c,d @@` with five
// lines of context for a text over 2 KiB, the character-level highlight of a modified line in inverse video under
// FORCE_COLOR, and a diff of 100,000 elements within a time bound. Each case a child of the driver run in /tmp (FORCE_COLOR 0
// and 1), its messages printed as JSON.
import { mkdirSync, writeFileSync } from "node:fs";
const bun = process.execPath;
mkdirSync("/tmp/w", { recursive: true });
writeFileSync(
  "/tmp/w/d.ts",
  `import { expect } from "bun:test";
const msg = (f: () => void) => { try { f(); } catch (e: any) { return e.message; } return "no throw"; };
const show = (label: string, m: string) => console.log(label + " " + JSON.stringify(m.split("\\n").slice(2).join("\\n")));
show("lines", msg(() => expect("a\\nb\\nc\\n d\\ne").toEqual("a\\nd\\nc\\nd\\ne")));
show("single", msg(() => expect("hello world").toEqual("hello there world")));
const lines = Array.from({ length: 1000 }, (_, i) => "line " + (i + 1));
const changed = lines.slice();
changed.splice(100, 0, "line 101 - INSERTED");
changed[500] = "line 501 - CHANGED";
show("hunks", msg(() => expect(changed.join("\\n")).toEqual(lines.join("\\n"))));
const n = 100000;
const a = new Int32Array(n), b = new Int32Array(n);
for (let i = 0; i < n; i++) { a[i] = i; b[i] = i + 1; }
const t = performance.now();
const big = msg(() => expect(b).toEqual(a));
const took = performance.now() - t;
show("100k", big);
console.log("100k within 20 s: " + (took < 20000));
`,
);
async function run(label: string, env: Record<string, string>) {
  await using p = Bun.spawn({ cmd: [bun, "run", "d.ts"], cwd: "/tmp/w", env: { CI: "false", ...env }, stdout: "pipe", stderr: "pipe" });
  const [out, err, code] = await Promise.all([p.stdout.text(), p.stderr.text(), p.exited]);
  console.log("== " + label + ": status " + code);
  console.log(out.trimEnd());
  if (err) console.log("stderr: " + err);
}
await run("FORCE_COLOR=0", { FORCE_COLOR: "0" });
await run("FORCE_COLOR=1", { FORCE_COLOR: "1" });
