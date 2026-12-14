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

// HTML: BroadcastChannel in one process (every other open channel of the name receives a structured clone, in creation
// order, asynchronously; the sender and closed channels do not), MessageEvent
const a = new BroadcastChannel("news"), b = new BroadcastChannel("news"), c = new BroadcastChannel("news"), other = new BroadcastChannel("sports");
const got = [];
const msg = { n: 1, list: [1, 2], when: new Date(0), map: new Map([["k", "v"]]) };
a.onmessage = () => got.push("a (the sender)");
b.onmessage = (e) => {
  got.push("b");
  eq("message event", [e instanceof MessageEvent, e.type, e.data.n, e.data.list, e.data.when.getTime(), e.data.map.get("k"), e.data !== msg, e.target === b], [true, "message", 1, [1, 2], 0, "v", true, true]);
  e.data.list.push(3);
};
c.addEventListener("message", (e) => {
  got.push("c");
  eq("each its own copy", e.data.list, [1, 2]);
});
other.onmessage = () => got.push("other name");
a.postMessage(msg);
eq("asynchronous", got, []);
const closed = new BroadcastChannel("news");
closed.onmessage = () => got.push("closed");
closed.close();
throws("post on closed", () => closed.postMessage(1), "InvalidStateError");
throws("uncloneable", () => a.postMessage(() => 1), "DataCloneError");
eq("name", [a.name, new BroadcastChannel(42).name], ["news", "42"]);
const me = new MessageEvent("message", { data: { x: 1 }, origin: "o", lastEventId: "7" });
eq("MessageEvent init", [me.data.x, me.origin, me.lastEventId, me.source, me.ports.length], [1, "o", "7", null, 0]);
const late = new BroadcastChannel("late");
const lateRecv = new BroadcastChannel("late");
lateRecv.onmessage = () => got.push("closed after post");
late.postMessage("x");
lateRecv.close();
setTimeout(() => {
  eq("receivers in creation order", got, ["b", "c"]);
  for (const ch of [a, b, c, other, late]) ch.close();
}, 5);
