// JS11.4 DESC (bun:test): a describe whose callback throws is an error between tests, as Bun's runner has it (collection.rs's
// handle_uncaught_exception, order.rs's enter_describe): printed under "# Unhandled error between tests", counted as an error in the
// summary, the exit status 1; the scope's tests registered before the throw are never run (no row), nor the describes nested in it; the
// tests around it run. Run as a child in /tmp/w, its status, standard output and error printed (the times masked).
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
await run(["test", "throws.test.js"]);
