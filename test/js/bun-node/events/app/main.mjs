// node:events (doc/js/SPEC.md §17.2's JS10.4): EventEmitter, once, on, errorMonitor.
import EventEmitter, { once, on, errorMonitor } from "node:events";
import { createRequire } from "node:module";
const require = createRequire(import.meta.url);
const EE = require("events");
console.log(EE === EventEmitter, EE.EventEmitter === EventEmitter, typeof EE.once, EventEmitter.defaultMaxListeners);
const e = new EventEmitter();
e.on("newListener", (n) => console.log("newListener", n));
e.on("x", (a, b) => console.log("x1", a, b));
e.prependOnceListener("x", () => console.log("x0 once"));
console.log(e.emit("x", 1, 2), e.emit("x", 3, 4), e.emit("nothing"), e.listenerCount("x"), e.eventNames().join(","));
e.on(errorMonitor, (err) => console.log("monitor", err.message));
try { e.emit("error", new Error("bad")) } catch (err) { console.log("thrown", err.message) }
try { new EventEmitter().emit("error", "str") } catch (err) { console.log(err.code, err.message) }
const f = () => console.log("never"); e.on("y", f); e.off("y", f); console.log(e.emit("y"), e.listeners("x").length, e.rawListeners("x").length);
class My extends EventEmitter {}
const m = new My();
setTimeout(() => m.emit("ready", 42, "go"), 5);
console.log(JSON.stringify(await once(m, "ready")));
setTimeout(() => m.emit("error", new Error("once rejects")), 5);
await once(m, "never").catch((err) => console.log("once:", err.message));
const it = on(m, "tick");
setTimeout(() => { m.emit("tick", 1); m.emit("tick", 2); }, 1);
let n = 0; for await (const v of it) { console.log("tick", JSON.stringify(v)); if (++n === 2) break; }
function Old() { EventEmitter.call(this) } Object.setPrototypeOf(Old.prototype, EventEmitter.prototype);
const o = new Old(); o.once("z", () => console.log("old z")); o.emit("z"); o.emit("z");
const c = new EventEmitter({ captureRejections: true });
c.on("job", async () => { throw new Error("async boom") });
c.on("error", (err) => console.log("captured", err.message));
c.emit("job");
