// JS11.4 (the engine slice): a builtin's ES module as Bun's loader makes it from the CommonJS exports object, its exports
// that the builtin's own accessors give read on their first binding (rt's lazy exports).
const fs = require("node:fs");
const STREAMS = ["ReadStream", "WriteStream", "FileReadStream", "FileWriteStream", "Utf8Stream"];
const kinds = () => STREAMS.filter((k) => typeof Object.getOwnPropertyDescriptor(fs, k).get !== "function").join(",") || "-";
const log = (...a) => console.log(...a);

// 0. A user-defined accessor on the exports object is read when an import of the builtin first loads it (once).
let reads = 0;
Object.defineProperty(fs, "userValue", { enumerable: true, configurable: true, get() { reads++; return 41 + reads; } });

// 1. Importing node:fs runs none of the stream accessors; `in` on its namespace reads nothing; a read materializes one.
const ns = await import("node:fs");
log("after import", reads, kinds(), "WriteStream" in ns, kinds());
log("read", typeof ns.WriteStream, ns.WriteStream === fs.WriteStream, kinds());

// 2. A named import materializes the binding it links, through a re-export too; an alias is the same class.
const { ReadStream, FileReadStream } = await import("./named.mjs");
log("linked", kinds(), ReadStream === fs.ReadStream, FileReadStream === ReadStream);

// 3. The namespace's keys are the exports object's own enumerable keys and "default".
log("keys", Object.keys(ns).sort().join() === [...Object.keys(fs), "default"].sort().join());

// 4. The user accessor's value is the one read at the load, through a re-export.
log("user accessor", (await import("./user.mjs")).v, reads);

// 5. node:process exports its prototype chain's enumerable properties, read at the load.
Object.defineProperty(Object.getPrototypeOf(process), "inheritedValue", { enumerable: true, configurable: true, get: () => "inherited" });
log("process", (await import("./proc.mjs")).v);
