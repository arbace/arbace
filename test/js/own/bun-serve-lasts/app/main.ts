// Bun.serve's response sink and TLS sockets as Bun's tests state them (doc/js/SPEC.md §17.4, JS11.4 last-S): a direct stream's
// body framed by the transport (whole and unflushed at its end: a Content-Length; flushed or past the sink's high water mark of
// 256 bytes: chunked; a pull that throws before any byte: no response at all), close() with a falsy argument a clean close, end()
// parked on a stalled client returning a promise, the cancel and the request's signal of a client that went away with the
// connection-closed AbortError, requestIP() null once the response completed, a stream's small writes of one tick sent together,
// joined Content-Length fields answered as 0, fetch's request target without a repeated leading slash, a whole response written
// beside the program (a graceful stop waits while a paused client holds it), and TLS: Bun.listen's getPeerCertificate(),
// upgradeTLS({ isServer }) with tls or a secureContext, node:tls's Server over a Duplex emitted as its 'connection'. The
// certificate: the TLS sample's (test/js/bun-serve/tls), the client's as the server's.
import { connect } from "node:net";
import tls from "node:tls";
import { Duplex } from "node:stream";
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

// a second identity, RSA (CN=arbace-sample-rsa, self-signed, made for this sample), beside the ECDSA one above
const rsaCert = `-----BEGIN CERTIFICATE-----
MIIDCDCCAfCgAwIBAgIBAjANBgkqhkiG9w0BAQsFADAcMRowGAYDVQQDDBFhcmJh
Y2Utc2FtcGxlLXJzYTAgFw0yNjEyMTMwOTQ2NDhaGA8yMTI2MTExOTA5NDY0OFow
HDEaMBgGA1UEAwwRYXJiYWNlLXNhbXBsZS1yc2EwggEiMA0GCSqGSIb3DQEBAQUA
A4IBDwAwggEKAoIBAQDYB/7BbXxE3WKdz1OQtxGxuCGaVNC3rgUewdOx3ej+jBj2
XtNHFiVIR3vTiMA1VDc17rS6NLcFeuhJCR+51D/xnylJ7l2enS4yJScgXlATDkYr
C70hl5Y7YktKpDhJxcuoEOWxtR+rKcaWTlmIckvnYKsrs5/B5W0B+oZ9tNWRnsF8
+bYarOtqznjNBcLiN/K7a4sCPHH+C2bDVrNPS4FbN+UzRuf2m5JMwukcOs1sQmh8
NjEfrVbf9Dzh/Plm+rLTCYUPgUybi+txeL38aKOabSugf8C+Lh0LyGmEHEVnbz+T
/le1rv2ZWoqp1fdBU/Amoulo29nguFI6ByxjWOV5AgMBAAGjUzBRMB0GA1UdDgQW
BBQcbzu7z/FlQvVNejnzGUlj+Ip4QjAfBgNVHSMEGDAWgBQcbzu7z/FlQvVNejnz
GUlj+Ip4QjAPBgNVHRMBAf8EBTADAQH/MA0GCSqGSIb3DQEBCwUAA4IBAQAEOcV6
L+nNZ/jcpqDk0+CdqpXBBvh4NtOloUNohXspr1SrpKdwZhzB+ndV92Es6n1YPE5M
vW+OJW/8oPvwVEd1kEzMUfYDnEHdoipuljKIOYWrNExq36q2MkfqBrIBiwUu4axF
a6SBfkG6JIMx2eJrmghvhCH6AzwNtttAIecwRvxc5t15f3mA/b43dsSPbVqX0j1Z
cfDoXjJN2HvEO+4DF2ZTRQnSUy3ZrwBnqahUvxSecE5BHfsg+tTbCklv1Wg12bbL
2RThza528HHDpOeZhHnbAfUfIaX2CKM3xKv/extaL4cZekUAbhsNr+AHMXYhiDEa
HCGkkq1QRq7ddGNX
-----END CERTIFICATE-----
`;
const rsaKey = `-----BEGIN PRIVATE KEY-----
MIIEvQIBADANBgkqhkiG9w0BAQEFAASCBKcwggSjAgEAAoIBAQDYB/7BbXxE3WKd
z1OQtxGxuCGaVNC3rgUewdOx3ej+jBj2XtNHFiVIR3vTiMA1VDc17rS6NLcFeuhJ
CR+51D/xnylJ7l2enS4yJScgXlATDkYrC70hl5Y7YktKpDhJxcuoEOWxtR+rKcaW
TlmIckvnYKsrs5/B5W0B+oZ9tNWRnsF8+bYarOtqznjNBcLiN/K7a4sCPHH+C2bD
VrNPS4FbN+UzRuf2m5JMwukcOs1sQmh8NjEfrVbf9Dzh/Plm+rLTCYUPgUybi+tx
eL38aKOabSugf8C+Lh0LyGmEHEVnbz+T/le1rv2ZWoqp1fdBU/Amoulo29nguFI6
ByxjWOV5AgMBAAECggEABF9mdMBissTXSpawJcznN0I0L7ekn5OOn+yTYuVytX4W
mykFWYPG6cKk2XdwtyIFecQQK8TMot6ioQ5sJX9yP/5yEC1afxvTG/mt/bA1andT
eTeHYqy0iKHtrUNFVOZWv/sZYFDh8ddAzhkxChhQwnLA8DVJiBvc1zY8q4KoWbMz
7iNs9t066SGN2qKBObSGNy+h+WaCt8x7eYPD7H8AYGExbuoBivJBpdXJKR+G6fUH
ah6cRZLkM4RBEFVWPFDs5Hyoov7Kgdp+zwESp5/OHirI5Jto3MfmmqqV949aYQCW
8k4onizVicB+StZoQkG4Y4ZEWA4klzMOoL81awxZ8QKBgQDzcA//YvjmhQsUVo4P
NZEIK9rvW5Tr9Bz/22e627LF3RS57VlFKEbnrYcJz/E0GL9Z/s64+cCDo2jE9x/F
aIzWH1F+Q7aOA2abeASPXptSejeR7sp2FJo9K/OJ1s490TvxdoYYy5poMpGqlOQ0
foIvzX66/4WQJeIhGqLARrsN8QKBgQDjLeDog74xvsNLQtFyoHNYtwLs/2MfBXfp
/yqBAEJBjvsxxn9KV0wm8x4/8/mUfD9qdRTpbcaebKtkWeNyhUQVfFE7rZlPkOdK
FC0eSRvDHjYjhqSZdwvyt0+1FMFup4WoNhpyDwM6EarN8eN+ux+N5x/a2DC/kXYG
26gvrVPoCQKBgFBwC+kwM9w/w9xxiTk/Uu/nRc1nbnrUy6xDPDBDHfxBQ/L3mVK/
r0YoUYGNgz7amofLKVV3uQQGP70thwL8u+SYrp3RFAYy23mtm5wf/6SuG6SNybpg
rmJeHnfCUZ2dgHgV2NNim1+orfc2gX1S/AN9nE1/1ws9aU3U9kggVviRAoGAQGAA
yoKCg8AlwQ7nIQ88gFgj2RqpcOHwz/sBhVqYa9FjdwBjk6JXLvZXjRHKmHv40Gbr
DRaRYNU0YBRksk/3MgtvTXTs67IJCGHdQya+WjUWbEy8Gcy1Mwsk6BBAm+WWp0rl
hYqhhHP7La6so33M/D4RNcdrUO2cP2dBKnl4PFkCgYEA1p8cahzisN4SBT7rzJib
sGKmHRHy+aP27K29Q6u3B6tj4OmzWKeiWWSFhoAOKegsTCcFG4XnckX+pJT6R9UA
zzpspEw9fnl8u6Tq88bE5FWZzt/wNPOxq84zsyMTJcUTdTcbjnkbYLg+PkPB39Gb
waD8CPOtHhGLXw89/qQEyb0=
-----END PRIVATE KEY-----
`;

const out: string[] = [];
const say = (...a: any[]) => out.push(a.join(" "));
const later = () => new Promise<void>(r => setImmediate(r));

// raw: a request's whole reply on its own connection (the client closes after the server does)
function raw(port: number, text: string): Promise<string> {
  return new Promise(resolve => {
    let data = "";
    const s = connect(port, "127.0.0.1", () => s.write(text));
    s.on("data", d => (data += d.toString("latin1")));
    s.on("error", () => {});
    s.on("close", () => resolve(data));
  });
}
const framing = (reply: string) => {
  const head = reply.slice(0, reply.indexOf("\r\n\r\n")).toLowerCase();
  return /content-length: (\d+)/.exec(head)?.[0] ?? (/transfer-encoding: chunked/.test(head) ? "chunked" : "none");
};

// the direct stream's framing
{
  const shapes: Record<string, (c: any) => unknown> = {
    "write, close": c => { c.write("hello"); c.write("world"); c.close(); },
    "async write, microtask, close": async c => { c.write("seed"); await Promise.resolve(); c.close(); },
    "close without writing": c => c.close(),
    "flush midway": c => { c.write("hello"); c.flush(); c.write("world"); c.close(); },
    "a write of 256 bytes": c => { c.write("x".repeat(256)); c.close(); },
    "write, task, write, close": async c => { c.write("hello"); await later(); c.write("world"); c.close(); },
  };
  for (const [name, pull] of Object.entries(shapes)) {
    using server = Bun.serve({ port: 0, hostname: "127.0.0.1", fetch: () => new Response(new ReadableStream({ type: "direct", pull } as any)) });
    say("direct", name + ":", framing(await raw(server.port, "GET / HTTP/1.1\r\nHost: x\r\nConnection: close\r\n\r\n")));
  }
  using throwing = Bun.serve({
    port: 0, hostname: "127.0.0.1", development: false, error: () => new Response("from error()", { status: 500 }),
    fetch: () => new Response(new ReadableStream({ type: "direct", pull() { throw new Error("boom"); } } as any)),
  });
  const origError = console.error;
  console.error = () => {};
  say("direct pull throws:", JSON.stringify(await raw(throwing.port, "GET / HTTP/1.1\r\nHost: x\r\nConnection: close\r\n\r\n")));
  console.error = origError;
}

// close(falsy) and close(error)
for (const arg of [0, "", new Error("source failed")]) {
  const s = new ReadableStream({ type: "direct", async pull(c: any) { c.write("hello "); await later(); c.write("world"); c.close(arg); } } as any);
  say("close(" + (arg instanceof Error ? "error" : JSON.stringify(arg)) + "):", await new Response(s).text().then(t => "body " + t, e => "failed " + e.message));
}

// end() on a stalled client: a promise; the request pending until the body is sent, its framing a Content-Length
{
  const payload = Buffer.alloc(64 << 20, "x");
  let parked: any;
  const ended = Promise.withResolvers<void>();
  using server = Bun.serve({
    port: 0, hostname: "127.0.0.1", idleTimeout: 0,
    fetch: () => new Response(new ReadableStream({ type: "direct", async pull(c: any) { c.write(payload); parked = c.end(); ended.resolve(); await new Promise(() => {}); } } as any, { highWaterMark: payload.length + 1 })),
  });
  const got = Promise.withResolvers<string>();
  let head = "", body = -1;
  const s = connect(server.port, "127.0.0.1", () => { s.write("GET / HTTP/1.1\r\nHost: x\r\n\r\n"); s.pause(); });
  s.on("data", d => {
    if (body < 0) { head += d.toString("latin1"); const i = head.indexOf("\r\n\r\n"); if (i < 0) return; body = head.length - i - 4; head = head.slice(0, i); }
    else body += d.length;
    if (body >= payload.length) got.resolve(framing(head + "\r\n\r\n") + " " + body);
  });
  await ended.promise;
  const pending = server.pendingRequests;
  s.resume();
  say("end() parked:", parked instanceof Promise, "pending", pending, "then", await got.promise);
  s.destroy();
}

// the client went away: the cancel's and the signal's reason
{
  const cancelled = Promise.withResolvers<any>();
  let signal: AbortSignal;
  using server = Bun.serve({
    port: 0, hostname: "127.0.0.1", idleTimeout: 0,
    fetch(req) {
      signal = req.signal;
      return new Response(new ReadableStream({ type: "direct", async pull(c: any) { c.write("partial"); await c.flush(); await new Promise(() => {}); }, cancel: (r: any) => cancelled.resolve(r) } as any));
    },
  });
  const s = connect(server.port, "127.0.0.1", () => s.write("GET / HTTP/1.1\r\nHost: x\r\n\r\n"));
  s.on("error", () => {});
  await new Promise(r => s.once("data", r));
  s.destroy();
  const r = await cancelled.promise;
  say("cancel reason:", r?.name, r?.message, "| signal:", signal!.reason?.name, signal!.reason?.message);
}

// requestIP() once the response completed
{
  let request: any;
  using server = Bun.serve({ port: 0, hostname: "127.0.0.1", fetch(req, srv) { request = req; say("requestIP in the handler:", srv.requestIP(req)?.address); return new Response("ok"); } });
  await (await fetch(server.url)).text();
  say("requestIP after the response:", JSON.stringify(server.requestIP(request)));
}

// a stream's writes of one tick go out together
{
  const received = Promise.withResolvers<void>();
  using server = Bun.serve({
    port: 0, hostname: "127.0.0.1",
    fetch: () => new Response({ async *[Symbol.asyncIterator]() { yield "one\n"; yield Buffer.from("two\n"); await received.promise; yield "three\n"; } } as any),
  });
  const chunks: string[] = [];
  for await (const c of (await fetch(server.url)).body!) { chunks.push(Buffer.from(c).toString()); received.resolve(); }
  say("chunks:", JSON.stringify(chunks));
}

// joined Content-Length fields, and fetch's request target
{
  using server = Bun.serve({
    port: 0, hostname: "127.0.0.1",
    fetch: req => new URL(req.url).pathname === "/cl" ? new Response(null, { headers: [["Content-Length", "1"], ["Content-Length", "2"]] }) : new Response(new URL(req.url).pathname),
  });
  const reply = await raw(server.port, "HEAD /cl HTTP/1.1\r\nHost: x\r\nConnection: close\r\n\r\n");
  say("joined Content-Length:", /content-length: (.*)\r\n/i.exec(reply)?.[1]);
  say("the target of the server's URL and /p:", await (await fetch(server.url + "/p")).text());
}

// a whole response written beside the program: a graceful stop waits for it while the client is paused (the client paused before
// it asks, the stop once the handler has the request; 64 MiB, more than the loopback's socket buffers can hold, Linux's at most
// 32 MiB to read and 4 MiB to write: the response is in flight whatever the load)
{
  writeFileSync("/tmp/big.bin", Buffer.alloc(64 << 20, "x"));
  const handled = Promise.withResolvers<void>();
  const server = Bun.serve({ port: 0, hostname: "127.0.0.1", idleTimeout: 255, fetch: () => { handled.resolve(); return new Response(Bun.file("/tmp/big.bin")); } });
  let bytes = 0, closed = false;
  const c = connect(server.port, "127.0.0.1", () => { c.pause(); c.write("GET / HTTP/1.1\r\nHost: x\r\n\r\n"); });
  c.on("data", d => { bytes += d.length; });
  c.on("close", () => (closed = true));
  await handled.promise;
  let resolved = false;
  const stopped = server.stop(false).then(() => (resolved = true));
  await later();
  const early = resolved;
  c.resume();
  while (!closed) await later();
  await stopped;
  say("graceful stop:", "resolved early", early, "then", resolved, "all bytes", bytes > 64 << 20);
}

// TLS: the peer's certificate, upgradeTLS, node:tls over a Duplex
{
  const credentials = { key: validKey, cert: validCert };
  const reply = (who: string) => `HTTP/1.1 200 OK\r\nContent-Length: ${who.length}\r\nConnection: close\r\n\r\n${who}`;
  const peer = (s: any) => s.getPeerCertificate()?.subject?.CN ?? "anonymous";
  const handlers = { data(s: any) { s.end(reply(peer(s))); }, error() {} };
  function ask(port: number, client: any): Promise<string> {
    const { promise, resolve } = Promise.withResolvers<string>();
    let got = "";
    Bun.connect({
      hostname: "127.0.0.1", port, tls: { rejectUnauthorized: false, ...client },
      socket: { handshake: s => void s.write("GET / HTTP/1.1\r\n\r\n"), data: (_s, d) => void (got += d), close: () => resolve(got ? got.split("\r\n\r\n")[1] : "refused"), error() {} },
    });
    return promise;
  }
  const policy = { ...credentials, requestCert: true, rejectUnauthorized: false };
  const listener = Bun.listen({ port: 0, hostname: "127.0.0.1", tls: policy, socket: handlers });
  const upgrade = (o: any) => Bun.listen({ port: 0, hostname: "127.0.0.1", socket: { data(r: any, initialData: any) { r.upgradeTLS({ isServer: true, initialData, socket: handlers, ...o }); }, error() {} } });
  const withTls = upgrade({ tls: policy });
  const withContext = upgrade({ secureContext: tls.createSecureContext(policy).context });
  class Over extends Duplex {
    constructor(private s: any) { super(); s.on("data", (d: any) => this.push(d)); s.on("end", () => this.push(null)); s.on("close", () => this.destroy()); s.on("error", () => {}); }
    _read() {}
    _write(c: any, e: any, cb: any) { this.s.write(c, e, cb); }
    _final(cb: any) { this.s.end(cb); }
  }
  const tserver = tls.createServer(policy, s => { s.on("error", () => {}); s.once("data", () => s.end(reply(peer(s)))); });
  const { createServer } = await import("node:net");
  const overDuplex = createServer(r => tserver.emit("connection", new Over(r)));
  await new Promise<void>(r => overDuplex.listen(0, "127.0.0.1", () => r()));
  for (const [kind, port] of [["Bun.listen", listener.port], ["upgradeTLS tls", withTls.port], ["upgradeTLS secureContext", withContext.port], ["tls.Server over a Duplex", (overDuplex.address() as any).port]] as const) {
    say(kind + ":", await ask(port, {}), "|", await ask(port, credentials));
  }
  listener.stop(true);
  withTls.stop(true);
  withContext.stop(true);
  overDuplex.close();
}


// round 2: TLS's graceful stop, a TLS socket over a socket, sessions, sigalgs
{
  // ten TLS clients, every handshake done before any asks; the first's request stops the server, the others ask after the stop:
  // each connection still to answer a request is answered once, then closed (sequenced on signals, no timing)
  let stopped: any;
  const stopCalled = Promise.withResolvers<void>();
  const server = Bun.serve({ port: 0, hostname: "127.0.0.1", tls: { key: validKey, cert: validCert }, idleTimeout: 255,
    fetch() { if (!stopped) { stopped = server.stop(); stopCalled.resolve(); } return new Response("ok"); } });
  const answers: number[] = Array(10).fill(0);
  const shaken: PromiseWithResolvers<any>[] = Array.from({ length: 10 }, () => Promise.withResolvers<any>());
  const closed = Array.from({ length: 10 }, (_, i) => new Promise<void>(done => {
    let buf = "";
    Bun.connect({ hostname: "127.0.0.1", port: server.port, tls: { rejectUnauthorized: false }, socket: {
      handshake: s => shaken[i].resolve(s),
      data(s, d) { buf += d.toString("latin1"); while (buf.includes("\r\n\r\nok")) { buf = buf.slice(buf.indexOf("\r\n\r\nok") + 6); if (++answers[i] < 3) s.write("GET / HTTP/1.1\r\nHost: x\r\n\r\n"); else s.end(); } },
      close: () => done(), error() {}, connectError: () => done() } }).catch(() => done());
  }));
  const sockets = await Promise.all(shaken.map(p => p.promise));
  sockets[0].write("GET / HTTP/1.1\r\nHost: x\r\n\r\n");
  await stopCalled.promise;
  for (const s of sockets.slice(1)) s.write("GET / HTTP/1.1\r\nHost: x\r\n\r\n");
  await Promise.all(closed);
  await stopped;
  say("graceful stop of TLS connections:", answers.join(""));
}
{
  // a server that asks for a certificate the clients do not have: each client's TLS socket over a socket closes (sixteen at once)
  const server = Bun.serve({ port: 0, hostname: "127.0.0.1", tls: { key: validKey, cert: validCert, ca: validCert, requestCert: true, rejectUnauthorized: true }, fetch: () => new Response("ok") });
  const raws = Array.from({ length: 16 }, () => connect(server.port, "127.0.0.1"));
  for (const raw of raws) raw.on("error", () => {});
  await Promise.all(raws.map(raw => new Promise(r => raw.once("connect", r))));
  const outcomes = await Promise.all(raws.map(raw => new Promise<string>(resolve => {
    // the first handshake stops the server (gracefully: the others finish theirs), so the sockets alone hold the loop
    const t = tls.connect({ socket: raw, rejectUnauthorized: false, maxVersion: "TLSv1.3", minVersion: "TLSv1.3" }, () => {
      server.stop();
      t.write("GET / HTTP/1.1\r\nHost: x\r\n\r\n");
    });
    t.on("error", () => {});
    // a timer the loop could go to while a socket's last records wait to be read
    const timer = setTimeout(() => resolve("open"), 5000);
    t.on("close", () => { clearTimeout(timer); resolve("closed"); });
  })));
  say("TLS sockets over sockets after their peer's alert:", outcomes.filter(o => o === "closed").length, "of 16 closed");
}
{
  // two identities: the client's sigalgs picks; a session resumed
  using server = Bun.serve({ port: 0, hostname: "127.0.0.1", tls: { key: [rsaKey, validKey], cert: [rsaCert, validCert] }, fetch: () => new Response("ok") });
  const hello = (o: any) => new Promise<any>(resolve => {
    let session: any;
    const t = tls.connect({ port: server.port, host: "127.0.0.1", rejectUnauthorized: false, ...o }, () => {
      const cn = t.getPeerCertificate().subject.CN;
      t.write("GET / HTTP/1.1\r\nHost: x\r\nConnection: close\r\n\r\n");
      t.on("close", () => resolve({ cn, session, reused: t.isSessionReused() }));
    });
    t.on("session", (b: any) => (session ??= b));
    t.on("data", () => {});
    t.on("error", (e: any) => resolve({ cn: e.code }));
  });
  say("sigalgs rsa_pss_rsae_sha256:", (await hello({ sigalgs: "rsa_pss_rsae_sha256" })).cn);
  say("sigalgs ecdsa_secp256r1_sha256:", (await hello({ sigalgs: "ecdsa_secp256r1_sha256" })).cn);
  const first = await hello({});
  say("session:", Buffer.isBuffer(first.session), "resumed:", (await hello({ session: first.session })).reused);
}
{
  const u = process.cpuUsage(), d = process.cpuUsage(u);
  let thrown = "";
  try { process.cpuUsage(1 as any); } catch (e: any) { thrown = e.code + ": " + e.message; }
  let range = "";
  try { process.cpuUsage({ user: -1, system: 0 }); } catch (e: any) { range = e.code + ": " + e.message; }
  say("cpuUsage:", typeof u.user, typeof u.system, d.user >= 0 && d.system >= 0, "|", thrown, "|", range);
  const s = new ReadableStream({ pull() {} });
  const r = new Request("http://x/", { method: "POST", body: s, duplex: "half" } as any);
  say("inspect(Request):", Bun.inspect(r).replace(/\n/g, " "));
}

console.log(out.join("\n"));
// a control's fault can leave a socket open (a graceful stop closing TLS connections mid-handshake): the statement is out, the
// run is over
process.exit(0);
