// Bun's resolution as Bun 1.4.5 gives it: Bun.resolveSync and Bun.resolve, the ResolveMessage a failed resolution
// throws (Node's message and code by import kind), query strings, require.cache's eviction of ES modules, data: URLs,
// exports targets (a pattern's extensionless target, a percent-encoded one), a version after a package's name, the
// TypeScript substitutions, a .tsx file without JSX, and an unhandled rejection's report.
import { createRequire } from "node:module";
const require = createRequire(import.meta.url);
const dir = import.meta.dir;
const show = e => `${e.name} ${e.code} ${JSON.stringify(e.message)}`;

console.log("resolveSync:", Bun.resolveSync("./lib/count.js", dir));
console.log("resolveSync query:", Bun.resolveSync("./lib/count.js?v=1", dir));
console.log("resolveSync builtin:", Bun.resolveSync("fs", dir));
for (const args of [[], [null, dir], ["./x"], ["./x", null], ["./x", dir, 1]]) {
  try { Bun.resolveSync(...args); } catch (e) { console.log("resolveSync args:", show(e)); }
}
try { Bun.resolveSync("./nope.js", dir); } catch (e) {
  console.log("missing:", show(e), e instanceof Error, Object.getPrototypeOf(e) === ResolveMessage.prototype);
  console.log("missing fields:", e.specifier, e.referrer, e.importKind, e.level, e.position, e.line, e.column);
  console.log("missing string:", String(e));
}
await Bun.resolve("./nope.js", dir).catch(e => console.log("Bun.resolve rejects:", show(e)));
try { new ResolveMessage(); } catch (e) { console.log("constructor:", e.name, e.message); }

try { require("./nope.cjs"); } catch (e) { console.log("require:", show(e), JSON.stringify(e.requireStack)); }
try { require.resolve("node:nope"); } catch (e) { console.log("require.resolve node:", show(e)); }
try { require("node:nope"); } catch (e) { console.log("require node:", show(e)); }
for (const s of ["nope-pkg/sub", "@scope/nope", "./nope.mjs", "bun:nope", "node:nope"]) {
  await import(s).catch(e => console.log("import:", s, show(e)));
}

const a = await import("./lib/count.js?a");
const b = await import("./lib/count.js?b");
const a2 = await import("./lib/count.js?a");
console.log("queries:", a.n, b.n, a2 === a, a.url.endsWith("count.js?a"), b.url.endsWith("count.js?b"));
console.log("import.meta.resolve query:", import.meta.resolve("./lib/count.js?q=1").endsWith("/lib/count.js?q=1"));
console.log("require.resolve query:", require.resolve("./lib/count.js?q"));
delete require.cache[dir + "/lib/count.js?a"];
const a3 = await import("./lib/count.js?a");
console.log("evicted:", a3 === a, a3.n);

const d = await import("data:text/javascript,export default 6 * 7");
const d64 = await import("data:text/javascript;base64," + btoa("export const s = 'base64'"));
console.log("data:", d.default, d64.s);
await import("data:text/javascript").catch(e => console.log("bad data:", show(e)));

console.log("wildcard:", require("wpkg/feature/alpha"), (await import("wpkg/feature/alpha")).default);
console.log("encoded:", require("wpkg/space"));
console.log("version:", require("vpkg@1.2.3"));
console.log(".js as .mts:", (await import("./lib/typed.js")).typed);
console.log(".tsx without JSX:", (await import("./lib/plain.tsx")).plain);
const c1 = await import("./lib/conf.json?1"), c2 = await import("./lib/conf.json?2"), c3 = await import("./lib/conf.json#f");
console.log("data queries:", c1 === c2, c1 === c3, c1.k, c3.k);
console.log("text require:", JSON.stringify(require("./lib/note.txt")));
console.log("paths skip .d.ts:", (await import("dt")).t, (await import("dts/dt")).t);
try { import.meta.resolveSync("#foo", "file:/Users/chloe"); } catch (e) { console.log("URL referrer:", e.name, e.code); }

process.on("unhandledRejection", (reason, promise) => {
  console.log("unhandledRejection:", reason.code, promise === pending);
});
const pending = Bun.resolve("./still-nope.js", dir);
