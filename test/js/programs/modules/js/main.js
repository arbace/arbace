// A module graph: main imports shapes and fmt; shapes imports math; fmt imports math too (one instance, evaluated once).
import { Circle, Square, total } from "./lib/shapes.js";
import fmt, { evaluated } from "./lib/fmt.js";
import * as math from "./lib/math.js";

const shapes = [new Circle(1), new Square(2), new Circle(0.5)];
for (const s of shapes) console.log(fmt(s.name, s.area()));
console.log(fmt("total", total(shapes)));
console.log("math evaluated", math.count(), "time(s); fmt evaluated", evaluated);
console.log("live binding", math.calls);
math.square(3);
console.log("live binding", math.calls);
