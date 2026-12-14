import { square } from "./math.js";
export let evaluated = square(1);
export default function fmt(name, v) { return name.padEnd(7, ".") + " " + v.toFixed(3); }
