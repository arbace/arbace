// fetch over Arbace's own HTTP/1.1 client (doc/js/SPEC.md §17.2's JS10.7; Bun's docs/runtime/networking/fetch.mdx): against
// a raw upstream on Bun.listen whose bytes are written by hand (the chunked coding's boundaries, a gzip body, a body
// delimited by the close, a short body) and against Bun.serve (redirects, an AbortSignal, a streamed request body, a
// streamed response read piece by piece, keep-alive), all on the loopback.
const GZ = new Uint8Array([31,139,8,0,0,0,0,0,2,3,75,175,202,44,40,72,77,81,72,202,79,169,228,2,0,219,85,229,174,13,0,0,0]);
const answers = {
  "/chunked": ["HTTP/1.1 200 OK\r\nTransfer-Encoding: chunked\r\nX-Raw-Case: Kept\r\n\r\n", "4\r\nWiki\r\n", "5\r\npedia\r\n", "E\r\n in\r\n\r\nchunks.\r\n", "0\r\n\r\n"],
  "/gzip": ["HTTP/1.1 200 OK\r\nContent-Encoding: gzip\r\nContent-Length: " + GZ.length + "\r\n\r\n", GZ],
  "/close": ["HTTP/1.1 200 OK\r\nConnection: close\r\n\r\nuntil the close"],
  "/short": ["HTTP/1.1 200 OK\r\nContent-Length: 100\r\nConnection: close\r\n\r\npartial"],
};
let requests = [];
const upstream = Bun.listen({
  hostname: "127.0.0.1",
  port: 0,
  socket: {
    data(sock, d) {
      const text = new TextDecoder().decode(d);
      const [line, ...fields] = text.split("\r\n\r\n")[0].split("\r\n");
      requests.push(line + " | " + fields.map(f => f.split(":")[0]).join(","));
      const path = line.split(" ")[1];
      for (const part of answers[path]) sock.write(part);
      sock.end();
    },
  },
});
const up = "http://127.0.0.1:" + upstream.port;
for (const p of ["/chunked", "/gzip", "/close"]) {
  const r = await fetch(up + p, { headers: { "X-Mixed-Case": "1" } });
  console.log(p, r.status, r.headers.get("x-raw-case"), JSON.stringify(await r.text()));
}
const raw = await fetch(up + "/gzip", { decompress: false });
console.log("decompress: false", (await raw.bytes()).length, "bytes");
try {
  await (await fetch(up + "/short")).text();
  console.log("a short body read");
} catch (e) {
  console.log("a short body fails:", e.code);
}
console.log(requests.join("\n"));
upstream.stop();

let connections = 0;
const server = Bun.serve({
  port: 0,
  fetch(req, srv) {
    const path = new URL(req.url).pathname;
    if (path === "/a") return Response.redirect("/b", 301);
    if (path === "/b") return Response.redirect("/c", 307);
    if (path === "/c") return new Response("c via " + req.method);
    if (path === "/loop") return Response.redirect("/loop");
    if (path === "/hang") return new Promise(() => {});
    if (path === "/upload") return req.text().then(t => new Response(req.headers.get("transfer-encoding") + " " + t));
    if (path === "/drip") {
      let i = 0;
      return new Response(new ReadableStream({
        async pull(c) {
          await new Promise(r => setTimeout(r, 5));
          c.enqueue(new TextEncoder().encode("drop" + i + ";"));
          if (++i === 4) c.close();
        },
      }));
    }
    const ip = srv.requestIP(req);
    return new Response(String(ip.port));
  },
});
const base = server.url.href;
const r1 = await fetch(base + "a", { method: "POST", body: "x" });
console.log("redirects", r1.status, r1.redirected, new URL(r1.url).pathname, await r1.text());
try { await fetch(base + "loop"); } catch (e) { console.log("a redirect loop:", e.code); }
try { await fetch(base + "a", { redirect: "error" }); } catch (e) { console.log("redirect: error:", e.code); }
const m = await fetch(base + "a", { redirect: "manual" });
console.log("manual", m.status, m.headers.get("location"), m.redirected);
const ac = new AbortController();
const pending = fetch(base + "hang", { signal: ac.signal });
setTimeout(() => ac.abort(), 20);
try { await pending; } catch (e) { console.log("aborted:", e.name); }
try { await fetch(base + "hang", { signal: AbortSignal.timeout(20) }); } catch (e) { console.log("timed out:", e.name); }
const body = new ReadableStream({ start(c) { c.enqueue("one,"); c.enqueue(new TextEncoder().encode("two")); c.close(); } });
console.log("streamed request:", await (await fetch(base + "upload", { method: "POST", body })).text());
const parts = [];
for await (const chunk of (await fetch(base + "drip")).body) parts.push(new TextDecoder().decode(chunk));
console.log("streamed response:", parts.join("").split(";").length - 1, "pieces,", JSON.stringify(parts.join("")));
const ports = [];
for (let i = 0; i < 3; i++) ports.push(await (await fetch(base + "port")).text());
console.log("keep-alive: one connection for three requests:", new Set(ports).size === 1);
const fresh = [];
for (let i = 0; i < 2; i++) fresh.push(await (await fetch(base + "port", { keepalive: false })).text());
console.log("keepalive: false: a connection each:", new Set(fresh).size === 2);
await server.stop(true);
console.log("done");
