// JS11.4 G2 (js/web/timers/timer-gc-roots.test.ts): what a timer holds is released with it.
// - cleared timers: a cleared setTimeout's handle and callback are collectable once dropped (the host's timer list kept the
//   dead timers in its compacted array's tail: each held its callback, its handle and what they reach, as long as appends
//   did not overwrite them);
// - dropped AbortSignal.timeout signals with no listener are collected, their timers cleared with them;
// - AbortSignal.any([timeout, controller.signal]).abort(): the dependent aborted, the timeout's signal is observed by nothing
//   and is released with its timer (Bun's AbortSignal.timeout: the timer goes with the wrapper).
// Each count is of FinalizationRegistry callbacks over N dropped objects; "released" means at least 90% of them.
const N = 2000;
const counts: Record<string, number> = { handles: 0, callbacks: 0, dropped: 0, any: 0 };
const registry = new FinalizationRegistry((kind: string) => { counts[kind]++; });
const kept: any[] = [];

(function dropped() {
  for (let i = 0; i < N; i++) registry.register(AbortSignal.timeout(600000), "dropped");
})();

(function anyAborted() {
  for (let i = 0; i < N; i++) {
    const c = new AbortController();
    const t = AbortSignal.timeout(600000);
    registry.register(t, "any");
    const s = AbortSignal.any([t, c.signal]);
    s.addEventListener("abort", () => {});
    c.abort();
  }
})();

// last, so that no timer made after them overwrites the host's list where the dead ones were
(function cleared() {
  for (let i = 0; i < N; i++) {
    const fn = () => i;
    const h = setTimeout(fn, 600000);
    registry.register(h, "handles");
    registry.register(fn, "callbacks");
    clearTimeout(h);
  }
})();

for (let k = 0; k < 6; k++) {
  Bun.gc(true);
  await new Promise(r => setTimeout(r, 10));
}
const released = (n: number) => (n >= N * 0.9 ? "released" : "held " + (N - n));
console.log("cleared timers' handles:", released(counts.handles));
console.log("cleared timers' callbacks:", released(counts.callbacks));
console.log("dropped timeout signals:", released(counts.dropped));
console.log("timeouts of aborted AbortSignal.any:", released(counts.any));
// a timeout signal something still observes keeps its timer and fires
const live = AbortSignal.timeout(20);
live.addEventListener("abort", () => console.log("observed timeout fired:", live.reason.name, kept.length));
setTimeout(() => {}, 200); // AbortSignal.timeout does not keep the loop alive (Bun's); a referenced timer does
