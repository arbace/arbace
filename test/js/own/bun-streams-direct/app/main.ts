// The streams of doc/js/SPEC.md §17.2's JS11.4d, each against what Bun's documentation and tests state
// (docs/runtime/streams.mdx, "Direct ReadableStream"): the direct stream's backpressure to a reader (write() parks at the
// high water mark, every parked write and flush(true) share one promise that resolves with the bytes written since it
// armed, cancel resolves it with false), write()'s chunk check, the source's methods read once and cancel not after the
// end; a tee chain thousands deep closing and canceling without recursing; Response's and Request's textStream(); a
// Request of one object with a body; an object-mode write given no encoding.
import { Writable } from "node:stream";

const codeOf = (f: () => unknown) => {
  try {
    f();
    return "no error";
  } catch (e: any) {
    return e.code;
  }
};

// backpressure: a high water mark of 16 bytes
{
  const events: any[] = [];
  const { promise: parked, resolve: park } = Promise.withResolvers<void>();
  const rs = new ReadableStream(
    {
      type: "direct",
      async pull(c: any) {
        events.push(await c.write(new Uint8Array(16)));
        events.push(typeof c.write(new Uint8Array(8)));
        const w = c.write(new Uint8Array(8));
        const w2 = c.write(new Uint8Array(0));
        const f = c.flush(true);
        events.push(w instanceof Promise, w === w2, f === w);
        park();
        events.push(await f);
        c.end();
      },
    } as any,
    { highWaterMark: 16 },
  );
  const reader = rs.getReader();
  const a = await reader.read();
  await parked;
  const b = await reader.read();
  const c = await reader.read();
  console.log("parked:", JSON.stringify(events), a.value!.byteLength, b.value!.byteLength, c.done);
}

// cancel wakes a parked write with false; a write after it is 0
{
  const out: any[] = [];
  const { promise: parked, resolve: park } = Promise.withResolvers<void>();
  const { promise: over, resolve: done } = Promise.withResolvers<void>();
  const rs = new ReadableStream({
    type: "direct",
    async pull(c: any) {
      out.push(await c.write(new Uint8Array(64 * 1024)));
      const second = c.write(new Uint8Array(64 * 1024));
      park();
      out.push(await second);
      out.push(c.write(new Uint8Array(8)));
      done();
    },
  } as any);
  const reader = rs.getReader();
  await reader.read();
  await parked;
  await reader.cancel();
  await over;
  console.log("cancel:", JSON.stringify(out));
}

// write()'s chunk check, and a read calls pull at once
{
  const codes: any[] = [];
  let pulled = 0;
  const rs = new ReadableStream({
    type: "direct",
    pull(c: any) {
      pulled++;
      for (const x of [null, undefined, 1, {}]) codes.push(codeOf(() => c.write(x)));
      c.write("héllo");
      c.write(new Uint16Array([0x2c20]));
      c.end();
    },
  } as any);
  const r = rs.getReader().read();
  const at = pulled;
  const { value } = await r;
  console.log("check:", at, codes.join(" "), JSON.stringify(new TextDecoder().decode(value)));
}

// the source's methods read once; cancel after end() does not reach cancel
{
  const reads: string[] = [];
  const events: string[] = [];
  let ctl: any;
  const src: any = {
    type: "direct",
    get pull() {
      reads.push("pull");
      return (c: any) => {
        ctl = c;
        c.write("a");
      };
    },
    get cancel() {
      reads.push("cancel");
      return (r: any) => events.push("cancel " + r);
    },
    get close() {
      reads.push("close");
      return () => events.push("close");
    },
  };
  const reader = new ReadableStream(src).getReader();
  await reader.read();
  ctl.write("b");
  ctl.end();
  await reader.cancel("late");
  console.log("once:", reads.toSorted().join(" "), events.join(" "));
}

// a tee chain 3,000 deep: closed from its source, canceled from its end
{
  let controller: any;
  let stream = new ReadableStream({ start(c) { controller = c; } });
  const ends: ReadableStream[] = [];
  for (let i = 0; i < 3000; i++) {
    const [a, b] = stream.tee();
    if (i % 1000 === 0) ends.push(b);
    stream = a;
  }
  ends.push(stream);
  const reads = ends.map(e => e.getReader().read().then(r => r.done, (e: any) => e.name));
  await new Promise(r => setImmediate(r));
  controller.close();
  console.log("tee close:", (await Promise.all(reads)).join(" "));
  let reason: any;
  let s2 = new ReadableStream({ cancel(r) { reason = r; } });
  for (let i = 0; i < 3000; i++) {
    const [a, b] = s2.tee();
    b.cancel("b");
    s2 = a;
  }
  await s2.cancel("a");
  let nesting = 0;
  for (; Array.isArray(reason); reason = reason[0]) nesting++;
  console.log("tee cancel:", nesting, reason);
}

// textStream(): a leading BOM dropped, a split sequence joined, the body used and its stream locked
{
  const input = new ReadableStream({
    start(c) {
      c.enqueue(new Uint8Array([0xef, 0xbb, 0xbf, 0x68, 0xf0, 0x9f]));
      c.enqueue(new Uint8Array([0xab, 0xa0, 0xff]));
      c.close();
    },
  });
  const r: any = new Response(input);
  const ts = r.textStream();
  const used = r.bodyUsed;
  const locked = input.locked;
  const parts: string[] = [];
  for await (const p of ts) parts.push(p);
  let again = "no error";
  try {
    r.textStream();
  } catch (e: any) {
    again = e.name;
  }
  const req: any = new Request("http://example.com/", { method: "POST", body: "abc" });
  const parts2: string[] = [];
  for await (const p of req.textStream()) parts2.push(p);
  console.log("textStream:", JSON.stringify(parts.join("")), used, locked, input.locked, again, parts2.join(""));
}

// a Request of one object takes its body; an object-mode write given no encoding passes none
{
  const req = new Request({ url: "https://example.com/", body: "one object" } as any);
  let enc: any = "unset";
  const w = new Writable({
    objectMode: true,
    write(_chunk, encoding, cb) {
      enc = encoding;
      cb();
    },
  });
  w.end(new Uint8Array([1]));
  console.log("request:", await req.text(), "object mode encoding:", enc);
}
