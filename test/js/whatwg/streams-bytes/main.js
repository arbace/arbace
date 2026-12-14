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

// Streams: byte streams, BYOB readers and requests (respond, respondWithNewView, min), autoAllocateChunkSize
(async () => {
  let n = 0;
  const rs = new ReadableStream({
    type: "bytes",
    pull(c) {
      const req = c.byobRequest;
      if (n === 3) {
        c.close();
        if (req) req.respond(0);
        return;
      }
      n++;
      if (req) {
        req.view[0] = n;
        req.view[1] = n * 10;
        req.respond(2);
      } else {
        c.enqueue(new Uint8Array([n]));
      }
    },
  });
  const r = rs.getReader({ mode: "byob" });
  const first = await r.read(new Uint8Array(8));
  eq("byob read", [first.done, first.value.length, [...first.value]], [false, 2, [1, 10]]);
  eq("byob buffer transferred", first.value.buffer.byteLength, 8);
  const second = await r.read(new Uint16Array(2));
  eq("byob element size", [second.value.constructor.name, second.value.length], ["Uint16Array", 1]);
  const third = await r.read(new Uint8Array(4));
  eq("third", [...third.value], [3, 30]);
  const end = await r.read(new Uint8Array(4));
  eq("byob end", [end.done, end.value.length], [true, 0]);

  const auto = new ReadableStream({
    type: "bytes",
    autoAllocateChunkSize: 16,
    pull(c) {
      const v = c.byobRequest.view;
      eq("auto view", v.byteLength, 16);
      v.set([5, 6, 7]);
      c.byobRequest.respond(3);
      c.close();
    },
  });
  const ar = auto.getReader();
  const ad = await ar.read();
  eq("auto read", [...ad.value], [5, 6, 7]);

  const enq = new ReadableStream({ type: "bytes", start(c) { c.enqueue(new Uint8Array([1, 2, 3, 4])); c.close(); } });
  const er = enq.getReader({ mode: "byob" });
  const part = await er.read(new Uint8Array(3));
  const rest = await er.read(new Uint8Array(3));
  eq("from the queue", [[...part.value], [...rest.value]], [[1, 2, 3], [4]]);

  const minS = new ReadableStream({ type: "bytes", start(c) { c.enqueue(new Uint8Array([1])); setTimeout(() => { c.enqueue(new Uint8Array([2, 3])); }, 5); } });
  const mr = minS.getReader({ mode: "byob" });
  const m = await mr.read(new Uint8Array(4), { min: 3 });
  eq("min", [...m.value], [1, 2, 3]);

  const nv = new ReadableStream({
    type: "bytes",
    pull(c) {
      const v = c.byobRequest.view;
      const w = new Uint8Array(v.buffer, v.byteOffset, 2);
      w.set([9, 8]);
      c.byobRequest.respondWithNewView(w);
    },
  });
  const nr = await nv.getReader({ mode: "byob" }).read(new Uint8Array(4));
  eq("respondWithNewView", [...nr.value], [9, 8]);

  throws("byob on a default stream", () => new ReadableStream().getReader({ mode: "byob" }), "TypeError");
  throws("byob mode", () => new ReadableStream({ type: "bytes" }).getReader({ mode: "nope" }), "TypeError");
  await rejects("zero-length view", new ReadableStream({ type: "bytes" }).getReader({ mode: "byob" }).read(new Uint8Array(0)), "TypeError");

  const [t1, t2] = new ReadableStream({ type: "bytes", start(c) { c.enqueue(new Uint8Array([4, 2])); c.close(); } }).tee();
  const a = await t1.getReader().read(), b = await t2.getReader({ mode: "byob" }).read(new Uint8Array(4));
  eq("byte tee", [[...a.value], [...b.value]], [[4, 2], [4, 2]]);
})();
