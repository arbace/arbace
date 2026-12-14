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

// DOM: EventTarget's listeners (once, capture order at the target, removal, handleEvent objects), Event's state, CustomEvent
const t = new EventTarget();
const seen = [];
t.addEventListener("x", () => seen.push("bubble"));
t.addEventListener("x", () => seen.push("capture"), { capture: true });
t.addEventListener("x", { handleEvent(e) { seen.push("object:" + e.type); } });
const once = () => seen.push("once");
t.addEventListener("x", once, { once: true });
t.addEventListener("x", once, { once: true });
t.dispatchEvent(new Event("x"));
t.dispatchEvent(new Event("x"));
eq("listener order", seen, ["capture", "bubble", "object:x", "once", "capture", "bubble", "object:x"]);
const e = new Event("y", { cancelable: true, bubbles: true });
let phase = -1, target = null, current = null;
t.addEventListener("y", (ev) => { phase = ev.eventPhase; target = ev.target; current = ev.currentTarget; ev.preventDefault(); });
eq("dispatch returns !canceled", t.dispatchEvent(e), false);
eq("phase at target", phase, Event.AT_TARGET);
eq("target", target === t && current === t, true);
eq("after dispatch", [e.eventPhase, e.currentTarget, e.defaultPrevented, e.isTrusted, e.bubbles], [0, null, true, false, true]);
const ne = new Event("z");
ne.preventDefault();
eq("not cancelable", ne.defaultPrevented, false);
let stopped = [];
t.addEventListener("s", (ev) => { stopped.push(1); ev.stopImmediatePropagation(); });
t.addEventListener("s", () => stopped.push(2));
t.dispatchEvent(new Event("s"));
eq("stopImmediatePropagation", stopped, [1]);
const ce = new CustomEvent("c", { detail: { n: 7 } });
eq("CustomEvent detail", [ce.detail.n, ce instanceof Event, new CustomEvent("d").detail], [7, true, null]);
throws("Event needs a type", () => new Event(), "TypeError");
let removed = 0;
const f = () => removed++;
t.addEventListener("r", f);
t.removeEventListener("r", f);
t.dispatchEvent(new Event("r"));
eq("removed", removed, 0);
class Sub extends EventTarget {}
const sub = new Sub();
let got = 0;
sub.addEventListener("k", () => got++);
sub.dispatchEvent(new Event("k"));
eq("subclass", got, 1);
const de = new DOMException("gone", "NotFoundError");
eq("DOMException", [de.name, de.message, de.code, de instanceof Error, Object.prototype.toString.call(de), DOMException.NOT_FOUND_ERR], ["NotFoundError", "gone", 8, true, "[object DOMException]", 8]);
eq("DOMException defaults", [new DOMException().name, new DOMException().message, new DOMException("m", "Custom").code], ["Error", "", 0]);
