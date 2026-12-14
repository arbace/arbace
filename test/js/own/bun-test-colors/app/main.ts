// JS11.4 last-T: bun:test's matcher messages as Bun's `Output.enable_ansi_colors_stderr` makes them: with FORCE_COLOR=1 the
// signature (`expect(` and the parentheses dim, the received red, the expected parameter green) and a "Matcher error" label
// bold, with no colour (FORCE_COLOR=0, none) the plain text; NO_COLOR does not beat FORCE_COLOR. Each case is a
// child of the driver run in /tmp, its standard output (the messages as JSON) printed.
import { mkdirSync, writeFileSync } from "node:fs";
const bun = process.execPath;
mkdirSync("/tmp/w", { recursive: true });
writeFileSync(
  "/tmp/w/c.test.ts",
  `import { test, expect } from "bun:test";
test("messages", () => {
  const msg = (f: () => void) => { try { f(); } catch (e: any) { return e.message; } return "no throw"; };
  console.log(JSON.stringify(msg(() => expect(1).toEqual(2)).split("\\n")[0]));
  console.log(JSON.stringify(msg(() => expect(1).not.toBe(1)).split("\\n")[0]));
  console.log(JSON.stringify(msg(() => expect(() => {}).toThrowErrorMatchingInlineSnapshot())));
  console.log(JSON.stringify(msg(() => expect(() => {}).toThrowErrorMatchingSnapshot())));
});
`,
);
async function run(label: string, env: Record<string, string>) {
  await using p = Bun.spawn({ cmd: [bun, "test", "c.test.ts"], cwd: "/tmp/w", env: { CI: "false", ...env }, stdout: "pipe", stderr: "pipe" });
  const [out, err, code] = await Promise.all([p.stdout.text(), p.stderr.text(), p.exited]);
  console.log("== " + label + ": status " + code);
  console.log(out.split("\n").filter(l => l.startsWith('"')).join("\n"));
}
await run("FORCE_COLOR=1", { FORCE_COLOR: "1" });
await run("FORCE_COLOR=0", { FORCE_COLOR: "0" });
await run("no colour variable", {});
await run("NO_COLOR beside FORCE_COLOR (the forced colour wins, as in Bun)", { FORCE_COLOR: "1", NO_COLOR: "1" });
