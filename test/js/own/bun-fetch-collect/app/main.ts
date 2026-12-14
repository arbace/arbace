// Bun's fetch client: a fetched Response nothing references any more is collectable while its body is still arriving, its
// body's source holding the stream, never the Response (JS11.4 QD; Bun's bun-write.test.js "writes as the body arrives, and a
// collected Response does not stop it"): the body untouched, its stream held, or read by a reader; a plain Response over a
// ReadableStream beside it. The body then still arrives whole through the stream kept.
import net from "node:net";

let release: () => void = () => {};
const gate = new Promise<void>(r => (release = r));
using server = Bun.serve({
  port: 0,
  fetch() {
    const body = new ReadableStream({
      async start(c) {
        c.enqueue(new TextEncoder().encode("first;"));
        await gate;
        c.enqueue(new TextEncoder().encode("second"));
        c.close();
      },
    });
    return new Response(body);
  },
});

async function collected(make: () => Promise<WeakRef<object>>) {
  const ref = await make();
  for (let i = 0; i < 5; i++) {
    Bun.gc(true);
    await new Promise(r => setTimeout(r, 10));
  }
  return ref.deref() === undefined;
}

let kept: ReadableStream | undefined;
let reader: ReadableStreamDefaultReader | undefined;
console.log("plain Response collected:", await collected(async () => new WeakRef(new Response(new ReadableStream({ start() {} })))));
console.log("fetched, body untouched, collected:", await collected(async () => new WeakRef(await fetch(server.url))));
console.log("fetched, stream held, collected:", await collected(async () => {
  const res = await fetch(server.url);
  kept = res.body!;
  return new WeakRef(res);
}));
console.log("fetched, read by a reader, collected:", await collected(async () => {
  const res = await fetch(server.url);
  reader = res.body!.getReader();
  const first = await reader.read();
  console.log("first chunk:", new TextDecoder().decode(first.value));
  return new WeakRef(res);
}));
release();
let rest = "";
for (;;) {
  const { done, value } = await reader!.read();
  if (done) break;
  rest += new TextDecoder().decode(value);
}
console.log("the reader's rest:", rest);
console.log("the held stream:", await new Response(kept).text());
