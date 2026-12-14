// node:timers and node:timers/promises (doc/js/SPEC.md §17.2's JS10.4).
import timers from "node:timers";
import { setTimeout as sleep, setImmediate as immediate, setInterval as every, scheduler } from "node:timers/promises";
console.log(timers.setTimeout === globalThis.setTimeout, typeof timers.clearInterval, typeof timers.promises.setTimeout);
const order = [];
timers.setTimeout(() => order.push("timeout 2"), 2);
timers.setImmediate(() => order.push("immediate"));
const id = timers.setTimeout(() => order.push("cleared"), 1); timers.clearTimeout(id);
console.log(await sleep(5, "slept"), await immediate("now"));
console.log(order.join(", "));
let n = 0; for await (const v of every(3, "tick")) { console.log(v, ++n); if (n === 3) break; }
await scheduler.wait(2); console.log("waited");
const ac = { aborted: true, reason: "why" };
await sleep(1, null, { signal: ac }).catch((e) => console.log(e.name, e.code));
try { await sleep(1, null, { signal: 1 }) } catch (e) { console.log(e.code) }
