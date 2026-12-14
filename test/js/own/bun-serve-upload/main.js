// A request's body as Bun.serve hands it to the handler (doc/js/SPEC.md §17.2's JS11.4r; Bun's docs/runtime/http/server.mdx,
// maxRequestBodySize): the handler runs as the request's head arrives and reads the body as a stream fed while the client
// sends it, one read of the connection a pull; a body past maxRequestBodySize is refused with 413, before the handler when its
// Content-Length says so, as it streams when it is chunked (the reader failing with Bun's error); a client that goes away
// mid-body fails the reader with an AbortError.
let firstChunk;
const server = Bun.serve({
  port: 0,
  hostname: "127.0.0.1",
  maxRequestBodySize: 64,
  async fetch(req) {
    const path = new URL(req.url).pathname;
    if (path === "/stream") {
      const parts = [];
      for await (const c of req.body) {
        parts.push(new TextDecoder().decode(c));
        if (parts.length === 1) firstChunk.resolve(parts[0]);
      }
      return new Response("got " + JSON.stringify(parts.join("")));
    }
    if (path === "/reject") {
      const r = req.body.getReader();
      let n = 0;
      try {
        for (;;) {
          const { done, value } = await r.read();
          if (done) break;
          n += value.length;
          if (n >= 10) firstChunk.resolve(n);
        }
        result.resolve("done " + n);
      } catch (e) {
        result.resolve(`rejected after ${n}: ${e.name}: ${e.message}`);
      }
      return new Response("k");
    }
    handled.push(path);
    return new Response("handled " + path);
  },
});
const handled = [];
let result;
// raw(head): a connection to the server; send(text), the response's bytes so far, end()
async function raw() {
  let data = "";
  let closed;
  const done = new Promise(r => { closed = r; });
  const sock = await Bun.connect({
    hostname: "127.0.0.1",
    port: server.port,
    socket: { data(_s, b) { data += b.toString(); }, close() { closed(); }, error() { closed(); } },
  });
  return { send: t => sock.write(t), text: () => data, end: () => sock.end(), closed: done };
}
const status = t => (/^HTTP\/1\.1 (\d+)/.exec(t) || [, "none"])[1];
const within = (p, ms) => Promise.race([p, new Promise(r => setTimeout(() => r("not before the rest of the body"), ms))]);

// the handler reads the first part of a Content-Length body before the client sends the rest
firstChunk = Promise.withResolvers();
let c = await raw();
c.send("POST /stream HTTP/1.1\r\nHost: x\r\nContent-Length: 10\r\n\r\nhello");
console.log("first chunk:", JSON.stringify(await within(firstChunk.promise, 3000)));
c.send("world");
for (let i = 0; i < 200 && !c.text().includes("got"); i++) await Bun.sleep(5);
console.log("response:", status(c.text()), c.text().slice(c.text().indexOf("\r\n\r\n") + 4));
c.end();

// the same for a chunked body
firstChunk = Promise.withResolvers();
c = await raw();
c.send("POST /stream HTTP/1.1\r\nHost: x\r\nTransfer-Encoding: chunked\r\n\r\n3\r\nabc\r\n");
console.log("first chunk (chunked):", JSON.stringify(await within(firstChunk.promise, 3000)));
c.send("2\r\nde\r\n0\r\n\r\n");
for (let i = 0; i < 200 && !c.text().includes("got"); i++) await Bun.sleep(5);
console.log("response:", status(c.text()), c.text().slice(c.text().indexOf("\r\n\r\n") + 4));
c.end();

// a Content-Length past maxRequestBodySize: 413 and closed, the handler never called
c = await raw();
c.send("POST /big HTTP/1.1\r\nHost: x\r\nContent-Length: 65\r\n\r\n");
await c.closed;
console.log("Content-Length 65 over 64:", status(c.text()), "handled:", JSON.stringify(handled));

// a chunked body that outgrows it as it streams: the reader fails, the client gets 413
firstChunk = Promise.withResolvers();
result = Promise.withResolvers();
c = await raw();
c.send("POST /reject HTTP/1.1\r\nHost: x\r\nTransfer-Encoding: chunked\r\n\r\n28\r\n" + "a".repeat(40) + "\r\n");
console.log("read before the limit:", await within(firstChunk.promise, 3000));
c.send("28\r\n" + "b".repeat(40) + "\r\n");
console.log("chunked past 64:", await result.promise);
await c.closed;
console.log("the client got:", status(c.text()));

// a client that goes away mid-body
firstChunk = Promise.withResolvers();
result = Promise.withResolvers();
c = await raw();
c.send("POST /reject HTTP/1.1\r\nHost: x\r\nContent-Length: 50\r\n\r\n" + "c".repeat(20));
await within(firstChunk.promise, 3000);
c.end();
console.log("client gone:", await result.promise);

// a body within the limit, read whole, then the connection kept for the next request
const res = await fetch(server.url + "small", { method: "POST", body: "x".repeat(64) });
console.log("64 bytes:", res.status, await res.text());
server.stop(true);
