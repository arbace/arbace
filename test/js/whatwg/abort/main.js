// Arbace's own case of the WHATWG classes (doc/js/SPEC.md §17.2's JS10.6): each check prints "ok NAME" when the value is the
// standard's, else "FAIL NAME: got ... want ..."; want.out is every line ok.
const eq = (name, got, want) => {
  const g = JSON.stringify(got), w = JSON.stringify(want);
  console.log(g === w ? "ok " + name : "FAIL " + name + ": got " + g + " want " + w);
};
const throws = (name, f, want) => {
  try { f(); console.log("FAIL " + name + ": no exception"); } catch (e) { eq(name, e.name, want); }
};
const rejects = async (name, p, want) => {
  try { await p; console.log("FAIL " + name + ": no rejection"); } catch (e) { eq(name, e.name, want); }
};

// DOM: AbortController and AbortSignal (abort, timeout, any), the abort event, signal-removed listeners
const c = new AbortController();
const order = [];
c.signal.addEventListener("abort", () => order.push("listener"));
c.signal.onabort = (e) => order.push("onabort:" + e.type);
eq("not aborted", [c.signal.aborted, c.signal.reason], [false, undefined]);
c.abort();
eq("aborted", [c.signal.aborted, c.signal.reason.name, c.signal.reason.message], [true, "AbortError", "The operation was aborted."]);
eq("abort event once", (c.abort(), order), ["listener", "onabort:abort"]);
throws("throwIfAborted", () => c.signal.throwIfAborted(), "AbortError");
const c2 = new AbortController();
c2.abort("why");
eq("reason kept", c2.signal.reason, "why");
eq("AbortSignal.abort", [AbortSignal.abort().aborted, AbortSignal.abort(5).reason], [true, 5]);
throws("no constructor", () => new AbortSignal(), "TypeError");
const a = new AbortController(), b = new AbortController();
const any = AbortSignal.any([a.signal, b.signal]);
let anyFired = 0;
any.addEventListener("abort", () => anyFired++);
b.abort("b first");
a.abort("a later");
eq("any", [any.aborted, any.reason, anyFired], [true, "b first", 1]);
eq("any of aborted", AbortSignal.any([AbortSignal.abort("x")]).reason, "x");
const nested = new AbortController();
const dep = AbortSignal.any([AbortSignal.any([nested.signal])]);
nested.abort("deep");
eq("any of any", dep.reason, "deep");
const t = new EventTarget();
const lc = new AbortController();
let calls = 0;
t.addEventListener("e", () => calls++, { signal: lc.signal });
t.dispatchEvent(new Event("e"));
lc.abort();
t.dispatchEvent(new Event("e"));
eq("listener removed by its signal", calls, 1);
const ts = AbortSignal.timeout(20);
const started = Date.now();
ts.onabort = () => {
  eq("timeout", [ts.aborted, ts.reason.name, ts.reason.code], [true, "TimeoutError", 23]);
};
eq("timeout pending", ts.aborted, false);
throws("timeout range", () => AbortSignal.timeout(-1), "TypeError");
