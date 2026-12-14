// JS10.9: `bun test FILE` as a child (Arbace's Bun driver's command line), its standard output and error read back as Bun's
// reporter writes them (the times masked, as Bun's harness's normalizeBunSnapshot masks them), its status 1 when a test fails.
const bun = process.execPath;
const mask = (s: string) => s.replace(/ \[[\d.]+m?s\]/g, " [TIME]");
for (const args of [["test", "fixtures/clean.test.ts"], ["test", "./fixtures/mixed.test.ts"], ["test", "--only-failures", "fixtures/mixed.test.ts"],
  ["test", "fixtures/clean.test.ts", "fixtures/mixed.test.ts"]]) {
  await using p = Bun.spawn({ cmd: [bun, ...args], cwd: "/app", stdout: "pipe", stderr: "pipe" });
  const [out, err, code] = await Promise.all([p.stdout.text(), p.stderr.text(), p.exited]);
  console.log("== bun " + args.join(" ") + ": status " + code);
  console.log("stdout: " + JSON.stringify(out));
  console.log(mask(err));
}
