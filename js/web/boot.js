// The page's engine switch (doc/js/SPEC.md §16.2, JS8.3; JSS69 (a)): the module script of a page bin/js page builds with
// page.edn's `:engine true`, beside jsi's loader (loader.js), Go's wasm_exec.js, jsi.wasm and engine.json in the page's
// engine/. The page's app runs on one engine of two, chosen by the page's URL:
//
//   (no engine parameter)   the browser's own engine: the page's script as the build without the switch makes it (the panel's
//                           panel.js, or the app's entry), engine.json's "browser";
//   ?engine=arbace          Arbace's: jsi.wasm, started by the loader, evaluates the app's modules (engine.json's "entry"
//                           and "files") and reaches the page's objects through jsi's bridge; the browser's engine evaluates
//                           only this module, the loader and wasm_exec.js.
//
// The switch itself is the page's markup (index.html's <nav id="engine">: "engine: browser | Arbace", two links); this module
// marks the engine that runs and keeps the page's other query parameters on the links. Nothing else of the page is touched,
// so that the app's stream on either engine is the app's alone.
const params = new URLSearchParams(location.search);
const engine = params.get("engine") === "arbace" ? "arbace" : "browser";
const nav = document.getElementById("engine");
if (nav) {
  for (const name of ["browser", "arbace"]) {
    const a = document.getElementById(`engine-${name}`);
    if (!a) continue;
    const q = new URLSearchParams(location.search);
    if (name === "arbace") q.set("engine", "arbace");
    else q.delete("engine");
    const s = q.toString();
    a.setAttribute("href", s ? `?${s}` : location.pathname);
    if (name === engine) a.classList.add("on");
  }
}
if (engine === "arbace") {
  await import("./loader.js");
} else {
  const r = await fetch(new URL("engine.json", import.meta.url));
  if (!r.ok) throw new Error(`the engine switch: engine.json: ${r.status} ${r.statusText}`);
  await import((await r.json()).browser);
}
