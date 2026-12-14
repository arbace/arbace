// Bun.serve's error paths and idle connections as Bun's serve.test.ts and serve-stream-body-error.test.ts state them
// (doc/js/SPEC.md, JS11.4 QB2): what error() is given and what the client gets without it, a body stream that fails before and
// after its first bytes, a proxied fetch that fails, a HEAD's stream cancelled, a value that is no Response, the development
// page with everything in it escaped, /bun:info for local clients alone, the idle timeout of a request in flight (plain and
// over TLS, a client that stopped reading, connections that never send a byte), node:http's reload() and destroyed
// connections, Readable.toWeb, a generator whose client hung up, an HTML import. A line a fact, by section.
import net, { connect } from "node:net";
import nodeTls from "node:tls";
import http from "node:http";
import { once } from "node:events";
import { Readable } from "node:stream";
import page from "./page.html";
const validCert = `-----BEGIN CERTIFICATE-----
MIIBqzCCAVGgAwIBAgIEaVW5ADAKBggqhkjOPQQDAjAYMRYwFAYDVQQDEw1hcmJh
Y2Utc2FtcGxlMCAXDTI2MDEwMTAwMDAwMFoYDzIxMjYwMTAxMDAwMDAwWjAYMRYw
FAYDVQQDEw1hcmJhY2Utc2FtcGxlMFkwEwYHKoZIzj0CAQYIKoZIzj0DAQcDQgAE
Zv8/a6jPGb5W7wpYaheVHfHnma7ehGTOgST5bv4UXZO4BY42NCk6/la+V6QFf6zT
XKvyC0Y5xVdIy5HBdue3w6OBhjCBgzAOBgNVHQ8BAf8EBAMCAoQwEwYDVR0lBAww
CgYIKwYBBQUHAwEwDwYDVR0TAQH/BAUwAwEB/zAdBgNVHQ4EFgQUDDCmQB2pkT5f
LK7l2jHaTkwG48IwLAYDVR0RBCUwI4IJbG9jYWxob3N0hwR/AAABhxAAAAAAAAAA
AAAAAAAAAAABMAoGCCqGSM49BAMCA0gAMEUCIEQlFf4IX7yR+9JHr+Ti0Wg+r++Y
AbD6NI1N7wSeoTLjAiEAq3XyNYSoSyqJL7LsP9Uy0nbi2rORFL5772FyBoDQV/0=
-----END CERTIFICATE-----
`;
const validKey = `-----BEGIN PRIVATE KEY-----
MIGHAgEAMBMGByqGSM49AgEGCCqGSM49AwEHBG0wawIBAQQgz5MuiTUhDuImE4xt
XW9cznf6Bt7PL0cVUnkYzBuLIfOhRANCAARm/z9rqM8ZvlbvClhqF5Ud8eeZrt6E
ZM6BJPlu/hRdk7gFjjY0KTr+Vr5XpAV/rNNcq/ILRjnFV0jLkcF257fD
-----END PRIVATE KEY-----
`;
const tls = { cert: validCert, key: validKey };
const say = (...a: any[]) => console.log(a.map(x => (typeof x === "string" ? x : JSON.stringify(x))).join(" "));
const msg = (e: any) => `${e?.constructor?.name}${e?.code ? " " + e.code : ""}: ${e?.message}`;

// raw: what the server sends back on a connection of its own, whole, until it closes it (9 s at most)
function raw(target: any, text: string): Promise<string> {
  return new Promise(resolve => {
    let data = "";
    const s = typeof target === "string" ? connect(target) : connect(target, "127.0.0.1");
    s.on("connect", () => s.write(text));
    s.on("data", d => (data += d.toString("latin1")));
    s.on("error", () => {});
    s.on("close", () => resolve(data));
    setTimeout(() => resolve("not closed"), 9000).unref();
  });
}
const get = (path: string, host = "localhost", extra = "") => `GET ${path} HTTP/1.1\r\nHost: ${host}\r\nConnection: close\r\n${extra}\r\n`;
const bodyOf = (r: string) => r.slice(r.indexOf("\r\n\r\n") + 4);
const statusOf = (r: string) => r.split("\r\n")[0];
const within = (p: Promise<any>, ms: number) => Promise.race([p.then(() => true), Bun.sleep(ms).then(() => false)]);

// --- error() and what it gets
{
  const seen: string[] = [];
  const stream = new ReadableStream({ start(c) { c.enqueue("x"); c.close(); } });
  stream.getReader();
  using server = Bun.serve({
    port: 0, development: false,
    async fetch(req) {
      const path = new URL(req.url).pathname;
      if (path === "/network-error") return Response.error();
      if (path === "/locked") return new Response(stream);
      if (path === "/json") return Response.json(await req.json().catch(e => msg(e)));
      return new Response("ok");
    },
    error(e) { seen.push(msg(e)); return new Response("handled", { status: 503 }); },
  });
  for (const path of ["/network-error", "/locked"]) {
    const r = await raw(server.port, get(path));
    say("error()", path, statusOf(r), bodyOf(r), seen.pop()!);
  }
  const head = await raw(server.port, get("/network-error").replace("GET", "HEAD"));
  say("error() HEAD", statusOf(head), [bodyOf(head)], seen.length);
  for (const b of ["<html>", " ", "�", "[1]"]) say("json body", [b], await (await fetch(server.url + "json", { method: "POST", body: b })).json());
}
{
  using server = Bun.serve({ port: 0, development: false, fetch: () => Response.error(), error: () => Response.error() });
  const r = await raw(server.port, get("/"));
  say("error() unsendable", statusOf(r), bodyOf(r));
}

// --- values that are no Response
for (const development of [true, false]) {
  using server = Bun.serve({ port: 0, development, routes: { "/:id": (() => "plain") as any }, fetch: (() => undefined) as any });
  const r = await raw(server.port, get("/a"));
  say("no Response, development", development, statusOf(r), [bodyOf(r)]);
}
{
  let given: any;
  using server = Bun.serve({
    port: 0,
    fetch: (() => ({ [Symbol.for("nodejs.util.inspect.custom")]() { throw new Error("no look"); } })) as any,
    error(e) { given = e; return new Response("e"); },
  });
  await raw(server.port, get("/"));
  say("uninspectable value", msg(given));
}

// --- a body stream that fails
{
  let errors = 0;
  using server = Bun.serve({
    port: 0, development: false,
    fetch(req) {
      const path = new URL(req.url).pathname;
      if (path === "/early") return new Response(new ReadableStream({ pull() { throw new Error("early failure"); } }));
      if (path === "/late") {
        let n = 0;
        return new Response(new ReadableStream({ async pull(c) { if (n++ === 0) c.enqueue("chunk-a"); else { await Bun.sleep(20); throw new Error("late failure"); } } }));
      }
      return new Response("ok");
    },
    error() { errors++; return new Response("error()"); },
  });
  say("stream fails early", [await raw(server.port, get("/early"))], "error() calls", errors);
  const late = await raw(server.port, get("/late"));
  say("stream fails late", statusOf(late), [bodyOf(late)], "error() calls", errors);
  say("then", bodyOf(await raw(server.port, get("/"))));
}
{
  // (a HEAD's length is the origin's word kept: there is no body to frame)
  // a proxied origin that announces 100 bytes and hangs up after 7, at once or while the body is sent on
  const origin = http.createServer((req, res) => {
    res.writeHead(200, { "content-length": "100" });
    res.write("chunk-a");
    setTimeout(() => req.socket.destroy(), 50);
  }).listen(0);
  await once(origin, "listening");
  const from = `http://127.0.0.1:${(origin.address() as any).port}/`;
  const seen: string[] = [];
  using server = Bun.serve({
    port: 0, development: false,
    async fetch(req) {
      const r = await fetch(from);
      if (req.url.endsWith("/failed")) await Bun.sleep(200);
      return new Response(r.body, r.url === "" ? undefined : { headers: r.headers });
    },
    error(e: any) { seen.push(e.code); return new Response("handled", { status: 502 }); },
  });
  const early = await raw(server.port, get("/failed"));
  say("proxied body failed before", statusOf(early), bodyOf(early), seen);
  const late = await raw(server.port, get("/"));
  // a short body its origin sent whole keeps its length
  using short = Bun.serve({ port: 0, fetch: () => new Response("Hello World") });
  using before = Bun.serve({ port: 0, fetch: () => fetch(short.url) });
  const whole = await raw(before.port, get("/"));
  say("proxied whole", statusOf(whole), /content-length: \d+/i.exec(whole)?.[0] ?? "no length", bodyOf(whole));
  say("proxied HEAD", /content-length: \d+/i.exec(await raw(server.port, get("/").replace("GET", "HEAD")))?.[0] ?? "no length");
  say("proxied body fails", statusOf(late), [bodyOf(late)], "length kept", /content-length/i.test(late), seen.length);
  origin.close();
}

// --- a stream's framing is the server's: the stream of a body of bytes goes as its bytes, a program's Content-Length is dropped
{
  using server = Bun.serve({
    port: 0,
    fetch(req) {
      const inner = new Response(req.url.endsWith("/empty") ? "" : new Blob(["payload"]), { headers: { "Content-Length": "3" } });
      if (!req.url.endsWith("/direct")) return new Response(inner.body, inner);
      const type: any = "direct";
      return new Response(new ReadableStream({ type, async pull(c: any) { await 1; c.write("whole"); c.close(); } }), { headers: { "Content-Length": "1" } });
    },
  });
  for (const path of ["/blob", "/empty", "/direct"]) {
    const text = await raw(server.port, get(path));
    say("framed by the server", path, text.match(/(content-length|transfer-encoding): \w+/gi), JSON.stringify(bodyOf(text)));
  }
}

// --- uploads cut short while a tee of their body is the response: no error of the program's to report
{
  const readAll = async (rs: ReadableStream) => { const r = rs.getReader(); while (!(await r.read()).done); };
  let seen = 0, settled = 0, reports = 0, notify = () => {};
  const report = console.error;
  console.error = () => { reports++; };
  using server = Bun.serve({
    port: 0, development: false,
    fetch(req) {
      if (!req.body) return new Response("no body");
      seen++;
      const [a, b] = req.body.tee();
      readAll(b).catch(() => {}).finally(() => { settled++; notify(); });
      return new Response(a);
    },
  });
  for (let i = 0; i < 400; i++) {
    await new Promise<void>(done => {
      const s = connect(server.port, "127.0.0.1", () => {
        s.write("POST / HTTP/1.1\r\nHost: x\r\nContent-Length: 262144\r\n\r\n");
        setImmediate(() => { s.write(Buffer.alloc(24576, 66)); setImmediate(() => { s.destroy(); done(); }); });
      });
      s.on("data", () => {});
      s.on("error", () => done());
    });
  }
  const last = await (await fetch(server.url)).text();
  while (settled < seen) await new Promise<void>(r => { notify = r; });
  console.error = report;
  say("uploads cut short", last, seen === settled, "errors reported", reports);
}

// --- HEAD: the head alone, the stream cancelled
{
  let cancelled = 0;
  using server = Bun.serve({ port: 0, fetch: () => new Response(new ReadableStream({ pull(c) { c.enqueue("x"); }, cancel() { cancelled++; } })) });
  const r = await raw(server.port, get("/").replace("GET", "HEAD"));
  await Bun.sleep(20);
  say("HEAD of a stream", statusOf(r), [bodyOf(r)], "cancelled", cancelled);
}

// --- the development page: what the error and the request carry is data in it, never markup
{
  const evil = "</script><script>alert(1)</script><!-- <img src=x onerror=alert(2)>";
  using server = Bun.serve({ port: 0, development: true, fetch() { throw new RangeError(evil); } });
  const r = await raw(server.port, get("/<b>x</b>"));
  const t = bodyOf(r);
  const json = /<script id="__bunfallback" type="application\/json">(.*?)<\/script>/s.exec(t);
  const report = json && JSON.parse(json[1]);
  say("development page", statusOf(r), /content-type: ([^\r]*)/i.exec(r)![1]);
  say("markup of the error", t.includes("<script>alert"), t.includes("<img"), "of the path", t.includes("<b>"), "in the JSON", /[<>]/.test(json?.[1] ?? "<"));
  say("report", report?.problems.exceptions[0].name, report?.problems.exceptions[0].message === evil, report?.problems.exceptions[0].stack.frames[0].file);
  using plain = Bun.serve({ port: 0, development: false, fetch() { throw new RangeError(evil); } });
  say("production page", [bodyOf(await raw(plain.port, get("/")))]);
}

// --- /bun:info: local clients of a development server alone
{
  const fetch_ = (req: Request) => new Response("fetch");
  const info = (r: string) => (r.includes('"bun_version"') ? "info" : bodyOf(r));
  using dev = Bun.serve({ port: 0, development: true, fetch: fetch_ });
  for (const host of ["localhost", "localhost:" + dev.port, "127.0.0.1", "[::1]:80", "example.com", "localhost.example.com", "127.0.0.1.example.com", "0.0.0.0", "a@localhost"])
    say("bun:info", host.replace(String(dev.port), "PORT"), info(await raw(dev.port, get("/bun:info", host))));
  say("bun:info POST", info(await raw(dev.port, get("/bun:info").replace("GET", "POST"))), "/x/bun:info", info(await raw(dev.port, get("/x/bun:info"))));
  using prod = Bun.serve({ port: 0, development: false, fetch: fetch_ });
  say("bun:info in production", info(await raw(prod.port, get("/bun:info"))));
  using routed = Bun.serve({ port: 0, development: true, routes: { "/bun:info": () => new Response("route") }, fetch: fetch_ });
  say("bun:info of a route", info(await raw(routed.port, get("/bun:info"))));
  using unix = Bun.serve({ unix: "/tmp/info.sock", development: true, fetch: fetch_ });
  say("bun:info over a unix socket", info(await raw("/tmp/info.sock", get("/bun:info", "anything"))));
}

// --- idle connections are closed and the server goes on
{
  const aborted: string[] = [];
  const handler = async (req: Request) => {
    const path = new URL(req.url).pathname;
    req.signal.addEventListener("abort", () => aborted.push(path));
    if (path === "/hang") { await new Promise(r => req.signal.addEventListener("abort", r)); return new Response("late"); }
    if (path === "/big") return new Response(Buffer.alloc(32 << 20, "x"));
    if (path === "/slow") return new Response(new ReadableStream({ async pull(c) { if (n++ < 8) { await Bun.sleep(400); c.enqueue("."); } else c.close(); } }));
    return new Response("alive");
  };
  let n = 0;
  using plain = Bun.serve({ port: 0, idleTimeout: 1, fetch: handler });
  using secure = Bun.serve({ port: 0, idleTimeout: 1, tls, fetch: handler });
  const t0 = performance.now();
  const hang = raw(plain.port, get("/hang"));
  say("a handler that hangs: closed", await within(hang, 8000), [await hang], aborted.splice(0), "not at once", performance.now() - t0 > 900);
  const stalled = connect(plain.port, "127.0.0.1");
  stalled.on("error", () => {});
  stalled.write(get("/big"));
  for (let i = 0; i < 80 && aborted.length === 0; i++) await Bun.sleep(100);
  say("a client that reads nothing: aborted", aborted.splice(0));
  stalled.destroy();
  const c = nodeTls.connect({ port: secure.port, host: "127.0.0.1", ca: validCert, servername: "localhost" } as any);
  c.on("error", () => {});
  await once(c, "secureConnect");
  c.write(get("/big"));
  for (let i = 0; i < 80 && aborted.length === 0; i++) await Bun.sleep(100);
  say("over TLS: aborted", aborted.splice(0));
  c.destroy();
  const silent = Promise.all(Array.from({ length: 20 }, () => raw(secure.port, "")));
  say("20 connections that never send a byte to TLS: closed", await within(silent, 8000));
  say("a stream that sends every 400 ms for 3 s", [bodyOf(await raw(plain.port, get("/slow"))).replace(/\r\n/g, "|")], aborted);
  say("the servers still answer", bodyOf(await raw(plain.port, get("/"))), await (await fetch(secure.url, { tls: { ca: validCert } })).text());
}

// --- streams over node:stream and generators
{
  const readable = new Readable({ read() {} });
  let left = "", rounds = 0, most = 0;
  let gone = Promise.withResolvers<void>();
  using server = Bun.serve({
    port: 0, development: false,
    fetch(req) {
      const path = new URL(req.url).pathname;
      if (path === "/web") return new Response(Readable.toWeb(readable) as any);
      if (path === "/object") return new Response(new ReadableStream({ start(c) { c.enqueue(Object.assign(new String("x"), { toString: () => "payload" })); c.enqueue(7); c.close(); } }));
      return new Response((async function* () {
        try {
          yield "first";
          for (rounds = 0; rounds < 400; rounds++) { await new Promise<void>(r => setImmediate(r)); yield "more"; }
          left = "completed";
        } finally { left ||= "returned"; gone.resolve(); }
      })() as any);
    },
  });
  const web = raw(server.port, get("/web"));
  readable.push("first");
  await Bun.sleep(50);
  readable.destroy(new Error("node source failed"));
  say("Readable.toWeb", [bodyOf(await web)], await new Response(Readable.toWeb(Readable.from([Buffer.from("a"), Buffer.from("b")])) as any).text());
  say("chunks that are no bytes", [bodyOf(await raw(server.port, get("/object")))]);
  // (a program with a heap to collect, whose sockets' turns come late when nothing waits for them)
  const heap: any[] = [];
  for (let i = 0; i < 400000; i++) heap.push({ i, a: [i] });
  for (let i = 0; i < 300; i++) {
    gone = Promise.withResolvers<void>();
    const s = connect(server.port, "127.0.0.1");
    s.on("error", () => {});
    s.on("data", d => { if (String(d).includes("first")) s.destroy(); });
    s.write(get("/generator"));
    await gone.promise;
    most = Math.max(most, rounds);
  }
  say("300 generators whose client hung up", left, "within 20 rounds of immediates", most < 20, heap.length);
}

// --- a client that is not read takes in little while the program runs
{
  // (a write that waits on the loop itself is another matter: its peer in the same process reads on, or neither would move)
  const echo = Bun.listen({ port: 0, hostname: "127.0.0.1", socket: { open(s) { setTimeout(() => { s.end(Buffer.alloc(16 << 20)); }, 50); }, data() {} } });
  let got = 0;
  const reader = connect(echo.port, "127.0.0.1");
  reader.on("data", d => (got += d.length));
  say("16 MiB written by the loop to its own process", await within(once(reader, "close"), 8000), got);
  echo.stop(true);
  const first = Promise.withResolvers<void>();
  using big = Bun.serve({ port: 0, fetch: () => new Response(Buffer.alloc(16 << 20)) });
  const c = connect(big.port, "127.0.0.1");
  c.on("error", () => {});
  // the program runs 300 ms at the first bytes, then pauses the client: what came meanwhile is still delivered
  c.once("data", () => { Bun.sleepSync(300); c.pause(); first.resolve(); });
  c.write(get("/"));
  await first.promise;
  await Bun.sleep(50);
  say("read ahead under 2 MiB", c.bytesRead > 0 && c.bytesRead < 2 << 20);
  c.destroy();
}

// --- node:net: a socket nobody reads ends and closes at its peer's end
{
  using peer = Bun.listen({ hostname: "127.0.0.1", port: 0, socket: { open(s) { s.end(); }, data() {} } });
  const c = connect(peer.port, "127.0.0.1");
  const events: string[] = [];
  for (const name of ["end", "close", "error"]) c.on(name, () => events.push(name));
  for (let i = 0; i < 20 && !events.includes("close"); i++) await Bun.sleep(50);
  say("a socket nobody reads", events);
  c.destroy();
  // end() on a connection its peer has closed and, at the next byte, reset: nothing to shut down, and no error
  const ends: string[] = [];
  const done = Promise.withResolvers<void>();
  const server = net.createServer({ allowHalfOpen: true }, s => {
    s.on("error", (e: any) => ends.push(e.code));
    s.on("close", () => { ends.push("close"); done.resolve(); });
    s.on("end", () => { s.write("x"); setTimeout(() => s.end(), 50); });
    s.resume();
  }).listen(0);
  await once(server, "listening");
  const peerless = connect((server.address() as any).port, "127.0.0.1", () => peerless.destroy());
  await done.promise;
  say("end() after the peer's reset", ends);
  server.close();
}

// --- node:http
{
  const seen: string[] = [];
  const server = http.createServer((req, res) => { seen.push("request " + req.url); res.end("listener"); });
  server.on("connection", () => seen.push("connection"));
  server.listen(0);
  await once(server, "listening");
  const port = (server.address() as any).port;
  const a = bodyOf(await raw(port, get("/1")));
  (server as any)[Symbol.for("::bunternal::")].reload({ fetch: () => new Response("reloaded") });
  say("node:http reload()", a, bodyOf(await raw(port, get("/2"))).includes("reloaded"), seen);
  server.close();
  const urls: string[] = [];
  const cut = http.createServer((req, res) => { urls.push(req.url!); req.on("data", () => req.socket.destroy()); req.on("end", () => res.end()); });
  cut.listen(0);
  await once(cut, "listening");
  await raw((cut.address() as any).port, "POST /a HTTP/1.1\r\nHost: x\r\nContent-Length: 2\r\n\r\nhiGET /b HTTP/1.1\r\nHost: x\r\n\r\n");
  await Bun.sleep(50);
  say("a request behind a destroyed one", urls);
  cut.close();
}

// --- an HTML import names its page; serving it is the bundler's (parked)
{
  say("HTML import", Object.prototype.toString.call(page), String((page as any).index).endsWith("/page.html"));
  let e: any;
  try { Bun.serve({ port: 0, routes: { "/": page } }).stop(true); } catch (x) { e = x; }
  say("as a route", e?.code ?? null, /parked/.test(e?.message ?? ""));
}

// --- a TLS client of a server that speaks none, a system port
{
  const plain = Bun.listen({ port: 0, hostname: "127.0.0.1", socket: { open(s) { s.end("no TLS here, but a line long enough for a record\n"); }, data() {} } });
  const events: string[] = [];
  const closed = Promise.withResolvers<void>();
  const s = await Bun.connect({
    hostname: "127.0.0.1", port: plain.port, tls: { rejectUnauthorized: false },
    socket: { open() { events.push("open"); }, data() { events.push("data"); }, handshake(_s, ok, err) { events.push("handshake " + ok + " " + (err ? "error" : "none")); }, close() { events.push("close"); closed.resolve(); } },
  }).then(() => "connected", e => "refused " + e.code);
  await within(closed.promise, 3000);
  say("TLS to a plain server", s, events);
  plain.stop(true);
  let e: any;
  try { Bun.serve({ port: 1003, fetch: () => new Response() }).stop(true); } catch (x) { e = x; }
  say("port 1003", msg(e));
}
process.exit(0);
