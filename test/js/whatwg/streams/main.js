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

// Streams: a ReadableStream's start before its pull (the standard: pull is called only once start's promise settled),
// the queue and its desired size, readers, cancel, errors, tee, async iteration, ReadableStream.from
(async () => {
  const log = [];
  let ctl;
  const rs = new ReadableStream({
    start(c) {
      ctl = c;
      log.push("start");
      return new Promise((r) => setTimeout(r, 10)).then(() => log.push("start settled"));
    },
    pull(c) {
      log.push("pull");
      c.enqueue(log.filter((x) => x === "pull").length);
      if (log.filter((x) => x === "pull").length === 3) c.close();
    },
  }, { highWaterMark: 2 });
  eq("desiredSize at start", ctl.desiredSize, 2);
  await new Promise((r) => setTimeout(r, 30));
  eq("pull after start settled", log.slice(0, 3), ["start", "start settled", "pull"]);
  const reader = rs.getReader();
  eq("locked", rs.locked, true);
  throws("second reader", () => rs.getReader(), "TypeError");
  const got = [];
  for (;;) {
    const { value, done } = await reader.read();
    if (done) break;
    got.push(value);
  }
  eq("chunks", got, [1, 2, 3]);
  await reader.closed;
  reader.releaseLock();
  eq("released", rs.locked, false);

  let canceledWith;
  const cs = new ReadableStream({ cancel(r) { canceledWith = r; } });
  await cs.cancel("enough");
  eq("cancel reason", canceledWith, "enough");
  const es = new ReadableStream({ start(c) { c.error(new RangeError("bad")); } });
  await rejects("errored read", es.getReader().read(), "RangeError");

  const sizes = new ReadableStream({ start(c) { c.enqueue("abc"); eq("size strategy", c.desiredSize, 7); } }, { highWaterMark: 10, size: (ch) => ch.length });

  const [a, b] = new ReadableStream({ start(c) { c.enqueue(1); c.enqueue(2); c.close(); } }).tee();
  const ra = [], rb = [];
  for await (const v of a) ra.push(v);
  for await (const v of b) rb.push(v);
  eq("tee", [ra, rb], [[1, 2], [1, 2]]);

  const it = [];
  for await (const v of ReadableStream.from((function* () { yield "x"; yield "y"; })())) it.push(v);
  eq("from iterable", it, ["x", "y"]);
  const ai = [];
  for await (const v of ReadableStream.from((async function* () { yield 1; yield 2; })())) ai.push(v);
  eq("from async iterable", ai, [1, 2]);

  let cancelled = false;
  const early = new ReadableStream({ pull(c) { c.enqueue(0); }, cancel() { cancelled = true; } });
  for await (const v of early) break;
  eq("break cancels", [cancelled, early.locked], [true, false]);
  const kept = new ReadableStream({ start(c) { c.enqueue(1); c.enqueue(2); c.close(); } });
  for await (const v of kept.values({ preventCancel: true })) break;
  eq("preventCancel", (await kept.getReader().read()).value, 2);

  const q = new CountQueuingStrategy({ highWaterMark: 4 });
  const bq = new ByteLengthQueuingStrategy({ highWaterMark: 16 });
  eq("strategies", [q.highWaterMark, q.size("anything"), bq.highWaterMark, bq.size(new Uint8Array(5))], [4, 1, 16, 5]);
  throws("strategy needs highWaterMark", () => new CountQueuingStrategy({}), "TypeError");
  throws("negative highWaterMark", () => new ReadableStream({}, { highWaterMark: -1 }), "RangeError");
  throws("bad type", () => new ReadableStream({ type: "nope" }), "TypeError");
  eq("toStringTag", Object.prototype.toString.call(rs), "[object ReadableStream]");
})();
