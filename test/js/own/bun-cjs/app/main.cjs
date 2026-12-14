#!/usr/bin/env bun
// CommonJS's module object and require (doc/js/SPEC.md §17.2's JS10.1): the main module, module.paths, require.cache,
// the hashbang line, ESM interop in a package of "type": "module", import() from CommonJS, an exception thrown while
// loading.
console.log("require.main === module: " + (require.main === module) + ", module.id: " + module.id);
console.log("module.filename: " + module.filename + ", loaded while running: " + module.loaded);
console.log("module.paths: " + module.paths.join(" "));
console.log("this === module.exports: " + (this === module.exports));
const child = require("./child.js");
console.log("child: " + child.name + ", its require.main is ours: " + child.mainIsMain + ", its module.id: " + child.id);
console.log("cache keys: " + Object.keys(require.cache).join(" "));
delete require.cache["/app/child.js"];
console.log("required again after a delete from the cache: " + (require("./child.js") !== child));
const esmPkg = require("./pkg-esm/lib.cjs");
console.log("pkg-esm/lib.cjs (CJS in a package of type module): " + esmPkg.kind);
try {
  require("./throws.js");
} catch (e) {
  console.log("a throwing module: " + e.message + ", not cached: " + (require.cache["/app/throws.js"] === undefined));
}
import("./pkg-esm/interop-cjs.cjs").then((ns) => {
  console.log("import() from CommonJS of CommonJS in a package of type module: default is module.exports " + (ns.default.default === "exports.default") + ", __esModule a named export " + ns.__esModule);
});
