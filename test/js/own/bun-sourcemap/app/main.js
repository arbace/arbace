// @bun
function thrower() { throw new Error("mapped"); }
const out = {};
try { thrower(); } catch (e) { out.inspect = Bun.inspect(e); }
try { thrower(); } catch (e) { out.stack = e.stack; }
const { f } = await import("./inline.js");
const at = s => s.split("\n").map(l => l.trim()).filter(l => l.startsWith("at ")).join(" | ");
console.log(at(out.stack));
console.log(at(out.inspect));
console.log(at(f().stack));
thrower();
//# sourceMappingURL=main.js.map
