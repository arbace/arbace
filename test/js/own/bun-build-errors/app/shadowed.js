import { x } from "./dep.js";
const o = { module: x, exports: "module.exports" };
globalThis.heard = [((module, exports) => module + exports)(o.module, 1), o.exports];
