// jsi run's console (doc/js/SPEC.md §11.7.1, "jsi run's host"): log, info and debug on standard output, warn and error on
// standard error (this case's run reads both, in order: standard output is flushed before a line on standard error), each
// line as Bun's console.log formats it (go/arbace/js/bun's prelude, inspect and formatArgs, its plain cases): a string at the
// top level as it is, nested quoted; numbers (-0), booleans, null, undefined, bigints; several arguments space-joined; the
// format specifiers %s %d %i %f %j %o %O %c and %%; arrays on one line while short, objects a property a line, two levels
// deep; functions, classes, cycles, holes, Map, Set, Date, RegExp, boxed primitives, a promise's state; an Error as its name
// and message (Bun prints its source and stack, jsi does not).
console.log("hello", 1, -0, true, null, undefined, 10n, "x");
console.info([1, "a", [2, [3, [4]]]], []);
console.debug({ a: 1, b: "s", c: { d: { e: { f: 1 } } }, "a-b": {}, g: [] });
console.log("%s is %d years, %i, %f and %j; %o %% %c%s", "Bob", 42.9, -3.7, "1.5", { a: [1] }, [1], "css", "end", "extra", 2);
console.log("%s %s", "only");
console.log(function foo() {}, class A {}, class B extends Array {}, () => {}, async function af() {}, function* g() {});
console.log(["x", 'y"z', ""], -0, [-0]);
var o = { name: "o" };
o.self = o;
console.log(o);
console.log(Object.create(null), [1, , 3], [, , ,]);
class P {
  constructor() {
    this.x = 1;
  }
}
console.log(new P(), { get g() { return 1; }, set s(v) {}, get gs() { return 1; }, set gs(v) {} });
console.log([1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12]);
console.log([{ a: 1 }]);
console.log(new Map([["k", 1]]), new Set([1]), new Map(), new Date(0), /a+/g);
console.log(new Number(3), new String("s"), new Boolean(false), Symbol("s"), Promise.resolve(1), new Promise(function () {}));
console.log(new TypeError("bad"), { e: new Error("inner") });
console.log(typeof console, Object.prototype.toString.call(console), console.log.name);
console.warn("to stderr", 1);
console.error({ k: "v" });
console.log("after");
console.log();
// %d is Bun's (bun a7733435, src/jsc/ConsoleObject.rs 2462-2481): below 1e-6 or from 1e21 times or over 10 to one digit, floored; else an i64
console.log("%d %d %d %d %d %d %d %d %d", 1e21, 5e-7, 5e-324, -8.5e-12, 1.5e300, NaN, 2 ** 60, 1e20, -1e20);
