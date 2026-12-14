// JS11.4 (other): Bun.gc runs FinalizationRegistry's cleanup (the agent's Collect), and a registry nothing else references (a
// local of this CommonJS file's wrapper) is kept while it has live cells, as JSC keeps it.
let collected = 0;
const registry = new FinalizationRegistry(() => collected++);
const held = [];
(function () {
  for (let i = 0; i < 8; i++) {
    const o = { i, self: null };
    o.self = o;
    held.push(() => i); // closures that do not reach o
    registry.register(o);
  }
})();
let rounds = 0;
setImmediate(function check() {
  Bun.gc(true);
  if (collected >= 7) {
    console.log("collected enough, closures held:", held.length);
    return;
  }
  if (++rounds > 50) {
    console.log("stuck", collected);
    process.exit(1);
  }
  setImmediate(check);
});
