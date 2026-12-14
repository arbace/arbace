// Bun's data loaders and interop as Bun 1.4.5 gives them: an empty JSONC or TOML file an empty object, an empty JSON file
// JavaScriptCore's EOF error, package.json read as JSONC, JSONC strings as JSON.parse reads them (Bun.JSONC.parse too),
// an unknown extension the file loader's path, an __esModule getter not called, a deeply nested TOML document a
// RangeError, and require of an ES module from inside its own evaluation its live namespace.
import { createRequire } from "node:module";
const require = createRequire(import.meta.url);
const show = v => JSON.stringify(v);

console.log("empty jsonc:", show((await import("./data/empty.jsonc")).default));
console.log("comment-only jsonc:", show((await import("./data/comment.jsonc")).default));
console.log("empty toml:", show((await import("./data/empty.toml")).default));
await import("./data/empty.json").then(() => console.log("empty json: loaded"), e => console.log("empty json:", e.name, e.message));
console.log("package.json as jsonc:", show(require("./pkg/package.json")));
const units = o => show(Object.values(o).map(s => [...s].map(c => c.codePointAt(0))));
const text = await Bun.file(import.meta.dir + "/data/surrogates.jsonc").text();
console.log("surrogates:", units((await import("./data/surrogates.jsonc")).default) === units(JSON.parse(text)));
console.log("Bun.JSONC:", show(Bun.JSONC.parse('{ "a": [1, 2,], // c\n }')), units(Bun.JSONC.parse(text)) === units(JSON.parse(text)));
for (const bad of ["", "{"]) {
  try { Bun.JSONC.parse(bad); } catch (e) { console.log("Bun.JSONC refuses:", show(bad), e.name, e.message.startsWith("JSONC Parse error: ")); }
}
const png = (await import("./data/logo.png")).default;
console.log("file loader:", png, (await import("./data/empty.json", { with: { type: "file" } })).default);
const g = await import("./data/getter.cjs");
console.log("__esModule getter:", typeof g.default, g.named, globalThis.getterCalls);
const deep = "[" + "a.".repeat(20000) + "a]\nd = 1\n";
await Bun.write(import.meta.dir + "/../tmp/deep.toml", deep).then(
  () => import("../tmp/deep.toml").then(() => console.log("deep toml: loaded"), e => console.log("deep toml:", e.name)),
  () => console.log("deep toml: not written"));
const ok = "[" + "a.".repeat(999) + "a]\nd = 1\n";
await Bun.write(import.meta.dir + "/../tmp/ok.toml", ok);
let t = (await import("../tmp/ok.toml")).default, depth = 0;
while (t.a) { t = t.a; depth++; }
console.log("toml depth 1000:", depth, t.d);
await import("./data/cycle.mjs");
console.log("require in its own evaluation:", show(globalThis.cycle));
console.log("NODE_PATH:", require("np-pkg").from);
console.log("module.exports under type module:", require("esm-typed/thing").kind);
console.log(".cjs as .cts:", (await import("./data/esm.cjs")).cts);
