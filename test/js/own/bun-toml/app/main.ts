// TOML imports (doc/js/SPEC.md §17.2's JS10.1): Arbace's own reader of TOML 1.0.0; the date-times as Temporal's values,
// as Bun's loader gives them (docs/runtime/toml.mdx).
import doc from "./doc.toml";
import { title, owner } from "./doc.toml";

const show = (v: unknown): string => typeof v === "number" ? String(v) : (v && typeof v === "object" && !Array.isArray(v) && Object.getPrototypeOf(v) !== Object.prototype ? (v as object).constructor.name + "(" + String(v) + ")" : JSON.stringify(v));
console.log("title: " + title + ", named and default agree: " + (owner === doc.owner));
console.log("keys: " + Object.keys(doc).join(","));
for (const [k, v] of Object.entries(doc.values)) console.log("values." + k + ": " + show(v));
for (const [k, v] of Object.entries(doc.dates)) console.log("dates." + k + ": " + show(v));
console.log("strings: " + JSON.stringify(doc.strings));
console.log("dotted: " + JSON.stringify(doc.site));
console.log("inline: " + JSON.stringify(doc.point));
console.log("products: " + JSON.stringify(doc.products));
console.log("fruits: " + JSON.stringify(doc.fruits));
console.log("nested arrays: " + JSON.stringify(doc.matrix));
for (const bad of ["./bad-twice.toml", "./bad-big.toml", "./bad-syntax.toml"]) {
  try {
    await import(bad);
    console.log(bad + ": loaded");
  } catch (e) {
    console.log(bad + ": " + (e as Error).name + ": " + (e as Error).message.replace(/^.* in \/app\//, ""));
  }
}
