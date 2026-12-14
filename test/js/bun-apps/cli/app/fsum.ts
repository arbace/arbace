// fsum, a file manifest tool (doc/js/SPEC.md §17.2's JS10.10): Arbace's own TypeScript, written from Bun's documented API
// (docs/runtime/file-io.mdx: Bun.file and Bun.write; glob.mdx: Bun.Glob's scan; hashing.mdx: Bun.CryptoHasher and Bun.hash;
// docs/runtime/child-process.mdx for its self test; Bun.stdin), as a user's command-line tool:
//
//   fsum scan DIR [--glob PATTERN] [--algo NAME] --out FILE   each file of DIR the pattern matches (default **/*) hashed into
//                                                             the manifest FILE (JSON); status 0
//   fsum verify FILE                                          the manifest's files hashed again: status 0 when every one
//                                                             matches, 1 when one differs or is missing
//   fsum hash                                                 standard input's size, SHA-256 and Bun.hash (wyhash)
//   anything else                                             the usage on standard error, status 2
export interface Manifest {
  root: string;
  algo: string;
  files: { path: string; size: number; digest: string }[];
}

export const usage = "usage: fsum scan DIR [--glob PATTERN] [--algo NAME] --out FILE | fsum verify FILE | fsum hash";

export class UsageError extends Error {}

export async function digest(path: string, algo: string): Promise<{ size: number; digest: string }> {
  const bytes = await Bun.file(path).bytes();
  const h = new Bun.CryptoHasher(algo as any);
  h.update(bytes);
  return { size: bytes.length, digest: h.digest("hex") };
}

export async function scan(root: string, pattern: string, algo: string): Promise<Manifest> {
  const glob = new Bun.Glob(pattern);
  const paths: string[] = [];
  for await (const p of glob.scan({ cwd: root, onlyFiles: true })) paths.push(p);
  paths.sort();
  const files = [];
  for (const path of paths) files.push({ path, ...(await digest(root + "/" + path, algo)) });
  return { root, algo, files };
}

export async function verify(m: Manifest): Promise<string[]> {
  const problems: string[] = [];
  for (const f of m.files) {
    const file = Bun.file(m.root + "/" + f.path);
    if (!(await file.exists())) {
      problems.push("missing " + f.path);
      continue;
    }
    const now = await digest(m.root + "/" + f.path, m.algo);
    if (now.digest !== f.digest) problems.push("changed " + f.path + " (" + f.size + " -> " + now.size + " bytes)");
  }
  return problems;
}

// options splits argv into positional arguments and --name value pairs
export function options(argv: string[]): { args: string[]; opts: Record<string, string> } {
  const args: string[] = [], opts: Record<string, string> = {};
  for (let i = 0; i < argv.length; i++) {
    const a = argv[i];
    if (a.startsWith("--")) {
      if (i + 1 >= argv.length) throw new UsageError("the option " + a + " needs a value");
      opts[a.slice(2)] = argv[++i];
    } else args.push(a);
  }
  return { args, opts };
}

// run is the command line's work: the status it ends with
export async function run(argv: string[]): Promise<number> {
  const { args, opts } = options(argv);
  switch (args[0]) {
    case "scan": {
      if (args.length !== 2 || !opts.out) throw new UsageError("scan takes DIR and --out FILE");
      const m = await scan(args[1], opts.glob ?? "**/*", opts.algo ?? "sha256");
      const n = await Bun.write(opts.out, JSON.stringify(m, null, 2) + "\n");
      const total = m.files.reduce((s, f) => s + f.size, 0);
      console.log("scanned " + m.files.length + " files, " + total + " bytes, " + m.algo + "; wrote " + n + " bytes to " + opts.out);
      return 0;
    }
    case "verify": {
      if (args.length !== 2) throw new UsageError("verify takes FILE");
      const m = (await Bun.file(args[1]).json()) as Manifest;
      const problems = await verify(m);
      for (const p of problems) console.log(p);
      console.log(problems.length === 0 ? "all " + m.files.length + " files match" : problems.length + " of " + m.files.length + " files differ");
      return problems.length === 0 ? 0 : 1;
    }
    case "hash": {
      if (args.length !== 1) throw new UsageError("hash reads standard input alone");
      const bytes = new Uint8Array(await Bun.stdin.arrayBuffer());
      const sha = new Bun.CryptoHasher("sha256").update(bytes).digest("hex");
      console.log("stdin: " + bytes.length + " bytes, sha256 " + sha + ", wyhash " + BigInt.asUintN(64, BigInt(Bun.hash(bytes))).toString(16));
      return 0;
    }
    default:
      throw new UsageError(args[0] === undefined ? "a command" : "no command " + args[0]);
  }
}
