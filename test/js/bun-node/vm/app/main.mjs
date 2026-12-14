// node:vm (doc/js/SPEC.md §17.2's JS10.13): a context is a realm of its own (its intrinsics not the caller's), the
// contextified object's properties its globals and the run's globals copied back, Script's runs, a syntax error at the
// Script's construction, a thrown error crossing back, runInThisContext in the caller's realm, compileFunction.
import vm from "node:vm";
const ctx = vm.createContext({ a: 2, out: [] });
console.log(vm.isContext(ctx), vm.isContext({}));
console.log(vm.runInContext("var b = a * 3; out.push(typeof require); b", ctx), ctx.b, ctx.out.join());
const NewArray = vm.runInNewContext("Array");
console.log(NewArray === Array, Array.isArray(vm.runInNewContext("[1, 2]")), vm.runInNewContext("[1, 2]") instanceof Array);
console.log(vm.runInNewContext("x + y", { x: 40, y: 2 }));
const s = new vm.Script("n = (typeof n === 'number' ? n : 0) + 1");
const c2 = vm.createContext({});
s.runInContext(c2); s.runInContext(c2);
console.log(c2.n, s.runInNewContext({ n: 10 }));
try { new vm.Script("let let = 1", { filename: "bad.js" }); } catch (e) { console.log("construct:", e.name); }
try { vm.runInNewContext("throw new RangeError('inside')"); } catch (e) { console.log("run:", e.name, e.message, e instanceof RangeError); }
globalThis.shared = 5;
console.log(vm.runInThisContext("shared + 1"), new vm.Script("typeof shared").runInNewContext());
const f = vm.compileFunction("return a + b", ["a", "b"]);
console.log(f(1, 2), typeof vm.Script.prototype.createCachedData);
