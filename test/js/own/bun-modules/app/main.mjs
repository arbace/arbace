// JS11.4 modules (the engine's module records on the Bun host): each line a behaviour of Bun 1.4.5's loader, its
// statement in want.out.
const log = (...a) => console.log(...a);

// 1. A user-defined accessor of node:process is read while the builtin loads; its getter require()s a module whose graph
// imports node:process again, then throws: every import that needs the builtin fails with the getter's error
// (builtin-esm-lazy-exports.test.ts's link re-entrancy cases).
Object.defineProperty(process, "userDefined", {
  enumerable: true,
  configurable: true,
  get() {
    try {
      require("./lazy/Q.mjs");
    } catch {}
    throw new Error("getter throws");
  },
});
const r = {};
try {
  await import("./lazy/E.mjs");
  r.E = "evaluated";
} catch (e) {
  r.E = e.message;
}
try {
  r.X = (await import("./lazy/X.mjs")).x;
} catch (e) {
  r.X = e.message;
}
delete process.userDefined;
log("lazy", JSON.stringify(r));

// 2. A module that waited on an async dependency and then failed on a sibling: when the dependency's top-level await ends,
// the failed module is not run (GatherAvailableAncestors over a parent evaluated with its error).
await import("./g/b.mjs").catch((e) => log("errored", e.message));
await new Promise((res) => setTimeout(res, 5));
log("async dependency settled");

// 3. A module whose top-level await imports a module that imports it back: the importer is not waited for (JavaScriptCore's
// loader in Bun; ECMA-262 would wait forever).
log("reentry", (await import("./tla/entry.mjs")).result);
// Two dynamic imports of modules that share a module in its top-level await: each waits for it (its exports set after the
// await), as ECMA-262 has it: the exception above is the awaiting module's own import alone.
const [c1, c2] = await Promise.all([import("./tla/consumer1.mjs"), import("./tla/consumer2.mjs")]);
log("siblings", c1.FOO, c2.BAR);

// 4. A namespace's __esModule: settable to a marker read as true or undefined; require of an ES module sets it.
const esm = await import("./esm/self.mjs");
log("esModule", JSON.stringify(esm.check()));

// 5. An import of a name two star exports give: Bun's (JavaScriptCore's) message.
await import("./star/named.mjs").catch((e) => log(String(e)));

// 6. TypeScript: a top-level await makes a file a module (its require still there); type-only imports beside
// module.exports leave it CommonJS; await in a function that is not async is a SyntaxError.
log("ts", JSON.stringify((await import("./ts/main.ts")).default));
await import("./ts/bad-await.ts").catch((e) => log(e.name, e.message));
// A TypeScript module with neither import nor export still has its top level in the await context: `await (...)` in an
// unbraced for-of or while body is an await, not a call of a variable named await.
await import("./ts/tla.ts");
