// Error stacks and Bun's error printer (JS11.4 errstack): error.stack in JSC's words, Error.captureStackTrace and
// Error.stackTraceLimit, an async function's awaiting frames, and Bun.inspect's error text (the source excerpt and its caret,
// "error: MESSAGE", the own properties, the code, the cause, [Circular], an AggregateError's members); reportError last.
function outer() { const e = inner(); return e; } // not a tail call (JSC's strict code has proper tail calls)
function inner() { return new Error("deep"); }
console.log(outer().stack);

class Custom extends Error {}
function make() { return new Custom("sub"); }
console.log(make().stack);

const named = function () { return new Error("renamed").stack; };
Object.defineProperty(named, "name", { value: "shown" });
console.log(named());

function capture() {
  const o = {};
  Error.captureStackTrace(o, capture);
  return o.stack;
}
function viaCapture() { const s = capture(); return s; }
console.log(viaCapture());

Error.stackTraceLimit = 1;
console.log(outer().stack);
Error.stackTraceLimit = 10;

try { null.x; } catch (e) { console.log(e.stack); }

const e1 = new Error("first");
const e2 = new Error("second", { cause: e1 });
e2.code = "ENOENT";
e2.path = "/app/nowhere";
console.log(Bun.inspect(e2));

const cyc = new Error("cyc");
cyc.self = cyc;
console.log(Bun.inspect(cyc));

const coded = new Error("EPERM: not allowed");
coded.code = "EPERM";
console.log(Bun.inspect(coded));

console.log(Bun.inspect(new AggregateError([new Error("one"), new TypeError("two")], "both")));

async function a1() { return await a2(); }
async function a2() { await 1; return new Error("after await"); }
a1().then((e) => {
  console.log(e.stack);
  reportError(new RangeError("reported"));
  console.log("after reportError");
});
