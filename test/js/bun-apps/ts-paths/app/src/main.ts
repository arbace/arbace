// A TypeScript app with tsconfig.json's "paths" and "baseUrl" (doc/js/SPEC.md §17.2's JS10.1): the strip runs as each file
// loads; "experimentalDecorators" comes from the tsconfig this one extends.
import { add, type Pair } from "@lib/math"; // "paths" pattern "@lib/*"
import special from "@lib/special"; // the exact key wins over the pattern
import config from "config"; // "paths" with two targets: the first that exists
import { shout } from "shared/util"; // "baseUrl"
import { Greeter } from "./greeter.js"; // TypeScript's substitution: greeter.ts
import legacy = require("./legacy.cts"); // import = require in an ES module
import { Color, Geometry } from "./kinds";

const p: Pair = [2, 3];
console.log("add: " + add(...p));
console.log("special: " + special);
console.log("config: " + config.name + " v" + config.version);
console.log("shout: " + shout("baseUrl"));
const g = new Greeter("paths");
console.log("greet: " + g.greet());
console.log("calls logged: " + Greeter.calls.join(","));
console.log("legacy: " + legacy.describe());
console.log("enum: " + Color.Green + " " + Color[Color.Blue]);
console.log("namespace: " + Geometry.circle(1).toFixed(2));
console.log("import.meta.file: " + import.meta.file + ", dir: " + import.meta.dir);
