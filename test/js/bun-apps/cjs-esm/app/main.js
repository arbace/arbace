// CommonJS and ES modules together (doc/js/SPEC.md §17.2's JS10.1; docs/runtime/module-resolution.mdx's "Module systems"):
// this file is ESM by its syntax (its package.json has no "type").
import counter, { inc, count } from "./lib/counter.cjs"; // CJS: default is module.exports, its keys named exports
import * as interop from "./lib/interop"; // CJS that sets __esModule: default is exports.default, no __esModule export
import plain from "./lib/plain.js"; // CJS by its use of module.exports
import user from "./lib/user.cjs"; // CJS that requires an ES module
import a from "./lib/a.cjs"; // a require cycle
import info, { name as infoName } from "./data/info.json";
import config from "./data/config.toml";
import notes from "./data/notes.txt";
import raw from "./data/raw.dat" with { type: "text" };
import shape from "./typed/shape.cts"; // TypeScript as CommonJS

console.log("counter.count before: " + count + ", default.count: " + counter.count);
inc();
console.log("after inc: named " + count + " (a snapshot), default.count " + counter.count);
console.log("interop.default: " + interop.default + ", named: " + interop.named + ", __esModule: " + interop.__esModule);
console.log("plain: " + plain.kind);
console.log("user: " + user);
console.log("cycle: " + a);
console.log("json: " + info.name + " " + infoName + " " + info.tags.join(","));
console.log("toml: " + config.server.host + ":" + config.server.port + " " + config.server.tags.length);
console.log("text: " + JSON.stringify(notes));
console.log("text by attribute: " + raw.trim());
console.log("cts: " + shape.area(3));

// require in an ES module (Bun's): CJS gives module.exports, ESM its namespace
const esm = require("./lib/esm-lib.mjs");
console.log("require(esm): " + esm.value + " " + esm.default);
console.log("require(cjs) is the import's default: " + (require("./lib/counter.cjs") === counter));
console.log("require.resolve: " + require.resolve("./lib/plain"));
console.log("__dirname: " + __dirname + ", __filename: " + __filename);
console.log("require.cache has counter: " + (require.cache["/app/lib/counter.cjs"] !== undefined));

// import() of CommonJS
const dyn = await import("./lib/plain.js");
console.log("import() of CJS: " + dyn.default.kind + " " + dyn.kind);
