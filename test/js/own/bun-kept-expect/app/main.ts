// JS11.4: an expect() kept in a module that two test files import belongs to the file that called it: when that file has ended, its
// snapshot matchers are refused as Bun refuses them ("Snapshot matchers cannot be used outside of a test"); its other matchers
// work, and so do a snapshot in another test of the same file and one of the second file's own (bun_test.test.ts's "cross-file safety").
import { cpSync, readFileSync } from "node:fs";
cpSync("/app", "/tmp/app", { recursive: true });
const run = Bun.spawnSync([process.execPath, "test", "./one.test.ts", "./two.test.ts"], { cwd: "/tmp/app", env: { ...process.env, CI: "false" } });
for (const line of run.stderr.toString().split("\n")) if (/^\((pass|fail)\)|^error:/.test(line)) console.log(line.replace(/ \[[\d.]+m?s\]$/, ""));
console.log("exit", run.exitCode);
for (const f of ["one", "two"]) console.log(f, readFileSync(`/tmp/app/__snapshots__/${f}.test.ts.snap`, "utf8").match(/^exports\[`.*/gm)!.join(" "));
