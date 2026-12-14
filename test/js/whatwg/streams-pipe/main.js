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

// Streams: WritableStream (writer, backpressure, close, abort, the controller's signal), TransformStream, pipeTo and
// pipeThrough (close, error and abort propagation, preventClose, the signal)
(async () => {
  const written = [];
  let closed = false;
  const ws = new WritableStream({ write(ch) { written.push(ch); }, close() { closed = true; } }, { highWaterMark: 2 });
  const w = ws.getWriter();
  eq("desiredSize", w.desiredSize, 2);
  w.write("a");
  eq("backpressure", w.desiredSize, 1);
  await w.write("b");
  await w.close();
  eq("written and closed", [written, closed], [["a", "b"], true]);
  await rejects("write after close", w.write("c"), "TypeError");

  let abortReason, signalAborted;
  const aw = new WritableStream({ start(c) { c.signal.addEventListener("abort", () => (signalAborted = c.signal.reason)); }, abort(r) { abortReason = r; } });
  await aw.abort("stop");
  eq("abort", [abortReason, signalAborted], ["stop", "stop"]);
  const ew = new WritableStream({ write() { throw new SyntaxError("no"); } });
  const ewr = ew.getWriter();
  await rejects("write error", ewr.write(1), "SyntaxError");
  await rejects("errored closed", ewr.closed, "SyntaxError");

  const upper = new TransformStream({ transform(ch, c) { c.enqueue(ch.toUpperCase()); }, flush(c) { c.enqueue("!"); } });
  const out = [];
  await ReadableStream.from(["a", "b"]).pipeThrough(upper).pipeTo(new WritableStream({ write(ch) { out.push(ch); } }));
  eq("pipeThrough with flush", out, ["A", "B", "!"]);
  const id = new TransformStream();
  const idw = id.writable.getWriter();
  idw.write(1);
  idw.close();
  eq("identity transform", (await id.readable.getReader().read()).value, 1);

  let sinkAbort;
  await rejects("source error propagates", new ReadableStream({ start(c) { c.error(new URIError("src")); } }).pipeTo(new WritableStream({ abort(r) { sinkAbort = r.name; } })), "URIError");
  eq("destination aborted", sinkAbort, "URIError");
  let srcCancel;
  await rejects("destination error propagates", new ReadableStream({ pull(c) { c.enqueue(1); }, cancel(r) { srcCancel = r.name; } }).pipeTo(new WritableStream({ write() { throw new EvalError("dst"); } })), "EvalError");
  eq("source canceled", srcCancel, "EvalError");
  let kept = true;
  await ReadableStream.from([1]).pipeTo(new WritableStream({ close() { kept = false; } }), { preventClose: true });
  eq("preventClose", kept, true);
  const ac = new AbortController();
  const p = new ReadableStream({ pull() {} }).pipeTo(new WritableStream(), { signal: ac.signal });
  ac.abort();
  await rejects("signal", p, "AbortError");
  const locked = new ReadableStream();
  locked.getReader();
  await rejects("locked source", locked.pipeTo(new WritableStream()), "TypeError");
  const terminated = new TransformStream({ start(c) { c.terminate(); } });
  eq("terminate", (await terminated.readable.getReader().read()).done, true);
})();
