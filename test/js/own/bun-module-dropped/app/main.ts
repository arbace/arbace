// A module that require.cache drops is collected: its functions, its import.meta and its namespace, so that a program that loads
// a file again and again (an ES module, with a query or without; a CommonJS one) holds the last alone (JS11.4, 2026-12-14: the engine's
// table from a module's code to its record held every one; import-meta.test.js's "a collected module does not leak its url").
import { createRequire } from "node:module";
const require = createRequire(import.meta.url);

const g = globalThis as any;
g.metas = []; g.functions = []; g.exported = [];
const alive = (a: WeakRef<object>[]) => a.filter(r => r.deref() !== undefined).length;
const esm = require.resolve("./esm.mjs"), cjs = require.resolve("./cjs.cjs");

const loads: [string, () => Promise<unknown>][] = [
  ["import", async () => { const m = await import("./esm.mjs"); delete require.cache[esm]; return m; }],
  ["import with a query", async () => { const m = await import("./esm.mjs?v=1"); delete require.cache[esm + "?v=1"]; return m; }],
  ["require", async () => { const m = require("./cjs.cjs"); delete require.cache[cjs]; return m; }],
];
for (const [name, load] of loads) {
  g.metas.length = g.functions.length = g.exported.length = 0;
  for (let i = 0; i < 30; i++) g.exported.push(new WeakRef((await load()) as object));
  for (let i = 0; i < 4; i++) { await Bun.sleep(1); Bun.gc(true); }
  const held = [alive(g.metas), alive(g.functions), alive(g.exported)];
  console.log(name + ":", g.functions.length, "evaluated, at most 2 held:", held.every(n => n <= 2), held.every(n => n <= 2) ? "" : held);
}
