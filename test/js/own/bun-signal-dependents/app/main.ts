// JS11.4 STALL (js/web/request/request-clone-leak.test.ts, request-method-getter.test.ts): a dependent AbortSignal (AbortSignal.any's,
// and so every Request's signal, made from its input's or init's) is held by its sources only while something observes it, the DOM
// standard's garbage collection of signals ("A non-aborted dependent AbortSignal object must not be garbage collected while its
// source signal list is non-empty and it has registered event listeners for its abort event or its abort algorithms is
// non-empty"); before, every dependent stayed in its source's list until the source aborted: a Request built a million times from
// one Request held a million signals.
// - dropped dependents of one source, and Requests made from one Request and their clones, are collected;
// - a dependent with an abort listener is kept by its source and aborted with it (its listener runs) even when nothing else holds it;
// - a dependent nothing observes still reads its sources' aborts: aborted, and the reason of the source aborted first;
// - a dependent whose listener is removed is let go by its source again.
// Each count is of FinalizationRegistry callbacks over N dropped objects; "released" means at least 90% of them.
const N = 2000;
const counts: Record<string, number> = { any: 0, requests: 0, clones: 0, unobserved: 0 };
const registry = new FinalizationRegistry((kind: string) => { counts[kind]++; });
const source = new AbortController();

(function dropped() {
  for (let i = 0; i < N; i++) registry.register(AbortSignal.any([source.signal]), "any");
})();

const base = new Request("http://example.test/", { method: "POST", body: "ahoy" });
(function requests() {
  for (let i = 0; i < N; i++) {
    registry.register(new Request(base).signal, "requests");
    registry.register(base.clone().signal, "clones");
  }
})();

// observed, then let go: the listener removed
(function unobserved() {
  for (let i = 0; i < N; i++) {
    const s = AbortSignal.any([source.signal]);
    const f = () => {};
    s.addEventListener("abort", f);
    s.removeEventListener("abort", f);
    registry.register(s, "unobserved");
  }
})();

// observed and otherwise unreachable: its source keeps it
let heard = 0;
(function observed() {
  for (let i = 0; i < 10; i++) AbortSignal.any([source.signal]).addEventListener("abort", e => { heard++; });
})();

for (let k = 0; k < 6; k++) {
  Bun.gc(true);
  await new Promise(r => setTimeout(r, 10));
}
const released = (n: number) => (n >= N * 0.9 ? "released" : "held " + (N - n));
console.log("dropped dependents of one source:", released(counts.any));
console.log("signals of requests made from one request:", released(counts.requests));
console.log("signals of clones of one request:", released(counts.clones));
console.log("dependents whose listener was removed:", released(counts.unobserved));

// a dependent read after its sources aborted, nothing observing it: the reason of the first source aborted
const a = new AbortController(), b = new AbortController();
const both = AbortSignal.any([a.signal, b.signal]);
const late = AbortSignal.any([both]);
console.log("before the aborts:", both.aborted, late.aborted);
b.abort("b first");
a.abort("a second");
console.log("unobserved dependent:", both.aborted, both.reason, "| its own dependent:", late.aborted, late.reason);
try { late.throwIfAborted(); } catch (e) { console.log("throwIfAborted:", e); }

// a request's signal follows its input's
const ctl = new AbortController();
const r1 = new Request("http://example.test/", { signal: ctl.signal });
const r2 = new Request(r1);
const r3 = r2.clone();
ctl.abort("gone");
console.log("request signals:", r1.signal.aborted, r2.signal.aborted, r3.signal.aborted, r3.signal.reason);

source.abort("source aborted");
console.log("observed dependents heard the abort:", heard);
