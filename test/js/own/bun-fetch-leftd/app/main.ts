// Bun's fetch client, the leftovers of JS11.4's HTTP slice (doc/js/SPEC.md §17.4; Bun's fetch-compress, chunked-trailing,
// fetch-connection-header, fetch-preconnect, fetch-abort-stream-body, fetch.upgrade, fetch.test.ts and fetch-url-after-redirect
// tests): the compress option (gzip, deflate, br, zstd, a level, the refusals), a chunked body's trailer section read as Bun reads
// it (cut off, too large), a request that ends its connection (keepalive: false, a close token) taking no pooled connection,
// preconnect handed to the next fetch, a body that errors on an abort after it was received, a 101's body, the data: URL's charset.
import net from "node:net";
import { gunzipSync, inflateSync, brotliDecompressSync, zstdDecompressSync } from "node:zlib";

const payload = Buffer.alloc(2048, "abcdefghij").toString();

// compress: the encoding named, the body smaller, the length the compressed bytes'
using echo = Bun.serve({
  port: 0,
  async fetch(req) {
    const raw = Buffer.from(await req.arrayBuffer());
    const enc = req.headers.get("content-encoding") ?? "";
    const dec = { gzip: gunzipSync, deflate: inflateSync, br: brotliDecompressSync, zstd: zstdDecompressSync }[enc]?.(raw) ?? raw;
    return Response.json({ enc, len: req.headers.get("content-length"), raw: raw.length, same: dec.toString() === payload });
  },
});
for (const compress of ["gzip", "deflate", "br", "zstd", true, { encoding: "gzip", level: 9 }, false] as const) {
  const j: any = await (await fetch(echo.url, { method: "POST", body: payload, compress })).json();
  console.log("compress", JSON.stringify(compress), "->", j.enc || "none", j.same, j.raw < payload.length, Number(j.len) === j.raw);
}
{
  const h: any = await (await fetch(echo.url, { method: "POST", body: payload, headers: { "Content-Encoding": "identity" }, compress: "gzip" })).json();
  const e: any = await (await fetch(echo.url, { method: "POST", body: "", compress: "gzip" })).json();
  console.log("compress skipped:", h.enc, e.enc === "", e.raw);
}
for (const bad of ["snappy", { encoding: "gzip", level: 99 }, { encoding: "gzip", level: "6" }, { encoding: "br", level: 12 }]) {
  try { fetch(echo.url, { method: "POST", body: "x", compress: bad as any }); console.log("no throw"); } catch (e: any) { console.log("compress refused:", /'compress/.test(e.message)); }
}

// a raw server: each connection's requests (the first line and the Connection field) and its closes
function raw(onRequest: (sock: net.Socket, head: string, id: number) => void) {
  const st = { conns: 0, closed: 0, reqs: [] as string[], port: 0 };
  const server = net.createServer(sock => {
    const id = ++st.conns;
    let served = 0;
    sock.on("error", () => {});
    sock.on("close", () => st.closed++);
    let buf = "";
    sock.on("data", d => {
      buf += d.toString("latin1");
      let end;
      while ((end = buf.indexOf("\r\n\r\n")) >= 0) {
        const head = buf.slice(0, end);
        buf = buf.slice(end + 4);
        st.reqs.push(`${head.split(" ")[1]} ${served++ ? "reused" : "new"} ${/^connection: *(.*)$/im.exec(head)?.[1] ?? "-"}`);
        onRequest(sock, head, id);
      }
    });
  });
  server.listen(0, "127.0.0.1");
  return new Promise<typeof st & { stop(): void }>(r => server.on("listening", () => { st.port = (server.address() as net.AddressInfo).port; r({ ...st, get conns() { return st.conns; }, get closed() { return st.closed; }, get reqs() { return st.reqs; }, stop() { server.close(); } } as any); }));
}

// trailers: the body ends at the last chunk, whatever the trailer section does
for (const [label, tail] of [["cut off", "X-T: partial\r\n"], ["too large", "X-L: " + "x".repeat(20000) + "\r\n\r\n"], ["fine", "X-T: ok\r\n\r\n"]] as const) {
  const s = await raw(sock => sock.end("HTTP/1.1 200 OK\r\nTransfer-Encoding: chunked\r\n\r\n5\r\nHello\r\n0\r\n" + tail));
  console.log("trailer", label + ":", await (await fetch(`http://127.0.0.1:${s.port}/`)).text());
  s.stop();
}
{
  const s = await raw(sock => sock.end("HTTP/1.1 200 OK\r\nTransfer-Encoding: chunked\r\n\r\n5\r\nHello\r\n5\r\nWorldX"));
  console.log("chunk without CRLF:", await fetch(`http://127.0.0.1:${s.port}/`).then(r => r.text()).catch((e: any) => e.code));
  s.stop();
}

// connections: keepalive: false and a close token end the connection and take none from the pool
{
  const s = await raw(sock => sock.write("HTTP/1.1 200 OK\r\nContent-Length: 2\r\n\r\nok"));
  const url = (p: string) => `http://127.0.0.1:${s.port}/${p}`;
  await (await fetch(url("a"))).text(); // pooled
  await (await fetch(url("off"), { keepalive: false, headers: { Connection: "keep-alive" } })).text(); // a new connection, closed
  await (await fetch(url("tok"), { headers: { Connection: "keep-alive, close" } })).text(); // likewise
  await (await fetch(url("b"))).text(); // the pooled one
  await Bun.sleep(50);
  console.log("connections:", s.reqs.join(" | "), "| closed", s.closed);
  s.stop();
}

// preconnect: the next fetch takes the parked connection
{
  const s = await raw(sock => sock.write("HTTP/1.1 200 OK\r\nContent-Length: 0\r\n\r\n"));
  fetch.preconnect(`http://127.0.0.1:${s.port}`);
  fetch.preconnect(`http://127.0.0.1:${s.port}`);
  const r = await fetch(`http://127.0.0.1:${s.port}/`);
  console.log("preconnect:", r.status, s.conns, s.reqs.join());
  s.stop();
}

// an abort after the body was received still errors the body; a cancel of a body not read aborts the transfer
{
  using small = Bun.serve({ port: 0, fetch: () => new Response(new Uint8Array(512)) });
  const ac = new AbortController();
  const res = await fetch(small.url, { signal: ac.signal });
  await new Promise(r => setImmediate(() => setImmediate(r)));
  ac.abort();
  const out = await res.body!.getReader().read().then(r => `read ${r.value?.length}`, (e: any) => e.name);
  console.log("abort after body:", out);

  let aborted = false;
  using slow = Bun.serve({
    port: 0,
    fetch(req) {
      req.signal.addEventListener("abort", () => (aborted = true));
      return new Response(new ReadableStream({ pull(c) { c.enqueue(new Uint8Array(1024)); return new Promise(r => setTimeout(r, 5)); } }));
    },
  });
  const r2 = await fetch(slow.url);
  await r2.body!.cancel();
  for (let i = 0; i < 100 && !aborted; i++) await Bun.sleep(10);
  console.log("cancel aborts the transfer:", aborted);
}

// a 101's body is the upgraded protocol's bytes
{
  const s = await raw(sock => { sock.write("HTTP/1.1 101 Switching Protocols\r\nUpgrade: x\r\nConnection: Upgrade\r\n\r\nhello"); setTimeout(() => sock.end("!"), 20); });
  const r = await fetch(`http://127.0.0.1:${s.port}/`, { headers: { Connection: "Upgrade", Upgrade: "x" } });
  console.log("upgrade:", r.status, await r.text());
  s.stop();
}

// the first Request given to fetch in a body already used; an aborted signal cancels the stream
{
  const req = new Request(echo.url, { method: "POST", body: new ReadableStream({ start(c) { c.enqueue(new TextEncoder().encode("abc")); c.close(); } }), duplex: "half" } as any);
  await (await fetch(req)).text();
  console.log("used body:", await fetch(req).then(() => "sent", (e: any) => e.code));
  let why: any = "none";
  const reason = new Error("why");
  const p = fetch(echo.url, { method: "POST", body: new ReadableStream({ cancel(r) { why = r; } }), signal: AbortSignal.abort(reason) });
  console.log("pre-aborted:", await p.then(() => "sent", e => e === reason), why === reason);
}

// the rest: the data: URL's charset, a multipart boundary, a Headers' iterator read once
{
  const d = await fetch("data:,hi");
  const j = await fetch("data:application/json,{}");
  const i = await fetch("data:image/png;base64,AAAA");
  console.log("data:", d.headers.get("content-type"), j.headers.get("content-type"), i.headers.get("content-type"));
  const fd = new FormData();
  fd.append("a", "b");
  console.log("boundary:", /^multipart\/form-data; boundary=----WebKitFormBoundary[0-9a-f]{32}$/.test(new Response(fd).headers.get("content-type")!));
  let n = 0;
  new Headers(new Proxy({}, { get() { n++; return function* () {}; } }) as any);
  console.log("@@iterator reads:", n);
  // Blob.json() reads a UTF-16LE byte order mark as the rest in UTF-16LE (a trailing odd byte dropped)
  const u16 = new Uint8Array([0xff, 0xfe, ...[..."{\"a\":1}"].flatMap(c => [c.charCodeAt(0), 0]), 0x7a]);
  console.log("utf-16le json:", JSON.stringify(await new Blob([u16]).json()), JSON.stringify(await new Blob(['{"b":2}']).json()));
  const big = crypto.getRandomValues(new Uint8Array(200000));
  console.log("random 200000:", big.length);
}
process.exit(0);
