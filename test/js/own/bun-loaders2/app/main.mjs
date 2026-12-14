// own/bun-loaders2: the YAML, JSON5 and XML loaders, the file-like loaders, the sqlite loader and Bun.ModuleGraph
import yaml, { title, count } from "./data/doc.yaml";
import multi from "./data/multi.yaml";
import json5 from "./data/conf.json5";
import feed, { feed as feedRoot } from "./data/feed.xml";
import wasmPath from "./data/blob.wasm";
import b64 from "./data/hello.bin" with { type: "base64" };
import dataurl from "./data/hello.bin" with { type: "dataurl" };
import asText from "./data/doc.yaml" with { type: "text" };
import { Database } from "bun:sqlite";
import { createRequire } from "node:module";
import { rmSync } from "node:fs";

const show = (label, v) => console.log(label, JSON.stringify(v, (k, x) => (typeof x === "number" && !Number.isFinite(x) ? String(x) : x)));

show("yaml", yaml);
show("yaml named", { title, count });
show("yaml multi", multi);
show("yaml shared alias", yaml.derived.host === yaml.base.host);
show("json5", json5);
show("xml", feed);
show("xml root", feedRoot === feed.feed);
console.log("wasm", wasmPath.endsWith("/data/blob.wasm"));
console.log("base64", b64, "dataurl", dataurl);
console.log("text", asText.split("\n")[0]);

const req = createRequire(import.meta.url);
show("require yaml", req("./data/multi.yaml"));
show("require json5", req("./data/conf.json5").nested.deep.deeper);

for (const type of ["yaml", "json5", "xml", "jsonc", "toml"]) {
  const m = await import("./data/empty.dat", { with: { type } });
  console.log("empty", type, JSON.stringify(m.default));
}
for (const type of ["wasm", "base64", "dataurl"]) {
  const m = await import("./data/empty.dat", { with: { type } });
  console.log("empty", type, m.default.endsWith("/data/empty.dat"));
}
for (const type of ["js", "jsx", "ts", "tsx"]) {
  const m = await import("./data/empty.dat", { with: { type } });
  console.log("empty", type, Object.keys(m).length, m.default);
}

try {
  await import("./data/bad.xml");
} catch (e) {
  console.log("bad xml", e.name, e.message, e.position.line, e.position.column, JSON.stringify(e.position.lineText));
}
try {
  await import("./data/doc.yaml", { with: { type: "xml" } });
} catch (e) {
  console.log("yaml as xml", e.name, e.message.split(" (")[0]);
}

rmSync("/tmp/loaders2.sqlite", { force: true });
const seed = new Database("/tmp/loaders2.sqlite");
seed.run("create table t (n integer)");
seed.close();
const db = await import("/tmp/loaders2.sqlite", { with: { type: "sqlite" } });
console.log("sqlite", db.default instanceof Database, db.db === db.default);
db.db.run("insert into t values (1), (2), (3)");
console.log("rows", JSON.stringify(db.db.query("select sum(n) as s from t").get()));
db.db.close();

// Bun.ModuleGraph: a registry of its own, its own require.cache, current only inside it
console.log("outside", Bun.ModuleGraph.current);
const graph = new Bun.ModuleGraph();
const ns = await graph.import(new URL("./graph/entry.cjs", import.meta.url).pathname);
console.log("graph export", ns.default.where, ns.default.main, ns.default.inCache, ns.default.cacheKeys);
const again = await new Bun.ModuleGraph().import(new URL("./graph/entry.cjs", import.meta.url).pathname);
console.log("fresh instance", again.default.counter, ns.default.counter, again.default !== ns.default);
console.log("host cache", Object.keys(require.cache).some(k => k.endsWith("/graph/entry.cjs")));
console.log("run", graph.run(() => Bun.ModuleGraph.current === graph), Bun.ModuleGraph.current);
graph.dispose();
try {
  await graph.import("./graph/entry.cjs");
} catch (e) {
  console.log("disposed", e.code);
}
