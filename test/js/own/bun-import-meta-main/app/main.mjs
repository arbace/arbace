// import.meta.main says whether the module is the main one now: it follows an assignment to Bun.main, in the main module and
// in an imported one, and not the module's own path property; it is listed and spread as any other property of import.meta.
import * as other from "./other.mjs";
import { createRequire } from "node:module";

const common = createRequire(import.meta.url)("./common.cjs");
const state = () => [import.meta.main, other.main(), common.main()].join(" ");
console.log("at first:", state());
const entry = Bun.main;

Bun.main = other.path;
console.log("Bun.main the imported module's:", state());
Bun.main = common.path;
console.log("Bun.main the required module's:", state());
Bun.main = "/nowhere.mjs";
console.log("Bun.main no module's:", state());
Bun.main = 7;
console.log("Bun.main no path:", state());

Bun.main = entry;
Object.defineProperty(import.meta, "path", { value: other.path });
console.log("another path property:", state());

const d = Object.getOwnPropertyDescriptor(import.meta, "main");
console.log("enumerable:", d.enumerable, "configurable:", d.configurable, "listed:", Object.keys(import.meta).includes("main"), "spread:", { ...import.meta }.main);
try {
  import.meta.main = 1;
  console.log("assigned");
} catch (e) {
  console.log("read only:", e.name);
}
