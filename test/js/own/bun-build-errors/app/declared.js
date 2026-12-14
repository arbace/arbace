import module from "node:module";
import { x as exports } from "./dep.js";
globalThis.heard = [typeof module.createRequire, exports];
