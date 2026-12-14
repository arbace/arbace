// The builtins resolution recognizes (doc/js/SPEC.md §17.2's JS10.1): node:module is provided; every other builtin is
// recognized and refused by name until its slice provides it; an unknown node: name is not a builtin; Bun's replaced
// packages resolve to builtins too.
import { createRequire, isBuiltin, builtinModules } from "node:module";
import mod from "module"; // a bare Node name, the same module

const require = createRequire(import.meta.url);
console.log("node:module: " + typeof createRequire + ", default is the same object: " + (mod.createRequire === createRequire));
console.log("require('module') === require('node:module'): " + (require("module") === require("node:module")));
console.log("isBuiltin: fs " + isBuiltin("fs") + ", node:fs " + isBuiltin("node:fs") + ", node:test " + isBuiltin("node:test") + ", test " + isBuiltin("test") + ", left-pad " + isBuiltin("left-pad"));
console.log("builtinModules has fs and path: " + (builtinModules.includes("fs") && builtinModules.includes("path")));

const specs = ["node:fs", "fs", "path", "node:test", "bun", "bun:sqlite", "bun:test", "ws", "undici", "bun:nope", "node:nope", "nope-not-installed"];
for (const spec of specs) {
  try {
    await import(spec);
    console.log(spec + ": imported");
  } catch (e) {
    console.log(spec + ": " + e.code + ": " + e.message);
  }
}
for (const spec of ["node:path", "events"]) {
  try {
    require(spec);
  } catch (e) {
    console.log("require " + spec + ": " + e.code);
  }
}
console.log("require.resolve fs: " + require.resolve("fs"));
