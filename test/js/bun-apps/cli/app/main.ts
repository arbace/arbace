// fsum's entry (doc/js/SPEC.md §17.2's JS10.10): `bun main.ts COMMAND ...` runs the command line (fsum.ts), its status the
// process's; `bun main.ts selftest` drives the tool as a user would from a shell, each command a child bun (Bun.spawn of
// process.execPath, as Bun's docs/runtime/child-process.mdx shows), over a copy of /app/data on the writable mount /work,
// and ends with the last verify's status. A usage error is status 2, a system error (ENOENT, EROFS) status 1.
import { run, usage, UsageError } from "./fsum.ts";

const argv = Bun.argv.slice(2);

async function cli(args: string[]): Promise<number> {
  try {
    return await run(args);
  } catch (e) {
    if (e instanceof UsageError) {
      console.error("fsum: " + e.message + "\n" + usage);
      return 2;
    }
    // a system error (Bun's and Node's carry code and path): named, status 1
    const { code, path } = e as { code?: string; path?: string };
    if (typeof code !== "string") throw e;
    console.error("fsum: " + code + " on " + path);
    return 1;
  }
}

async function fsum(args: string[], input?: string) {
  const p = Bun.spawn([process.execPath, "main.ts", ...args], { cwd: "/app", stdin: input === undefined ? "ignore" : new Blob([input]), stderr: "pipe" });
  const [out, err, code] = await Promise.all([p.stdout.text(), p.stderr.text(), p.exited]);
  console.log("$ fsum " + args.join(" ") + (input === undefined ? "" : " < " + JSON.stringify(input)) + "   (status " + code + ")");
  for (const l of (out + err).trimEnd().split("\n")) if (l) console.log("  " + l);
  return code;
}

async function selftest(): Promise<number> {
  // a copy of the data on the writable mount: Bun.write of a BunFile
  let copied = 0;
  for await (const p of new Bun.Glob("**").scan({ cwd: "/app/data" })) copied += await Bun.write("/work/data/" + p, Bun.file("/app/data/" + p));
  console.log("copied " + copied + " bytes into /work/data");
  await fsum(["scan", "/work/data", "--out", "/work/all.json"]);
  await fsum(["scan", "/work/data", "--glob", "notes/*.txt", "--algo", "sha1", "--out", "/work/notes.json"]);
  const m = await Bun.file("/work/notes.json").json();
  console.log("notes.json:", m.algo, m.files.map((f: any) => f.path + " " + f.size + " " + f.digest.slice(0, 12)).join(", "));
  await fsum(["verify", "/work/all.json"]);
  await Bun.write("/work/data/notes/b.txt", "Call the plumber on Wednesday.\n");
  await Bun.file("/work/data/img/raw/bytes.bin").delete();
  await fsum(["verify", "/work/all.json"]);
  await fsum(["verify", "/work/notes.json"]);
  await fsum(["hash"], "hello, fsum\n");
  await fsum(["hash"], "");
  await fsum(["scan", "/work/data"]);
  await fsum(["frobnicate"]);
  await fsum(["scan", "/work/data", "--out"]);
  await fsum(["verify", "/app/data/notes/a.txt.json"]);
  await fsum(["scan", "/work/data", "--out", "/app/data/manifest.json"]);
  console.log("the last verify, in this process:");
  return cli(["verify", "/work/all.json"]);
}

process.exitCode = argv[0] === "selftest" ? await selftest() : await cli(argv);
