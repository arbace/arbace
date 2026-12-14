// HTTP/2 refused promptly (doc/js/SPEC.md §17.4, JSS81 (a); Bun's fetch-http2-client tests, JS11.4's last round): a request that pins
// HTTP/2 (protocol "http2") over https connects once to learn what the server speaks and is refused, never left hanging: requests
// to one origin that come while that connect is in flight wait on it and settle with its answer; one aborted leaves its wait at
// once (AbortError); the leader aborted hands the connect to the first waiter that is still there (a second connection) and
// an abort of that waiter settles it too; a refused connection fails them all alike. Over http it is refused before any connection.
// Each outcome is printed with whether it settled within the bound. The certificate: the TLS sample's (test/js/bun-serve/tls).
import net from "node:net";
import tls from "node:tls";
import { once } from "node:events";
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



const BOUND = 3000;
const settle = (p: Promise<any>, label: string) =>
  Promise.race([p.then(() => "resolved", (e: any) => (typeof e?.code === "string" ? e.code : e?.name) || String(e)), new Promise(r => setTimeout(() => r("HUNG"), BOUND))]).then(v => `${label}: ${v}`);
const pin = (url: string, extra: any = {}) => fetch(url, { protocol: "http2", tls: { ca: validCert }, ...extra });
const listenOn = async (server: any) => { server.listen(0, "127.0.0.1"); await once(server, "listening"); return server.address().port as number; };

// a server that takes h2 by ALPN: the leader and every waiter are refused by name
{
  let conns = 0;
  const server = tls.createServer({ key: validKey, cert: validCert, ALPNProtocols: ["h2"] }, s => { s.on("error", () => {}); s.resume(); });
  server.on("secureConnection", () => conns++);
  server.on("tlsClientError", () => {});
  const port = await listenOn(server);
  const url = `https://127.0.0.1:${port}/`;
  const all = await Promise.all([settle(pin(url), "leader"), settle(pin(url), "waiter 1"), settle(pin(url), "waiter 2")]);
  await Bun.sleep(100);
  console.log("h2 server:", all.join(" | "), "| connections", conns);
  server.close();
}
// a server that takes http/1.1 only: HTTP2Unsupported for all, one connection
{
  const server = tls.createServer({ key: validKey, cert: validCert, ALPNProtocols: ["http/1.1"] }, s => { s.on("error", () => {}); s.resume(); });
  server.on("tlsClientError", () => {});
  const port = await listenOn(server);
  const url = `https://127.0.0.1:${port}/`;
  const all = await Promise.all([settle(pin(url), "leader"), settle(pin(url), "waiter")]);
  console.log("h1 server:", all.join(" | "));
  server.close();
}
// a server that never speaks TLS: the handshake stays open; a waiter aborted leaves at once
{
  let conns = 0;
  const { promise: accepted, resolve } = Promise.withResolvers<void>();
  const server = net.createServer(s => { conns++; s.on("error", () => {}); s.resume(); resolve(); });
  const port = await listenOn(server);
  const url = `https://127.0.0.1:${port}/`;
  const leaderAc = new AbortController();
  const leader = settle(pin(url, { signal: leaderAc.signal }), "leader");
  const ac = new AbortController();
  const waiter = settle(pin(url, { signal: ac.signal }), "waiter");
  await accepted;
  await Bun.sleep(100);
  const coalesced = conns;
  ac.abort();
  console.log("aborted waiter:", await waiter, "| connections", coalesced);
  // the leader aborted, the waiters left: the connect goes to nobody, a new request is the leader of another
  const w2Ac = new AbortController();
  const w2 = settle(pin(url, { signal: w2Ac.signal }), "waiter 2");
  await Bun.sleep(50);
  leaderAc.abort();
  console.log("aborted leader:", await leader);
  await Bun.sleep(100);
  console.log("waiter 2 took over:", conns - coalesced, "more connection");
  w2Ac.abort();
  console.log("then aborted:", await w2);
  server.close();
}
// a refused connection fails the leader and the waiter alike
{
  const probe = net.createServer();
  const port = await listenOn(probe);
  probe.close();
  await once(probe, "close");
  const url = `https://127.0.0.1:${port}/`;
  const all = await Promise.all([settle(pin(url), "leader"), settle(pin(url), "waiter")]);
  console.log("refused:", all.join(" | "));
}
// over http: refused before any connection
{
  let conns = 0;
  const server = net.createServer(s => { conns++; s.destroy(); });
  const port = await listenOn(server);
  console.log("http:", await settle(fetch(`http://127.0.0.1:${port}/`, { protocol: "http2" }), "pinned"), "| connections", conns);
  server.close();
}
