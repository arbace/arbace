Object.defineProperty(require("node:module"), "globalPaths", { configurable: true, enumerable: true, get() { throw new Error("getter throws"); } });
for (const f of ["./e.mjs", "./e.mjs"]) {
  try {
    await import(f);
    console.log("evaluated");
  } catch (e) {
    console.log(e.message);
  }
}
try {
  await import("file:///50%deposit.ts");
} catch (e) {
  console.log(e.message.startsWith("Cannot find module") ? "Cannot find module" : e.message);
}
const css = await import("./style.css", { with: { type: "css" } });
console.log("css", JSON.stringify(css.default));
