// Bun's extension order (doc/js/SPEC.md §17.2's JS10.1; Bun's src/bundler/options.rs, the target bun's lists): an import
// tries .tsx .jsx .mts .ts .mjs .js .cts .cjs .json, a require .tsx .ts .jsx .cts .cjs .js .mjs .mts .json, and inside
// node_modules an import .mjs .jsx .mts .js .cjs .tsx .ts .cts .json, a require .jsx .cjs .js .mjs .mts .tsx .ts .cts
// .json; a directory's package.json "main", else its index file in the same order; a .js specifier naming a .ts file.
import both from "./both/x"; // x.ts and x.js and x.mjs: .mts and .ts before .mjs and .js
import mjsjs from "./both/y"; // y.mjs and y.js: .mjs first
import cjsjson from "./both/z"; // z.cjs and z.json: .cjs first
import dirMain from "./dir-main"; // package.json "main": "lib/entry" (its extension found too)
import dirIndex from "./dir-index"; // index.ts before index.js
import viaJs from "./both/only-ts.js"; // only-ts.ts, written as .js
import nm from "nm-order"; // inside node_modules an import takes .mjs before .ts
import { createRequire } from "node:module";

const require = createRequire(import.meta.url);
console.log("import ./both/x: " + both);
console.log("import ./both/y: " + mjsjs);
console.log("import ./both/z: " + cjsjson);
console.log("import ./dir-main: " + dirMain);
console.log("import ./dir-index: " + dirIndex);
console.log("import ./both/only-ts.js: " + viaJs);
console.log("import nm-order: " + nm);
console.log("require ./both/x: " + require.resolve("./both/x").slice(5));
console.log("require ./both/y: " + require.resolve("./both/y").slice(5));
console.log("require nm-order/index: " + require.resolve("nm-order/index").slice(5));
console.log("exact file first: " + require.resolve("./both/x.js").slice(5));
