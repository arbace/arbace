// import.meta's Bun properties (doc/js/SPEC.md §17.2's JS10.1; docs/runtime/module-resolution.mdx's table).
import { meta as libMeta } from "./lib/other.js";

const keys = ["dir", "dirname", "file", "filename", "path", "url", "main"] as const;
for (const k of keys) console.log("main " + k + ": " + import.meta[k]);
for (const k of keys) console.log("lib " + k + ": " + libMeta[k]);
console.log("resolve: " + import.meta.resolve("./lib/other.js") + " " + import.meta.resolve("node:module"));
console.log("require: " + typeof import.meta.require + ", the same as the free require: " + (import.meta.require === require));
console.log("require through import.meta: " + import.meta.require("./lib/data.json").answer);
// a path is resolved by its text, as Bun's import.meta.resolve does: the file need not exist
console.log("resolve of a missing file: " + import.meta.resolve("./missing.js"));
try {
  import.meta.resolve("missing-package");
} catch (e) {
  console.log("resolve of a missing package: " + (e as any).code);
}
