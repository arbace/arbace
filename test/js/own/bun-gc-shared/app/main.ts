// Bun.gc's collections are done once for all the calls of a turn of the loop (doc/js/SPEC.md, "a collection shared"), and always before
// the program can see whether they were: at a WeakRef's deref, at a figure of the memory, before a timer set after the call, before
// the loop waits and before it ends.
const held: { o?: object } = {};
const drop = () => { held.o = undefined; };
const weakly = () => { held.o = { a: new Array(1000).fill(1) }; return new WeakRef(held.o); };

// a look in the same turn (the WeakRef made in an earlier one, which no longer keeps its target)
const one = weakly();
await Bun.sleep(1);
drop();
Bun.gc(true);
console.log("deref after gc:", one.deref());

// what a registry hears after one Bun.sleep(0)
let heard = 0;
const reg = new FinalizationRegistry(() => { heard++; });
(() => { for (let i = 0; i < 100; i++) reg.register({ i }, i); })();
await Bun.sleep(0);
Bun.gc(true);
await Bun.sleep(0);
await Bun.sleep(0);
console.log("registry:", heard > 90);

// a figure of the memory in the same turn
const big: { b?: Uint8Array } = {};
(() => { big.b = new Uint8Array(64 << 20); big.b.fill(1); })();
const before = process.memoryUsage().rss;
await Bun.sleep(0);
big.b = undefined;
Bun.gc(true);
console.log("rss falls:", before - process.memoryUsage().rss > 32 << 20);

// many calls cost a collection, not one each
const t = performance.now();
let calls = 0;
while (calls < 5000 && performance.now() - t < 4000) { Bun.gc(true); calls++; }
console.log("5000 calls in a turn:", calls);

// the last turn's: done before the loop ends
(() => { reg.register({}, 0); })();
heard = 0;
await Bun.sleep(0);
setTimeout(() => { Bun.gc(); }, 1);
process.on("exit", () => console.log("before the end:", heard > 0));
