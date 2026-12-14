// Bun.Glob: match and scan over a mounted tree (JS10.5)
const cases = [
  ["*.ts", ["a.ts", "a.js", "src/a.ts", ".ts"]],
  ["**/*.ts", ["a.ts", "src/lib/deep.ts", "src/a.js"]],
  ["src/**/*.{ts,js}", ["src/a.ts", "src/x/y.js", "lib/a.ts"]],
  ["file{1..3}.txt", ["file2.txt", "file4.txt"]],
  ["v{01..10}", ["v07", "v7", "v10"]],
  ["[a-c]?.md", ["ab.md", "dx.md", "a.md"]],
  ["[!a]*", ["abc", "bcd"]],
  ["!*.ts", ["a.ts", "a.js"]],
  ["**/!(*.d).ts", ["x/deep.ts", "x/deep.d.ts"]],
  ["+(ab|c).txt", ["ababc.txt", "abd.txt"]],
  ["foo/**", ["foo", "foo/", "foo/bar/baz"]],
  ["\\*.ts", ["*.ts", "a.ts"]],
];
for (const [p, paths] of cases) {
  const g = new Bun.Glob(p);
  console.log(p, paths.map(x => x + "=" + g.match(x)).join(" "));
}
console.log(new Bun.Glob("{" + "a,".repeat(5000) + "a}b").match("az"));
console.log([...new Bun.Glob("**/*.ts").scanSync({ cwd: "tree" })].join(" "));
console.log([...new Bun.Glob("**/*.ts").scanSync({ cwd: "tree", dot: true })].join(" "));
console.log([...new Bun.Glob("src/*").scanSync({ cwd: "tree", onlyFiles: false })].join(" "));
console.log([...new Bun.Glob("*.{ts,js}").scanSync({ cwd: "/app/tree", absolute: true })].join(" "));
const found = [];
for await (const f of new Bun.Glob("src/**/*.test.ts").scan("tree")) found.push(f);
console.log(found.join(" "));
try { new Bun.Glob(5); } catch (e) { console.log(e.name, e.message); }
