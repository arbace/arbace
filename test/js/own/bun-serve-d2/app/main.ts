// Bun.serve's server half as Bun's tests state it (doc/js/SPEC.md §17.4, JS11.4 D2): server.fetch as Bun's doFetch (a string
// joined to the server's URL, the fetch handler alone, Bun's rejections), a hostname no resolver answers (getaddrinfo
// ENOTFOUND), a Response whose body was used (the error handler's ERR_BODY_ALREADY_USED and ERR_STREAM_CANNOT_PIPE), a 204's
// stream cancelled, stop(true) aborting a request in flight before it returns, the HTTPResponseSink of a direct stream, the
// request parser's 400s (Transfer-Encoding with Content-Length, a target of no form) and 413's "Payload Too Large" for a
// chunked body past maxRequestBodySize while its handler waits, keyFile's refusals, Bun.listen and Bun.connect over TLS
// (handshake, authorized, the certificates as X509Certificate), node:http's writeHead(code, undefined, headers) and its pipelined responses, the response sink's backpressure on a paused client (its request pending until the body is sent). The certificate: the TLS sample's (test/js/bun-serve/tls).
import { connect } from "node:net";
import http from "node:http";
import { writeFileSync } from "node:fs";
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

const out: string[] = [];
const say = (...a: any[]) => out.push(a.join(" "));
const msg = (e: any) => `${e?.constructor?.name}${e?.code ? " " + e.code : ""}: ${e?.message}`;

function raw(port: number, text: string): Promise<string> {
  return new Promise(resolve => {
    let data = "";
    const s = connect(port, "127.0.0.1", () => s.write(text));
    s.on("data", d => (data += d.toString("latin1")));
    s.on("error", () => {});
    s.on("close", () => resolve(data.split("\r\n")[0]));
  });
}

// server.fetch
{
  using server = Bun.serve({ port: 0, hostname: "127.0.0.1", fetch: req => new Response("via " + new URL(req.url).pathname) });
  say("relative:", await (await server.fetch("/a/b")).text());
  for (const args of [[], [""], [1], [1n], [true]] as any[][]) {
    say("fetch(" + args.map(String).join(",") + "):", await (server.fetch as any)(...args).then(() => "resolved", msg));
  }
  using routesOnly = Bun.serve({ port: 0, hostname: "127.0.0.1", routes: { "/": () => new Response("route") } });
  say("routes only:", await routesOnly.fetch("/").then(() => "resolved", msg));
  const thrown = new RangeError("handler's");
  using throwing = Bun.serve({ port: 0, hostname: "127.0.0.1", fetch: () => { throw thrown; } });
  say("thrown is the rejection:", await throwing.fetch("/").then(() => false, e => e === thrown));
  using empty = Bun.serve({ port: 0, hostname: "127.0.0.1", fetch: (() => undefined) as any });
  say("empty:", await empty.fetch("/").then(() => "resolved", msg));
}

// a hostname that is none
for (const hostname of ["a..b", "[not-an-ipv6]", "with space"]) {
  try {
    Bun.serve({ port: 0, hostname, fetch: () => new Response() }).stop(true);
    say(hostname, "listened");
  } catch (e: any) {
    say(JSON.stringify(hostname), msg(e), e.syscall, e.hostname);
  }
}

// a used body
{
  const cached = new Response("cached");
  const errors: string[] = [];
  using server = Bun.serve({
    port: 0,
    hostname: "127.0.0.1",
    fetch: req => (new URL(req.url).pathname === "/stream" ? shared.shift()! : cached),
    error: e => (errors.push(msg(e)), new Response("handled", { status: 500 })),
  });
  const stream = new ReadableStream({ start(c) { c.enqueue(new TextEncoder().encode("s")); c.close(); } });
  const shared = [new Response(stream), new Response(stream)];
  for (const p of ["/", "/", "/stream", "/stream"]) {
    const r = await fetch(new URL(p, server.url));
    say(p, r.status, await r.text());
  }
  for (const e of errors) say("error():", e);
}

// a 204's stream; stop(true) in the handler; the direct stream's sink
{
  const cancels: unknown[] = [];
  let ctl: any;
  const events: string[] = [];
  const server = Bun.serve({
    port: 0,
    hostname: "127.0.0.1",
    idleTimeout: 0,
    fetch(req, srv) {
      const path = new URL(req.url).pathname;
      if (path === "/204") return new Response(new ReadableStream({ cancel: r => void cancels.push(r) }), { status: 204 });
      if (path === "/direct") {
        return new Response(new ReadableStream({ type: "direct", async pull(c: any) { ctl = c; c.write("dir"); c.flush(); } } as any));
      }
      req.signal.addEventListener("abort", () => events.push("abort"));
      events.push("stop(true)");
      srv.stop(true);
      events.push("returned");
      return new Promise<Response>(() => {});
    },
  });
  const r = await fetch(new URL("/204", server.url));
  say("204:", r.status, JSON.stringify(await r.text()), "cancel reasons", JSON.stringify(cancels), cancels.length);
  say("direct:", await (await fetch(new URL("/direct", server.url))).text());
  try { ctl.write("late"); say("late write taken"); } catch (e) { say("late write:", msg(e)); }
  try { ctl.write.call({}, "x"); } catch (e) { say("other receiver:", msg(e)); }
  await raw(server.port!, "GET /stop HTTP/1.1\r\nHost: x\r\n\r\n");
  say("stop(true):", events.join(" > "), "pending", server.pendingRequests);
}

// the request parser; 413 while the handler waits
{
  using server = Bun.serve({ port: 0, hostname: "127.0.0.1", idleTimeout: 0, maxRequestBodySize: 1024, fetch: () => new Promise<Response>(() => {}) });
  say("TE and CL:", await raw(server.port!, "POST / HTTP/1.1\r\nHost: x\r\nTransfer-Encoding: chunked\r\nContent-Length: 5\r\n\r\n"));
  say("target ^:", await raw(server.port!, "GET ^ HTTP/1.1\r\nHost: x\r\n\r\n"));
  say("target HTTPZ:", await raw(server.port!, "GET HTTPZ://x/ HTTP/1.1\r\nHost: x\r\n\r\n"));
  const piece = "a".repeat(512);
  const chunks = Array.from({ length: 8 }, () => "200\r\n" + piece + "\r\n").join("");
  say("chunked past the limit:", await raw(server.port!, "POST / HTTP/1.1\r\nHost: x\r\nTransfer-Encoding: chunked\r\n\r\n" + chunks));
  for (let i = 0; i < 50 && server.pendingRequests > 0; i++) await Bun.sleep(10);
  say("pending after 413:", server.pendingRequests);
}

// keyFile
writeFileSync("/tmp/key.pem", validKey);
writeFileSync("/tmp/cert.pem", validCert);
for (const tls of [{ keyFile: "/tmp/key.pem\0x", certFile: "/tmp/cert.pem" }, { keyFile: "/tmp/key.pem/", certFile: "/tmp/cert.pem" }, { keyFile: "", certFile: "/tmp/cert.pem" }]) {
  try { Bun.serve({ port: 0, hostname: "127.0.0.1", tls, fetch: () => new Response() }).stop(true); say("keyFile served"); } catch (e) { say("keyFile:", msg(e)); }
}
{
  using server = Bun.serve({ port: 0, hostname: "127.0.0.1", tls: { keyFile: "/tmp/key.pem", certFile: "/tmp/cert.pem" }, fetch: () => new Response("by file") });
  say("keyFile served:", await (await fetch(server.url, { tls: { ca: validCert } })).text());
}

// Bun.listen and Bun.connect over TLS
{
  const shook = Promise.withResolvers<any>();
  const listener = Bun.listen({
    hostname: "localhost",
    port: 0,
    tls: { key: validKey, cert: validCert },
    socket: { handshake: (s: any) => shook.resolve(s.getX509Certificate().subject.trim()), data() {}, open() {}, close() {} },
  });
  for (const tls of [{ ca: validCert }, { rejectUnauthorized: false }]) {
    const mine = Promise.withResolvers<any>();
    const client = await Bun.connect({
      hostname: "localhost",
      port: listener.port,
      tls,
      socket: { handshake: (s: any, ok: boolean, err: any) => mine.resolve([s, ok, err]), data() {}, open() {}, close() {} },
    });
    const [s, ok, err] = await mine.promise;
    say("connect", tls.ca ? "with ca:" : "without:", ok, s.authorized, err ? err.code : null, s.getPeerX509Certificate().checkHost("localhost"));
    client.end();
  }
  say("listen's own certificate:", JSON.stringify(await shook.promise));
  listener.stop();
}
// the response's sink and a stalled client: a client that paused reading stalls the server's writes, so the body's stream is
// pulled a bounded number of times (no more than the bytes held in flight); resumed, the whole body arrives in order
{
  const block = new Uint8Array(64 * 1024);
  let pulls = 0;
  let closeAt = 400;
  using server = Bun.serve({
    port: 0,
    hostname: "127.0.0.1",
    fetch: () => new Response(new ReadableStream({
      pull(c) {
        pulls++;
        const b = block.slice();
        new DataView(b.buffer).setUint32(0, pulls);
        c.enqueue(b);
        if (pulls >= closeAt) c.close();
      },
    })),
  });
  let bytes = 0;
  const closed = Promise.withResolvers<void>();
  const sock = await Bun.connect({
    hostname: "127.0.0.1",
    port: server.port!,
    socket: {
      open(s: any) { s.pause(); s.write("GET / HTTP/1.1\r\nHost: x\r\nConnection: close\r\n\r\n"); },
      data(_s: any, d: any) { bytes += d.length; },
      close() { closed.resolve(); },
    },
  });
  let last = -1, stable = 0;
  while (stable < 20 && pulls < closeAt) {
    await Bun.sleep(10);
    if (pulls === last) stable++;
    else { stable = 0; last = pulls; }
  }
  say("stalled:", pulls > 0 && pulls < closeAt ? "pulls bounded" : "pulls " + pulls, "pending requests", server.pendingRequests);
  closeAt = pulls + 4;
  sock.resume();
  await closed.promise;
  for (let i = 0; i < 50 && server.pendingRequests > 0; i++) await Bun.sleep(10);
  say("resumed: pulls", pulls === closeAt ? "ran to the end" : pulls, "body bytes at least", bytes >= closeAt * block.length, "pending requests", server.pendingRequests);
}

// node:http's writeHead with a reason that is no string: the headers stay the third argument's
{
  const server = http.createServer((req, res) => {
    res.writeHead(302, undefined, { Location: "/there" });
    res.end();
  });
  await new Promise<void>(r => server.listen(0, "127.0.0.1", () => r()));
  const r = await fetch(`http://127.0.0.1:${(server.address() as any).port}/`, { redirect: "manual" });
  say("writeHead(302, undefined, headers):", r.status, r.headers.get("location"));
  server.close();
}
// node:http's pipelining: requests sent together dispatched at once, their responses written in turn; the client's going
// gives each held write's callback the connection's one ERR_STREAM_DESTROYED, then the response's close
{
  const events: string[] = [];
  const errors = new Set<any>();
  let remaining = 6;
  const settled = Promise.withResolvers<void>();
  const queued = Promise.withResolvers<void>();
  const cb = (n: string) => (e: any) => {
    events.push(n + (e ? " " + e.code : ""));
    if (e) errors.add(e);
    if (--remaining === 0) settled.resolve();
  };
  const server = http.createServer((req, res) => {
    req.on("error", () => {});
    res.on("error", () => {});
    if (req.url === "/a") return;
    const p = req.url!.slice(1);
    res.on("close", () => events.push(p + " close"));
    res.writeContinue(cb(p + " continue"));
    res.write("body", cb(p + " write"));
    res.end("end", cb(p + " end"));
    if (req.url === "/c") queued.resolve();
  });
  await new Promise<void>(r => server.listen(0, "127.0.0.1", () => r()));
  const client = connect((server.address() as any).port, "127.0.0.1");
  client.on("error", () => {});
  await new Promise(r => client.once("connect", r));
  client.write("GET /a HTTP/1.1\r\nHost: l\r\n\r\nGET /b HTTP/1.1\r\nHost: l\r\n\r\nGET /c HTTP/1.1\r\nHost: l\r\n\r\n");
  await Promise.race([queued.promise, Bun.sleep(3000)]);
  client.destroy();
  await Promise.race([settled.promise, Bun.sleep(3000)]);
  await new Promise(r => setTimeout(r, 20));
  say("pipelined:", events.join(", "), "errors", errors.size);
  server.closeAllConnections();
  server.close();
}
console.log(out.join("\n"));
