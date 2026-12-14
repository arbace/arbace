export function hoisted() { return "h"; }
export const before = "before";
const b = require("./b.mjs");
const self = require("./a.mjs");
console.log(JSON.stringify({ fromB: b.fromB(), selfBefore: self.before, later: (() => { try { return self.later; } catch (e) { return e.constructor.name; } })() }));
export const later = "later";
