export function hoisted() { return "h"; }
export const before = "before";
const self = require("./cycle.mjs");
globalThis.cycle = [typeof self.hoisted, self.before, (() => { try { return self.later; } catch (e) { return e.constructor.name; } })()];
export const later = "later";
