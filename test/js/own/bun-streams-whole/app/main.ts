// Bun.readableStreamTo* over a direct stream (docs/runtime/streams.mdx, "Direct ReadableStream"): the whole body is taken by one
// pull(), and the stream ends when the promise it returns resolves, with no close(); a reader calls pull() again for each read.
// Each pull() closes the stream by itself at its sixth call, so a consumer that pulls for ever ends with the wrong bytes.
const tick = () => new Promise<void>(r => setImmediate(r));
let pulls = 0;
let closes = 0;
const make = () => {
  pulls = 0;
  return new ReadableStream({
    type: "direct",
    async pull(c: any) {
      pulls++;
      c.write('{"a":');
      await tick();
      c.write(new TextEncoder().encode("1"));
      c.write("}");
      if (pulls > 5) c.close();
    },
    close() {
      closes++;
    },
  } as any);
};
const text = (v: any) => new TextDecoder().decode(v);

console.log("text", await Bun.readableStreamToText(make()), pulls);
console.log("bytes", text(await Bun.readableStreamToBytes(make())), pulls);
console.log("arrayBuffer", text(await Bun.readableStreamToArrayBuffer(make())), pulls);
console.log("json", JSON.stringify(await Bun.readableStreamToJSON(make())), pulls);
console.log("blob", await (await Bun.readableStreamToBlob(make())).text(), pulls);
console.log("array", (await Bun.readableStreamToArray(make())).map((c: any) => (typeof c === "string" ? c : text(c))).join(""), pulls);
console.log("closes", closes);

// a pull() that throws, or whose promise rejects, rejects the consumer
for (const pull of [() => { throw new Error("thrown"); }, async () => { await tick(); throw new Error("rejected"); }]) {
  console.log(await Bun.readableStreamToText(new ReadableStream({ type: "direct", pull } as any)).catch((e: any) => e.message));
}

// the stream ends as if pull() had called close() last: the source's close() hook runs once, and what it throws is the pull's error
console.log("body", await new Response(make()).text(), pulls, closes);
console.log(await Bun.readableStreamToText(new ReadableStream({ type: "direct", async pull(c: any) { c.write("x"); }, close() { throw new Error("hook"); } } as any)).catch((e: any) => e.message));

// a pull() that returns no promise keeps the stream open until close()
let held: any;
const open = Bun.readableStreamToText(new ReadableStream({ type: "direct", pull(c: any) { held = c; c.write("he"); } } as any));
let settled = false;
open.then(() => (settled = true));
await tick();
console.log("open", settled);
held.write("ld");
held.close();
console.log("closed", await open);

// a locked stream is refused before its pull() runs
const locked = make();
locked.getReader();
console.log("locked", await Bun.readableStreamToText(locked).then(() => "taken", (e: any) => e.name), pulls);

// a reader pulls again after each pull() resolves
const rs = make();
let n = 0;
for await (const _ of rs as any) if (++n === 3) break;
console.log("reader", pulls >= 2);
