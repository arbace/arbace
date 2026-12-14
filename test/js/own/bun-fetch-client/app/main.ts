// Bun's fetch client (doc/js/SPEC.md §17.4, JS11.4q; Bun's fetch-args, client-fetch, fetch-redirect and fetch-keepalive tests): the
// errors it rejects with by name (Malformed_HTTP_Response, InvalidContentLength, UnexpectedRedirect, ENOTFOUND for a name that is
// no DNS name), its refusals before a request is made (the URL, the redirect mode, the headers' names, tls, a body on GET, a
// proxy beside a unix socket, in Bun's words), a response's fields read as bytes (Latin-1), an upload that is still going when the
// answer comes (the connection is closed, never pooled: a stalled stream, an explicit Content-Length, bytes left unread by the
// peer on an idle pooled connection) and plain fetch's pool of 64 idle connections (the longest idle closed with a FIN).
import net from "node:net";

type Raw = { port: number; conns: net.Socket[]; recorded: Buffer[]; close(): void };
async function rawServer(onData: (sock: net.Socket, chunk: Buffer, conn: number) => void): Promise<Raw> {
  const conns: net.Socket[] = [];
  const recorded: Buffer[] = [];
  const server = net.createServer(sock => {
    const id = conns.push(sock);
    sock.on("error", () => {});
    sock.on("data", d => {
      recorded.push(d);
      onData(sock, d, id);
    });
  });
  server.listen(0, "127.0.0.1");
  await new Promise(r => server.on("listening", r));
  return { port: (server.address() as net.AddressInfo).port, conns, recorded, close: () => { for (const c of conns) c.destroy(); server.close(); } };
}
const code = async (p: Promise<any>) =>
  p.then(() => "resolved", (e: any) => `${e.code} | ${String(e.message).split("\n")[0].replace(/127\.0\.0\.1:\d+/g, "127.0.0.1:PORT").slice(0, 70)}`);

// the answers the client refuses by name
for (const [label, reply] of [
  ["obs-fold", "HTTP/1.1 200 OK\r\nSet-Cookie: sid=1;\r\n Secure\r\nContent-Length: 2\r\n\r\nok"],
  ["digit separator", "HTTP/1.1 200 OK\r\nContent-Length: 1_0\r\nConnection: close\r\n\r\n0123456789"],
  ["status line", "HTP/9 200 OK\r\nContent-Length: 2\r\n\r\nok"],
  ["location with DEL", "HTTP/1.1 302 Found\r\nLocation: /a\x7fb\r\nContent-Length: 0\r\n\r\n"],
] as const) {
  const s = await rawServer(sock => sock.end(reply));
  console.log(`${label}:`, await code(fetch(`http://127.0.0.1:${s.port}/`).then(r => r.text())));
  s.close();
}

// the fields as bytes: "caf\xe9" and a three-byte UTF-8 dash are four and three characters
{
  const s = await rawServer(sock => sock.end("HTTP/1.1 200 OK\r\nX-One: caf\xe9\r\nX-Two: \xe2\x80\x94\r\nContent-Length: 0\r\n\r\n", "latin1"));
  const r = await fetch(`http://127.0.0.1:${s.port}/`);
  console.log("latin1 fields:", [...r.headers].filter(([k]) => k.startsWith("x-")).map(([k, v]) => k + "=" + [...v].map(c => c.charCodeAt(0)).join(",")).join(" "));
  s.close();
}

// the refusals before a request
{
  const s = await rawServer(() => {});
  const u = `http://127.0.0.1:${s.port}/`;
  const tests: [string, () => Promise<any>][] = [
    ["blank", () => fetch("")],
    ["invalid", () => fetch("not a url")],
    ["gopher", () => fetch("gopher://example.com/")],
    ["blob behind a scheme", () => fetch("blob:http://example.com/id")],
    ["data without a comma", () => fetch("data:text/plain")],
    ["redirect", () => fetch(u, { redirect: "x" as any })],
    ["header name", () => fetch(u, { headers: { "a b": "1" } })],
    ["tls ca", () => fetch(u, { tls: { ca: 123 as any } })],
    ["GET with a body", () => fetch(u, { body: "x".repeat(64) })],
    ["proxy and unix", () => fetch(u, { method: "POST", body: "x", proxy: u, unix: "/tmp/a.sock" })],
  ];
  for (const [label, f] of tests) console.log(`refused ${label}:`, await code(f()));
  console.log("requests made:", s.conns.length);
  s.close();
}

// a redirect with redirect: "error" is refused whether or not it has a Location; a name no resolver takes
{
  const s = await rawServer(sock => sock.end("HTTP/1.1 302 Found\r\nContent-Length: 0\r\n\r\n"));
  console.log("redirect error:", await code(fetch(`http://127.0.0.1:${s.port}/`, { redirect: "error" })));
  s.close();
  const host = "a".repeat(64) + ".com";
  const e: any = await fetch(`http://${host}/`).catch(e => e);
  console.log("dns:", e.name, e.code, e.syscall, e.hostname === host, e.message === `getaddrinfo ENOTFOUND ${host}`);
}

// an answer while the upload goes on: the stream never ends; the next fetch dials again
{
  const s = await rawServer((sock, d) => {
    if (!sock.responded) {
      sock.responded = true;
      sock.write("HTTP/1.1 401 Unauthorized\r\nContent-Length: 0\r\n\r\n");
    } else sock.write("HTTP/1.1 299 Poisoned\r\nContent-Length: 0\r\n\r\n");
  });
  let stall: Promise<never> | undefined;
  const r1 = await fetch(`http://127.0.0.1:${s.port}/`, {
    method: "POST",
    duplex: "half",
    body: new ReadableStream({ pull(c) { if (!stall) { c.enqueue(new TextEncoder().encode("AAAA")); stall = new Promise(() => {}); } return stall; } }),
  });
  const r2 = await fetch(`http://127.0.0.1:${s.port}/`, { headers: { Authorization: "Bearer SECRET" } });
  console.log("early answer:", r1.status, r2.status, "connections", s.conns.length, "leaked", Buffer.concat(s.recorded.slice(0, 1)).toString("latin1").includes("SECRET"));
  s.close();
}

// a stream under the caller's Content-Length goes out as it is, empty chunks and all
{
  let got = Buffer.alloc(0);
  const s = await rawServer((sock, d) => {
    got = Buffer.concat([got, d]);
    if (/(AAAABBBB|\r\n0\r\n\r\n)$/.test(got.toString("latin1"))) sock.end("HTTP/1.1 200 OK\r\nContent-Length: 2\r\nConnection: close\r\n\r\nok");
  });
  const enc = new TextEncoder();
  const res = await fetch(`http://127.0.0.1:${s.port}/`, {
    method: "POST",
    duplex: "half",
    headers: { "content-length": "8" },
    body: new ReadableStream({ start(c) { for (const x of ["AAAA", "", "BBBB"]) c.enqueue(enc.encode(x)); c.close(); } }),
  });
  const raw = got.toString("latin1");
  console.log("content-length stream:", await res.text(), JSON.stringify(raw.slice(raw.indexOf("\r\n\r\n") + 4)), /transfer-encoding/i.test(raw));
  s.close();
}

// bytes an idle pooled connection holds that nobody asked for are not an answer
for (const [label, bytes] of [["stray CRLF", "\r\n"], ["an unsolicited response", "HTTP/1.1 200 OK\r\nContent-Length: 5\r\n\r\nPWNED"]] as const) {
  let idle: net.Socket | undefined;
  const s = await rawServer((sock, d, id) => {
    const body = "c" + id;
    sock.write(`HTTP/1.1 200 OK\r\nContent-Length: ${body.length}\r\n\r\n${body}`);
    idle = sock;
  });
  const bad: string[] = [];
  for (let i = 0; i < 4; i++) {
    const warm = await (await fetch(`http://127.0.0.1:${s.port}/warm`)).text();
    // the bytes reach the client before the next request (on the loopback a flushed write lands within the delay): what is
    // checked is the pool's look at an idle connection, not a race with the server's write
    await new Promise<void>(r => idle!.write(bytes, () => setTimeout(r, 50)));
    const next = await (await fetch(`http://127.0.0.1:${s.port}/next`)).text();
    if (next === warm || !/^c\d+$/.test(next)) bad.push(`${i}: ${warm} ${next}`);
  }
  console.log(`idle with ${label}:`, bad.length === 0 ? "honest" : bad.join("; "));
  s.close();
}

// plain fetch's pool holds 64 idle connections: of 70, six are closed, each with a FIN
{
  const total = 70;
  const outcome = { ended: 0, reset: 0 };
  const waiting: net.Socket[] = [];
  const s = await rawServer((sock, d) => {
    if (sock.seen) return;
    sock.seen = true;
    sock.on("end", () => outcome.ended++);
    sock.on("error", (e: any) => { if (e.code === "ECONNRESET") outcome.reset++; });
    waiting.push(sock);
    if (waiting.length === total) for (const w of waiting) w.write("HTTP/1.1 200 OK\r\nContent-Length: 2\r\n\r\nok");
  });
  const bodies = await Promise.all(Array.from({ length: total }, (_, i) => fetch(`http://127.0.0.1:${s.port}/${i}`).then(r => r.text())));
  for (let i = 0; i < 400 && outcome.ended + outcome.reset < total - 64; i++) await new Promise(r => setTimeout(r, 5));
  console.log("pool of 64:", bodies.every(b => b === "ok"), s.conns.length, outcome.ended, outcome.reset);
  s.close();
}
console.log("done");
process.exit(0);
