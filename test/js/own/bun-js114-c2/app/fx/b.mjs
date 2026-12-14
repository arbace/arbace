import { hoisted, before } from "./a.mjs";
console.log("b evaluated");
export function fromB() { return hoisted() + ":" + before; }
