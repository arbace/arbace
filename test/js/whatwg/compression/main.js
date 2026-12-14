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

// Compression: CompressionStream and DecompressionStream over gzip, deflate and deflate-raw, round trips, chunking,
// corrupt input, trailing data, and an unknown format
const collect = async (rs) => {
  const parts = [];
  for await (const ch of rs) parts.push(...ch);
  return new Uint8Array(parts);
};
const text = "the quick brown fox ".repeat(50);
(async () => {
  for (const f of ["gzip", "deflate", "deflate-raw"]) {
    const z = await collect(new Blob([text]).stream().pipeThrough(new CompressionStream(f)));
    eq(f + " smaller", z.length < text.length, true);
    const back = await collect(new Blob([z]).stream().pipeThrough(new DecompressionStream(f)));
    eq(f + " round trip", new TextDecoder().decode(back) === text, true);
    const ds = new DecompressionStream(f);
    const w = ds.writable.getWriter();
    for (let i = 0; i < z.length; i += 7) w.write(z.subarray(i, i + 7));
    w.close();
    eq(f + " in small chunks", new TextDecoder().decode(await collect(ds.readable)) === text, true);
  }
  const gz = await collect(new Blob(["hi"]).stream().pipeThrough(new CompressionStream("gzip")));
  eq("gzip magic", [gz[0], gz[1], gz[2]], [0x1f, 0x8b, 8]);
  const zl = await collect(new Blob(["hi"]).stream().pipeThrough(new CompressionStream("deflate")));
  eq("zlib header", (zl[0] * 256 + zl[1]) % 31, 0);
  await rejects("corrupt", collect(new Blob([new Uint8Array([1, 2, 3, 4])]).stream().pipeThrough(new DecompressionStream("gzip"))), "TypeError");
  await rejects("truncated", collect(new Blob([gz.subarray(0, gz.length - 4)]).stream().pipeThrough(new DecompressionStream("gzip"))), "TypeError");
  const junk = new Uint8Array(gz.length + 1);
  junk.set(gz);
  junk[gz.length] = 7;
  await rejects("trailing data", collect(new Blob([junk]).stream().pipeThrough(new DecompressionStream("gzip"))), "TypeError");
  throws("unknown format", () => new CompressionStream("zip"), "TypeError");
  eq("streams", [new CompressionStream("gzip").readable instanceof ReadableStream, new DecompressionStream("deflate").writable instanceof WritableStream], [true, true]);
})();
