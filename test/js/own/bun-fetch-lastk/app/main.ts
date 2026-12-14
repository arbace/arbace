// Bun's fetch client, the last round of JS11.4's HTTP slice (doc/js/SPEC.md §17.4; Bun's body-clone, body-mixin-errors, fetch-args,
// fetch.tls and fetch-http2-client tests): a body over a Bun.file() or its stream (the file's type, read when the body is, a
// failure to read rejecting, a clone teed over a descriptor), the label console.log prints for it, a body that errored while idle,
// fetch of an s3: URL refused as Bun's fetch refuses it, node-fetch and undici as modules, the TLS client's cipher list, SNI (none
// for an address), session resumption by (host, port) and what verification leaves out of the cache, the message of a name that does
// not match, and the cache of 60 custom contexts that closes an evicted one's idle connection. The certificate: the TLS sample's
// (test/js/bun-serve/tls), self-signed ECDSA P-256 for localhost, 127.0.0.1 and ::1.
import tls from "node:tls";
import { mkdtempSync, writeFileSync, unlinkSync, openSync, closeSync } from "node:fs";
import { once } from "node:events";
import { join } from "node:path";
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


const dir = mkdtempSync("/tmp/lastk-");
const page = join(dir, "page.html");
writeFileSync(page, "<p>hi</p>");
const file = () => Bun.file(page);

// a body over Bun.file().stream() keeps the file's type: blob(), a clone's, and the Content-Type a server sends
{
  const r = new Response(file().stream());
  const c = r.clone();
  const [a, b] = await Promise.all([r.blob(), c.blob()]);
  console.log("stream type:", a.type, b.type, await a.text(), await b.text());
  const req = new Request("http://example.com/", { method: "POST", body: file().stream() });
  console.log("request stream type:", (await req.clone().blob()).type, (await req.blob()).type);
  using server = Bun.serve({ port: 0, fetch: () => new Response(file().stream()).clone() });
  const res = await fetch(server.url);
  console.log("served type:", res.headers.get("content-type"), await res.text());
}
// the file is read when its body is: a clone and the original see a file that grew
{
  const p = join(dir, "grow.txt");
  writeFileSync(p, "12345");
  const original = new Response(Bun.file(p));
  const clone = original.clone();
  writeFileSync(p, "123456789");
  console.log("grew:", await original.text(), await clone.text());
}
// what a body cannot read rejects with the file's own error, also in a clone; a descriptor's file is one stream, teed
{
  const codes = async (f: Bun.BunFile) => {
    const o = new Response(f);
    const c = o.clone();
    return (await Promise.allSettled([o.text(), c.text()])).map(x => (x.status === "rejected" ? x.reason?.code : x.status)).join(",");
  };
  console.log("directory:", await codes(Bun.file(dir)));
  const dfd = openSync(dir, "r");
  console.log("directory fd:", await codes(Bun.file(dfd)));
  closeSync(dfd);
  console.log("bad fd:", await codes(Bun.file(1_000_000)));
  const fd = openSync(page, "r");
  console.log("fd teed:", await codes(Bun.file(fd)));
  closeSync(fd);
}
// the label of a Response over a file: its size now, none for a file that is gone
{
  const p = join(dir, "label.txt");
  writeFileSync(p, "12345");
  const clone = new Response(Bun.file(p)).clone();
  writeFileSync(p, "123456789");
  const grew = Bun.inspect(clone).split("\n")[0];
  unlinkSync(p);
  console.log("label:", grew, "|", Bun.inspect(clone).split("\n")[0]);
}
// a body over a stream lists it while it is pending; one that holds an error lists none (Bun.inspect(res).includes("ReadableStream"))
{
  const body = new ReadableStream({ start(c) { c.enqueue(new Uint8Array([1])); } });
  const res = new Response(body);
  console.log("pending stream listed:", Bun.inspect(res).includes("ReadableStream"));
  const failing = new ReadableStream({ start(c) { c.error(new Error("boom")); } });
  console.log("errored stream listed:", Bun.inspect(new Response(failing)).includes("ReadableStream"));
}
// fetch of an s3: URL: Bun's refusals before it signs, then the layer's own by name
{
  const say = async (url: string, init: any) => { try { await fetch(url, init); return "resolved"; } catch (e: any) { return e.message; } };
  console.log("s3 method:", await say("s3://bucket/key", { method: "PATCH", s3: { accessKeyId: "a", secretAccessKey: "b" } }));
  console.log("s3 stream:", await say("s3://bucket/key", { method: "DELETE", body: new ReadableStream() }));
  console.log("s3 parked:", /parked/.test(await say("s3://bucket/key", { method: "GET" })));
}
// node-fetch and undici are modules of Bun's own: fetch behind their names
{
  const nodeFetch = require("node-fetch");
  const undici = require("undici");
  using server = Bun.serve({ port: 0, fetch: () => new Response("ok", { headers: { "x-a": "b" } }) });
  const r1 = await nodeFetch(server.url);
  const r2 = await undici.fetch(server.url);
  const r3 = await undici.request(server.url);
  console.log("modules:", typeof nodeFetch, nodeFetch === nodeFetch.default, await r1.text(), await r2.text(), r3.statusCode, r3.headers["x-a"], await r3.body.text());
}

// the TLS client: a server of node:tls, the sessions it reuses and the names it was asked for
function tlsServer(opts: any, seen: any[]) {
  const server = tls.createServer({ key: validKey, cert: validCert, ...opts }, socket => {
    seen.push({ sni: socket.servername || null, reused: socket.isSessionReused() });
    socket.on("error", () => {});
    socket.once("data", () => socket.end("HTTP/1.1 200 OK\r\nConnection: close\r\nContent-Length: 2\r\n\r\nok"));
  });
  server.on("tlsClientError", () => {});
  return server;
}
const listen = async (server: any) => { server.listen(0, "127.0.0.1"); await once(server, "listening"); return server.address().port as number; };
const get = async (url: string, tlsOpts: any = {}) => { try { return await (await fetch(url, { tls: { ca: validCert, ...tlsOpts } })).text(); } catch (e: any) { return e; } };
{
  // sessions: the second connection to the same (host, port) resumes; another port or another host name does not; none for a
  // name that does not match; none when the program's checkServerIdentity decided
  for (const version of ["TLSv1.2", "TLSv1.3"] as const) {
    const a: any[] = [], b: any[] = [];
    const sa = tlsServer({ minVersion: version, maxVersion: version }, a);
    const sb = tlsServer({ minVersion: version, maxVersion: version }, b);
    const pa = await listen(sa), pb = await listen(sb);
    await get(`https://localhost:${pa}/`);
    await get(`https://localhost:${pa}/`);
    await get(`https://localhost:${pb}/`);
    await get(`https://127.0.0.1:${pa}/`);
    console.log(version, "sessions:", JSON.stringify(a.map(x => x.reused)), JSON.stringify(b.map(x => x.reused)));
    sa.close(); sb.close();
  }
  const seen: any[] = [];
  const server = tlsServer({}, seen);
  const port = await listen(server);
  await get(`https://localhost:${port}/`, { checkServerIdentity: () => undefined });
  await get(`https://localhost:${port}/`);
  console.log("checkServerIdentity not cached:", JSON.stringify(seen.map(x => x.reused)));
  const mismatch = await get(`https://localhost:${port}/`, { serverName: "wrong.example" });
  console.log("mismatch:", mismatch.code, mismatch.message);
  server.close();
}
{
  // SNI: the URL host, none for an address
  const seen: any[] = [];
  const server = tlsServer({}, seen);
  const port = await listen(server);
  await get(`https://localhost:${port}/`);
  await get(`https://127.0.0.1:${port}/`);
  console.log("sni:", JSON.stringify(seen.map(x => x.sni)));
  server.close();
}
{
  // ciphers: the list restricts the suites the client offers (TLS 1.2), the server's the ones it accepts
  const seen: any[] = [];
  const server = tlsServer({ ciphers: "ECDHE-ECDSA-AES128-GCM-SHA256", maxVersion: "TLSv1.2" }, seen);
  const port = await listen(server);
  const ok = await get(`https://127.0.0.1:${port}/`, { ciphers: "ECDHE-ECDSA-AES128-GCM-SHA256" });
  const bad = await get(`https://127.0.0.1:${port}/`, { ciphers: "ECDHE-ECDSA-AES256-GCM-SHA384" });
  console.log("ciphers:", ok, bad instanceof Error, seen.length);
  server.close();
}
{
  // sixty custom contexts are kept: past them the least recently used is evicted, and its idle connection closes once no request holds it
  const sockets: any[] = [];
  let busySocket: any;
  const server = tls.createServer({ key: validKey, cert: validCert, ALPNProtocols: ["http/1.1"] }, socket => {
    sockets.push(socket);
    socket.on("error", () => {});
    let request = "";
    socket.on("data", chunk => {
      request += chunk;
      if (!request.endsWith("\r\n\r\n")) return;
      if (request.startsWith("GET /hold ")) {
        busySocket = socket;
        socket.write("HTTP/1.1 200 OK\r\nTransfer-Encoding: chunked\r\n\r\n5\r\nchunk\r\n");
      } else socket.write("HTTP/1.1 200 OK\r\nContent-Length: 2\r\n\r\nok");
      request = "";
    });
  });
  const port = await listen(server);
  const url = `https://localhost:${port}`;
  const own = { ca: validCert, serverName: "localhost" };
  const busy = await fetch(url + "/hold", { tls: own });
  const reader = busy.body!.getReader();
  await reader.read();
  await (await fetch(url, { tls: own })).text();
  const idle = sockets[1];
  const idleClosed = new Promise(resolve => idle.once("close", resolve));
  await Promise.all(Array.from({ length: 61 }, (_, i) => fetch(url, { tls: { serverName: `evict-${i}.test`, rejectUnauthorized: false } }).then(r => r.text())));
  console.log("evicted, busy holds it:", idle.destroyed);
  busySocket.write("0\r\n\r\n");
  while (!(await reader.read()).done);
  await idleClosed;
  console.log("evicted, freed:", idle.destroyed);
  for (const s of sockets) s.destroy();
  server.close();
}
