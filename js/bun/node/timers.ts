// node:timers (doc/js/SPEC.md §17.2's JS10.4): the host's timer globals (bun.go's installTimers, JS10.1: ids are handles since JS10.14, timers.go,
// the clock virtual), and the promises of node:timers/promises. Arbace's own, from Node's documentation (timers.md).
// promises is node:timers/promises' default export, as Node's timers.promises is (JS10.14)
import promises from "node:timers/promises";
const g: any = globalThis;
export const setTimeout = g.setTimeout, clearTimeout = g.clearTimeout;
export const setInterval = g.setInterval, clearInterval = g.clearInterval;
export const setImmediate = g.setImmediate, clearImmediate = g.clearImmediate;
export { promises };
export default { setTimeout, clearTimeout, setInterval, clearInterval, setImmediate, clearImmediate, promises };
