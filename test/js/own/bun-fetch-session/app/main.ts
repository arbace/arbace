// Bun.FetchSession, wss:, a client's hang-up and the leftovers of fetch and Bun.serve (doc/js/SPEC.md §17.4, JS11.4m; Bun's
// fetch.mdx, "Fetch sessions"): a session's own keep-alive pool (another session and plain fetch never take its connection),
// keepAlive: false, close(), session.fetch bound, the constructor's refusals; the WebSocket client over TLS; a handler whose
// client hangs up sees its request's signal abort and is no longer pending; an async generator function as a body; a "/x/*"
// route that does not take "/x". Connections are counted by the client ports the server sees. The certificate: the TLS
// sample's (test/js/bun-serve/tls), self-signed ECDSA P-256 for localhost, 127.0.0.1 and ::1.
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

const ports = new Set<number>();
const secure = Bun.serve({
  port: 0,
  hostname: "127.0.0.1",
  tls: { cert: validCert, key: validKey },
  fetch(req, srv) {
    if (srv.upgrade(req)) return;
    ports.add(srv.requestIP(req)!.port);
    return new Response("ok");
  },
  websocket: { message(ws, m) { ws.send("echo " + m); } },
});
const url = `https://localhost:${secure.port}/`;
const tls = { ca: validCert };
const get = async (init: any) => (await fetch(url, init)).text();
const count = async (f: () => Promise<unknown>) => { ports.clear(); await f(); return ports.size; };

// a session's pool is its own
using a = new Bun.FetchSession({ tls });
using b = new Bun.FetchSession({ tls });
console.log("one session, three requests:", await count(async () => { for (let i = 0; i < 3; i++) await get({ session: a }); }));
console.log("two sessions and plain fetch:", await count(async () => { await get({ session: a }); await get({ session: b }); await get({ tls }); }));
using lax = new Bun.FetchSession({ tls, keepAlive: false });
console.log("keepAlive false:", await count(async () => { await get({ session: lax }); await get({ session: lax }); }));
console.log("keepalive true over it:", await count(async () => { await get({ session: lax, keepalive: true }); await get({ session: lax, keepalive: true }); }));
console.log("close() between:", await count(async () => { await get({ session: a }); a.close(); await get({ session: a }); }));
console.log("session.fetch:", await a.fetch(url).then(r => r.text()), a.fetch === a.fetch, a.fetch.length, fetch.length);
console.log("not a session:", await fetch(url, { session: {} as any }).catch(e => e.message));
for (const bad of [1, { tls: 1 }, { keepAlive: 1 }, { keepAlive: { maxIdleSockets: 0 } }, { proxy: 8080 }, { unix: "/tmp/s", proxy: "http://p" }]) {
  try { new Bun.FetchSession(bad as any); console.log("constructed"); } catch (e: any) { console.log("refused:", e.code ?? "-", e.message); }
}

// wss:
const ws = new WebSocket(`wss://localhost:${secure.port}/`, { tls } as any);
console.log("wss:", await new Promise(resolve => {
  ws.onopen = () => ws.send("hi");
  ws.onmessage = e => { resolve(e.data); ws.close(); };
  ws.onerror = e => resolve("error " + (e as any).message);
}));

// the client hangs up while the handler works
const entered = Promise.withResolvers<void>();
const abortSeen = Promise.withResolvers<string>();
const plain = Bun.serve({
  port: 0,
  hostname: "127.0.0.1",
  routes: { "/x/*": () => new Response("x below") },
  fetch(req) {
    if (new URL(req.url).pathname !== "/hang") return new Response("fallback " + new URL(req.url).pathname);
    entered.resolve();
    return new Promise(resolve => req.signal.addEventListener("abort", () => { abortSeen.resolve("aborted"); resolve(new Response("late")); }));
  },
});
const ac = new AbortController();
const hung = fetch(plain.url + "hang", { signal: ac.signal }).catch(e => e.name);
await entered.promise;
ac.abort();
console.log("client:", await hung, "| server:", await abortSeen.promise, "| pending:", plain.pendingRequests);

// routes: "/x/*" takes "/x/" and "/x/y", never "/x"
for (const p of ["x", "x/", "x/y"]) {
  const res = await fetch(plain.url + p);
  console.log("route /" + p + ":", await res.text());
}

// an async generator function as a body
console.log("generator body:", await new Response(async function* () { yield "a"; yield new Uint8Array([98]); return "not a chunk"; } as any).text());

await plain.stop(true);
await secure.stop(true);
console.log("done");
