// Many br and zstd bodies decoded at once, the script running node:zlib meanwhile: every body must come out whole. Each fetch decodes
// on a goroutine of its own and the C libraries are one machine each, so their steps take turns (go/arbace/js/bun/ccomp); without
// that this sample ended in a segmentation fault 5 times of 5, and a body could lose bytes with status 200 (2026-12-13).
const zlib = require("node:zlib");
const size = 65536, letters = "ABCDEFGHIJKLMNOP";
const bodies = {}, fast = { params: { [zlib.constants.BROTLI_PARAM_QUALITY]: 1 } };
for (const c of letters) {
  const raw = Buffer.alloc(size, c);
  bodies["br" + c] = zlib.brotliCompressSync(raw, fast);
  bodies["zstd" + c] = zlib.zstdCompressSync(raw);
}
const server = Bun.serve({
  port: 0,
  fetch(req) {
    const [, coding, c] = new URL(req.url).pathname.split("/");
    return new Response(bodies[coding + c], { headers: { "Content-Encoding": coding } });
  },
});
const bad = {};
const note = k => { bad[k] = (bad[k] ?? 0) + 1; };
for (let round = 0; round < 4; round++) {
  const jobs = [];
  for (const coding of ["br", "zstd"]) for (const c of letters) jobs.push((async () => {
    try {
      const t = await (await fetch(`${server.url}${coding}/${c}`)).text();
      if (t.length !== size) note(`${coding}: short`);
      else if (t !== c.repeat(size)) note(`${coding}: wrong bytes`);
    } catch (e) { note(`${coding}: ${e.code ?? e.name}`); }
  })());
  for (let i = 0; i < 2; i++) {
    const raw = Buffer.alloc(size, letters[i]);
    if (!zlib.brotliDecompressSync(zlib.brotliCompressSync(raw, fast)).equals(raw)) note("sync br");
    if (!zlib.zstdDecompressSync(zlib.zstdCompressSync(raw)).equals(raw)) note("sync zstd");
    await null;
  }
  await Promise.all(jobs);
}
server.stop(true);
console.log(`bodies ${4 * 2 * letters.length}, bad ${JSON.stringify(bad)}`);
