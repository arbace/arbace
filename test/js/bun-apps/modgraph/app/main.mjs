// A module graph over node_modules and package.json's "exports" (doc/js/SPEC.md §17.2's JS10.1): each line says which file
// Bun's resolution picks, by the rule the comment names (docs/runtime/module-resolution.mdx; Node's ESM resolution).
import cond from "cond-pkg"; // "exports" "." with conditions: "bun" is the first that matches in the file's order
import feature from "cond-pkg/feature"; // a subpath with its own conditions: "import" before "default"
import alpha from "cond-pkg/features/alpha"; // the pattern "./features/*"
import beta from "cond-pkg/features/deep/beta"; // the longer prefix "./features/deep/*" wins
import order from "order-pkg"; // "import" is written before "bun": the first written wins
import util from "@acme/util"; // a scoped package without "exports": its "main"
import legacy from "legacy"; // no "main": its index.js
import modonly from "modonly"; // only "module"
import dep from "dep"; // the top-level node_modules/dep
import nested from "nested"; // nested imports its own node_modules/dep
import self from "selfref"; // a package that imports itself by its name
import config from "#config"; // package.json "imports"
import greet from "#internal/greet"; // an "imports" pattern
import viaImports from "#dep"; // an "imports" target that is a bare package
import lib from "./src/lib"; // a directory: its index.js
import { createRequire } from "node:module";

console.log("cond-pkg: " + cond);
console.log("cond-pkg/feature: " + feature);
console.log("cond-pkg/features/alpha: " + alpha);
console.log("cond-pkg/features/deep/beta: " + beta);
console.log("order-pkg: " + order);
console.log("@acme/util: " + util.name);
console.log("legacy: " + legacy.name);
console.log("modonly: " + modonly);
console.log("dep: " + dep.version);
console.log("nested: " + nested);
console.log("selfref: " + self);
console.log("#config: " + config.mode);
console.log("#internal/greet: " + greet("graph"));
console.log("#dep: " + viaImports.version);
console.log("./src/lib: " + lib);

// require takes "require" where import takes "import" (and "bun", written first, still wins for both)
const require = createRequire(import.meta.url);
console.log("require cond-pkg/feature: " + require("cond-pkg/feature"));
console.log("require.resolve cond-pkg: " + require.resolve("cond-pkg"));
console.log("import.meta.resolve cond-pkg: " + import.meta.resolve("cond-pkg"));

// a subpath "exports" leaves out, and one it excludes with null
for (const spec of ["cond-pkg/lib/features/alpha.js", "cond-pkg/features/private/secret"]) {
  try {
    await import(spec);
    console.log(spec + ": loaded");
  } catch (e) {
    console.log(spec + ": " + e.code);
  }
}
