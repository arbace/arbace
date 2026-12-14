// JS11.4 slice NPM: Bun.Glob's scan as Bun's own scan tests state it (test/js/bun/glob/scan.test.ts), against what a shell would give:
// the paths keep the pattern's leading ./, a wildcard never takes a period that begins a name while a literal one does (with dot off,
// `**` does not walk through a hidden directory), a last segment that names one entry is looked at in each directory (a directory one
// may not search is an error, not a missing file), a cwd that is not there, a cwd or a pattern with a null byte or a cwd too long
// are errors raised by the call, and a walk over thousands of entries costs the length of each name, not of each path.
import fs from "node:fs";
import path from "node:path";
const { Glob } = Bun;
const out: string[] = [];
const say = (k: string, v: unknown) => out.push(k + ": " + JSON.stringify(v));
const err = (f: () => unknown) => {
  try {
    const r: any = f();
    if (r && typeof r[Symbol.iterator] === "function") [...r];
    return "no error";
  } catch (e: any) {
    return [e.code, e.syscall, e.path];
  }
};

const root = fs.mkdtempSync("/tmp/glob-scan-");
const put = (p: string) => {
  fs.mkdirSync(path.dirname(path.join(root, p)), { recursive: true });
  fs.writeFileSync(path.join(root, p), "x");
};
for (const p of [
  ".dotdir/inner.txt", ".dotdir/.hidden.txt", ".dotdir/foo/.dotdir/inner.txt", ".env", "sub/.dotdir/inner.txt", "sub/visible.txt",
  "visible.txt", "fixtures/file.md", "fixtures/first/file.md", "fixtures/first/nested/file.md", "fixtures/second/file.md",
  "packages/a/package.json", "packages/b/package.json", "packages/foo",
]) put(p);
const scan = (pattern: string, o: any = {}) => [...new Glob(pattern).scanSync({ cwd: root, ...o })].sort();

say("leading ./", [scan("./fixtures/*"), scan("./*", { cwd: root + "/fixtures" }), scan("./**", { cwd: root + "/fixtures/first" }), scan("./../*", { cwd: root + "/fixtures/first" })]);
say("no ./", [scan("fixtures/*"), scan("../*", { cwd: root + "/fixtures/first" })]);
say("absolute pattern", scan(root + "/fixtures/*").map(p => p.slice(root.length)));
say("explicit dot", [
  scan(".dotdir/inner.txt"), scan(".dotdir/*.txt"), scan(".*/inner.txt"), scan(".env"), scan(".*"), scan("**/.dotdir/inner.txt"),
  scan("sub/.dotdir/*.txt"),
]);
say("dot stays hidden", [scan("*"), scan("*.txt"), scan("*/inner.txt"), scan("**/inner.txt"), scan("**/*.txt")]);
say("dot on", [scan("**/inner.txt", { dot: true }), scan("**/.dotdir/inner.txt", { dot: true })]);
say("classes", [scan("**/*.{md,json}"), scan("**/[fp]*/*.json")]);
say("literal last segment", [scan("packages/*/package.json"), scan("packages/foo"), scan("packages/nope"), scan("packages/*/nope")]);
say("directories", scan("packages/*", { onlyFiles: false }));

// a directory one may read but not search: the literal is stat'ed, and that fails
const locked = path.join(root, "packages", "b");
fs.chmodSync(locked, 0o444);
try {
  say("unsearchable", [
    err(() => new Glob("packages/*/package.json").scanSync({ cwd: root })),
    err(() => new Glob("packages/*/package.json").scanSync({ cwd: root, absolute: true })),
  ].map(x => (Array.isArray(x) ? [x[0], x[1], typeof x[2] === "string" ? x[2].replace(root, "<root>") : x[2]] : x)));
} finally {
  fs.chmodSync(locked, 0o755);
}

// errors raised by the call
const tooLong = Buffer.alloc(100_000, "x").toString();
const g = new Glob("*.ts");
say("a cwd that is not there", [err(() => g.scanSync({ cwd: root + "/none" })).slice?.(0, 1), "async rejects:"]);
try {
  for await (const _ of g.scan({ cwd: root + "/none" })) void _;
  say("async missing cwd", "no error");
} catch (e: any) {
  say("async missing cwd", e.code);
}
say("sync throws of scan()", [err(() => g.scan({ cwd: tooLong }))[0] ?? "thrown", err(() => g.scan({ cwd: `${root}/safe\0/../x` }))[0], err(() => new Glob(`${root}/a\0b/*.ts`).scan())[0]]);
say("null bytes", [err(() => g.scanSync({ cwd: `${root}/a\0b` }))[0], err(() => g.scanSync(`${root}/a\0b`))[0], err(() => new Glob("a\0b").scanSync())[0], new Glob("a\0b").match("a\0b")]);
say("too long", [err(() => g.scanSync({ cwd: tooLong }))[0] ?? "thrown"]);

// speed: thousands of entries in a few directories, an automaton move a character
const big = path.join(root, "big");
for (let d = 0; d < 20; d++) {
  fs.mkdirSync(`${big}/d${d}/node_modules/pkg`, { recursive: true });
  for (let f = 0; f < 150; f++) fs.writeFileSync(`${big}/d${d}/node_modules/pkg/file-${f}.js`, "");
}
const t0 = Date.now();
const found = [...new Glob("**/node_modules/**/*.js").scanSync({ cwd: big })];
const all = [...new Glob("**/*").scanSync({ cwd: big, onlyFiles: false })];
say("big", [found.length, all.length, Date.now() - t0 < 4000]);
fs.rmSync(root, { recursive: true, force: true });
console.log(out.join("\n"));
