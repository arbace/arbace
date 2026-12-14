// JS11.4 slice F1 (Bun's tests: fetch.test.ts's framing, redirect and duplex rows, bun-server.test.ts's drain row):
// - a body of a known size (a string, a Blob-backed stream) goes out behind its computed Content-Length alone, the caller's
//   Content-Length and Transfer-Encoding dropped; a bodyless request carries neither;
// - a stream goes out behind the caller's Transfer-Encoding as written when its codings are known ones ending in chunked (two
//   rows joined), else behind the caller's Content-Length as raw bytes, else chunked; any other framing value refuses the fetch
//   before a connection is made (ERR_HTTP_INVALID_HEADER_VALUE), and a body that does not match its Content-Length fails the
//   fetch (ERR_HTTP_CONTENT_LENGTH_MISMATCH) with no byte past the count written;
// - a 307 with a stream body refuses as not replayable, a 303 follows with a bodyless GET;
// - a reader of a locked stream is refused with Bun's ERR_INVALID_STATE;
// - a direct stream's write parks while the upload's socket is backpressured;
// - a file body past 16 MiB is read as it is sent, behind the file's size (never read whole);
// - a graceful stop spares a connection whose next request's bytes have arrived, unread.
import net from "node:net";
import { deflateSync } from "node:zlib";

type Seen = { line: string; framing: string[]; body: string };
const seen: Seen[] = [];
let conns = 0;
const origin = net.createServer(sock => {
  conns++;
  let raw = "", done = false;
  sock.on("error", () => {});
  sock.on("close", () => { if (!done) { const i = raw.indexOf("\r\n\r\n"); seen.push({ line: raw.split("\r\n")[0], framing: frame(raw, i), body: i < 0 ? "" : raw.slice(i + 4) }); } });
  sock.on("data", d => {
    raw += d.toString("latin1");
    const i = raw.indexOf("\r\n\r\n");
    if (i < 0 || done) return;
    const head = raw.slice(0, i), rest = raw.slice(i + 4);
    if (/^transfer-encoding:.*chunked\s*$/im.test(head)) { if (!rest.endsWith("0\r\n\r\n")) return; }
    else if (rest.length < Number(/^content-length:\s*(\d+)\s*$/im.exec(head)?.[1] ?? 0)) return;
    done = true;
    seen.push({ line: head.split("\r\n")[0], framing: frame(raw, i), body: rest });
    const path = head.split(" ")[1];
    if (path === "/307") sock.end("HTTP/1.1 307 Temporary Redirect\r\nLocation: /next\r\nContent-Length: 0\r\nConnection: close\r\n\r\n");
    else if (path === "/303") sock.end("HTTP/1.1 303 See Other\r\nLocation: /next\r\nContent-Length: 0\r\nConnection: close\r\n\r\n");
    else sock.end("HTTP/1.1 200 OK\r\nContent-Length: 2\r\nConnection: close\r\n\r\nOK");
  });
});
function frame(raw: string, i: number) {
  return raw.slice(0, i < 0 ? raw.length : i).split("\r\n").filter(l => /^(content-length|transfer-encoding):/i.test(l));
}
await new Promise<void>(r => origin.listen(0, "127.0.0.1", () => r()));
const url = `http://127.0.0.1:${(origin.address() as any).port}/`;
const stream = () => new ReadableStream({ start(c) { c.enqueue(new TextEncoder().encode("nr1-nr2")); c.close(); } });
const outcome = (p: Promise<Response>) => p.then(r => r.text(), e => `${e.name} ${e.code}`);
const post = (path: string, headers: any, body: any) => outcome(fetch(url + path, { method: "POST", headers, body, duplex: "half" } as any));
const last = () => { const s = seen.shift()!; return `${s.line} [${s.framing.join("; ")}] ${JSON.stringify(s.body)}`; };
const wait = async () => { while (seen.length === 0) await Bun.sleep(5); };

console.log("bodyless:", await outcome(fetch(url, { headers: { "Content-Length": "52" } })), (await wait(), last()));
console.log("string:", await post("", { "Transfer-Encoding": "chunked", "Content-Length": "999" }, "hello"), (await wait(), last()));
console.log("blob-backed stream:", await post("", { "Content-Length": "2" }, new Response("nr1-nr2").body), (await wait(), last()));
const joined = new Headers();
joined.append("Transfer-Encoding", "gzip");
joined.append("Transfer-Encoding", "chunked");
console.log("joined coding:", await post("", joined, stream()), (await wait(), last()));
console.log("stream, Content-Length:", await post("", { "Content-Length": "7" }, stream()), (await wait(), last()));
const before = conns;
console.log("not a count:", await post("", { "Content-Length": "+5" }, stream()), "| unknown coding:", await post("", { "Transfer-Encoding": "br2, chunked" }, stream()), "| connections", conns - before);
console.log("too long:", await post("", { "Content-Length": "2" }, stream()), (await wait(), last()));
console.log("too short:", await post("", { "Content-Length": "50" }, stream()), (await wait(), last()));
console.log("307:", await outcome(fetch(url + "307", { method: "POST", body: stream(), duplex: "half" } as any).catch(e => { throw Object.assign(e, { code: e.message }); })), (await wait(), last()));
const r303 = await fetch(url + "303", { method: "POST", headers: { "Content-Length": "7" }, body: stream(), duplex: "half" } as any);
console.log("303:", r303.status, r303.redirected, await r303.text(), (await wait(), last()), "|", (await wait(), last()));

// a file body past memory's comfort is sent as it is read, behind the file's size (a sparse 20 GB file: never read whole)
{
  const { openSync, ftruncateSync, closeSync, mkdtempSync } = await import("node:fs");
  const p = mkdtempSync("/tmp/f1-") + "/big.bin";
  const fd = openSync(p, "w");
  ftruncateSync(fd, 20_000_000_000);
  closeSync(fd);
  let head = "";
  const got = Promise.withResolvers<string>();
  const sink = net.createServer(sock => {
    sock.on("error", () => {});
    sock.on("data", d => { head += d.toString("latin1"); const i = head.indexOf("\r\n\r\n"); if (i >= 0) { got.resolve(head.slice(0, i)); sock.destroy(); } });
  });
  await new Promise<void>(r => sink.listen(0, "127.0.0.1", () => r()));
  const ac = new AbortController();
  const done = fetch(`http://127.0.0.1:${(sink.address() as any).port}/`, { method: "PUT", body: Bun.file(p), signal: ac.signal }).catch(e => e);
  const h = await got.promise;
  ac.abort();
  await done;
  console.log("file body:", h.split("\r\n").filter(l => /^(content-length|transfer-encoding):/i.test(l)).join("; "));
  sink.close();
}

// a locked stream's reader
{
  const s = stream();
  s.getReader();
  try { s.getReader(); } catch (e: any) { console.log("locked reader:", e.name, e.code, e.message); }
}

// a direct stream's write parks on the upload's backpressure
{
  let held: any = null;
  const sink = net.createServer(sock => { held = sock; sock.pause(); });
  await new Promise<void>(r => sink.listen(0, "127.0.0.1", () => r()));
  let writes = 0, parked = false;
  const body = new ReadableStream({
    type: "direct",
    async pull(controller: any) {
      const chunk = new Uint8Array(64 * 1024).fill(0x47);
      while (writes < 4096) {
        const w = controller.write(chunk);
        writes++;
        if (w instanceof Promise) { parked = true; await w; } else await 1;
      }
    },
  } as any);
  const ac = new AbortController();
  fetch(`http://127.0.0.1:${(sink.address() as any).port}/`, { method: "POST", body, duplex: "half", signal: ac.signal } as any).catch(() => {});
  await Bun.sleep(500);
  console.log("direct write parked:", parked, "writes bounded:", writes < 256);
  ac.abort();
  held?.destroy();
  sink.close();
}

// a graceful stop spares a connection whose next request has arrived unread
{
  const server = Bun.serve({ port: 0, hostname: "127.0.0.1", idleTimeout: 255, fetch: () => new Response("ok") });
  const c = net.connect(server.port, "127.0.0.1");
  let buf = "", closed = false;
  c.on("data", d => (buf += d));
  c.on("close", () => (closed = true));
  c.on("error", () => {});
  await new Promise(r => c.on("connect", r));
  c.write("GET /first HTTP/1.1\r\nHost: x\r\n\r\n");
  while (!buf.includes("\r\nok")) await new Promise(r => setImmediate(r));
  c.write("GET /second HTTP/1.1\r\nHost: x\r\n");
  // the turns Bun's test gives the server's parser to take the head (bun-server.test.ts)
  for (let i = 0; i < 20; i++) await new Promise(r => setImmediate(r));
  let resolved = false;
  const stopped = server.stop(false).then(() => (resolved = true));
  for (let i = 0; i < 20; i++) await new Promise(r => setImmediate(r));
  const spared = !resolved && !closed;
  c.write("\r\n");
  while (!closed) await new Promise(r => setImmediate(r));
  await stopped;
  console.log("mid-request at stop:", spared ? "spared" : "closed", "| second served", (buf.match(/\r\nok/g) || []).length === 2);
}
origin.close();

// a response's Transfer-Encoding as Bun's client reads it: chunked last, after codings it knows; anything else refuses the response
for (const te of ["gzip, chunked", "Chunked", "chunked, gzip", "foobar"]) {
  const server = net.createServer(sock => {
    sock.on("error", () => {});
    sock.once("data", () => sock.end(`HTTP/1.1 200 OK\r\nTransfer-Encoding: ${te}\r\nConnection: close\r\n\r\n5\r\nhello\r\n0\r\n\r\n`));
  });
  await new Promise<void>(r => server.listen(0, "127.0.0.1", () => r()));
  const at = `http://127.0.0.1:${(server.address() as any).port}/`;
  console.log(`Transfer-Encoding: ${te}:`, await fetch(at).then(r => r.text(), e => `${e.code} ${e.message.replace(at, "URL")}`));
  server.close();
}

// a compressed response whose connection goes after the coding's end but before its framing's is cut, not whole; and a fetched
// Response of no stated length is printed with the bytes that came so far
{
  const body = deflateSync("hello"), whole = { value: false };
  const server = net.createServer(sock => {
    sock.on("error", () => {});
    sock.once("data", () => {
      sock.write(`HTTP/1.1 200 OK\r\nContent-Encoding: deflate\r\nContent-Length: ${body.length + (whole.value ? 0 : 10)}\r\nConnection: close\r\n\r\n`);
      sock.end(body);
    });
  });
  await new Promise<void>(r => server.listen(0, "127.0.0.1", () => r()));
  const at = `http://127.0.0.1:${(server.address() as any).port}/`;
  const cut = await fetch(at).then(r => r.text(), e => e).catch(e => e.code);
  whole.value = true;
  console.log("cut after the coding's end:", cut, "| whole:", await fetch(at).then(r => r.text()));
  server.close();
  let go: () => void = () => {};
  using app = Bun.serve({ port: 0, fetch: () => new Response(new ReadableStream({ async start(c) { c.enqueue("abcd"); await new Promise<void>(r => (go = r)); c.enqueue("ef"); c.close(); } })) });
  const r = await fetch(app.url), reader = r.body!.getReader(), size = () => Bun.inspect(r, { depth: 0 }).split(" {")[0];
  await reader.read();
  const first = size();
  go();
  while (!(await reader.read()).done);
  console.log("printed while it comes:", first, "then", size());
}
