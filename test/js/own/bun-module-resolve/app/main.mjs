// node:module's resolution as a program can steer it, a file required with a query string, and import("bun").
import Module, { createRequire } from "node:module";

const require = createRequire(import.meta.url);

// a file: URL is a path, percent-encoded
const spaced = createRequire(new URL("./with space/none.js", import.meta.url).href);
console.log("a file: URL with a space:", spaced("./hello"));

// CommonJS that names import.meta, by query string: each query a module of its own
const a = require("./meta.js?a=1"), b = require("./meta.js?b=2"), plain = require("./meta.js");
console.log("required with a query:", a.url.replace(/.*\//, ""), b.url.replace(/.*\//, ""), plain.url.replace(/.*\//, ""));
console.log("evaluated apart:", a !== b && b !== plain, "once each:", a === require("./meta.js?a=1"), a.count, b.count, plain.count);
console.log("path, file:", a.path === plain.path, a.file, "this:", a.self);

// require.cache
console.log("Module._cache:", Module._cache === require.cache, Object.keys(Module._cache).map(k => k.replace(/.*\//, "")).join(" "));
delete require.cache[plain.path];
console.log("after a delete:", require("./meta.js").count, require("./meta.js?a=1") === a);

// Module._resolveFilename replaced: every require and require.resolve asks it, until the original is back
const original = Module._resolveFilename;
console.log("original:", original("./meta.js", import.meta.path) === plain.path, original("./hello", { filename: import.meta.dir + "/with space/x.js" }).endsWith("/with space/hello.js"));
const asked = [];
Module._resolveFilename = function (request, parent, isMain, options) {
  asked.push([request, parent.filename.replace(/.*\//, ""), isMain, JSON.stringify(options), this === Module].join(" "));
  return request === "renamed" ? plain.path : original.call(this, request, parent, isMain, options);
};
console.log("replaced:", require("renamed") === require("./meta.js"), require.resolve("renamed", { paths: ["/x"] }) === plain.path);
console.log(asked.join("\n"));
Module._resolveFilename = 5;
try {
  require("./meta.js");
} catch (e) {
  console.log(e.name + ": " + e.message);
}
Module._resolveFilename = original;
try {
  require("renamed");
} catch (e) {
  console.log("the original again:", e.code);
}

// import("bun") is the object Bun, a computed one the module
const name = "bun";
console.log('import("bun"):', (await import("bun")) === Bun, (await import(name)) === Bun, (await import(name)).default === Bun);
