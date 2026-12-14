// JS11.4 BLOB: a Blob nothing references is collected while a stream made from it is still unread, as Bun's stream holds the
// Blob's store and not the Blob (Bun's blob.test.ts, "consuming a slice's stream after the Blobs were collected"): each
// source's Blobs fire their FinalizationRegistry callbacks after Bun.gc, and the stream still yields the slice's bytes.
const parts = ["xx", '"abc"', "héllo wörld ✓"];
let keep: Blob[] | null = null; // a control keeps the Blobs here: then they are never collected

async function afterCollected(make: (track: (b: Blob) => Blob) => ReadableStream): Promise<[ReadableStream, number] | null> {
  let tracked = 0;
  let collected = 0;
  const registry = new FinalizationRegistry(() => collected++);
  const stream = make(b => {
    tracked++;
    registry.register(b, undefined);
    if (keep !== null) keep.push(b);
    return b;
  });
  let rounds = 0;
  while (collected < tracked) {
    if (++rounds > 200) return null;
    Bun.gc(true);
    await Bun.sleep(0);
  }
  return [stream, tracked];
}

const sources: [string, (track: (b: Blob) => Blob) => ReadableStream][] = [
  ["slice.stream()", t => t(t(new Blob(parts)).slice(2, 7)).stream()],
  ["new Response(slice).body", t => new Response(t(t(new Blob(parts)).slice(2, 7))).body!],
  ["new Blob([slice]).stream()", t => t(new Blob([t(t(new Blob(parts)).slice(2, 7))])).stream()],
  ["typed Blob's stream", t => t(new Blob(parts, { type: "application/json" })).stream()],
];

for (const [name, make] of sources) {
  const r = await afterCollected(make);
  if (r === null) {
    console.log(name + ": the Blobs were never collected");
    continue;
  }
  const [stream, n] = r;
  console.log(name + ": " + n + " Blobs collected, the stream reads " + JSON.stringify(await Bun.readableStreamToText(stream)));
}

// a body over a collected Blob's stream keeps the Blob's type (what the stream keeps of it)
{
  const r = await afterCollected(t => t(new Blob(["{}"], { type: "application/json" })).stream());
  if (r === null) console.log("a body over it: the Blob was never collected");
  else {
    const blob = await new Response(r[0]).blob();
    console.log("a body over it: type " + JSON.stringify(blob.type) + ", " + JSON.stringify(await blob.text()));
  }
}
