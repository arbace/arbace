// HTTP/2 refused by name (doc/js/SPEC.md §17.4, JS11.4c; the user parked HTTP/2, HTTP/3 and QUIC, JSS81 (a)): Bun.serve's
// http2 and fetch's protocol "http2" over http: refuse at once (ERR_BUILTIN_NOT_PROVIDED, "(parked: §17.4, HTTP/2)"); over https it connects once and the answer is the refusal (HTTP2Unsupported for a server that takes http/1.1; JS11.4 K3);
// BUN_FEATURE_FLAG_EXPERIMENTAL_HTTP2_CLIENT offers h2 by ALPN: a server that takes it meets the refusal, a server that takes
// http/1.1 (Bun.serve's TLS) and a plain http: URL are spoken to over HTTP/1.1, and protocol "http1.1" pins HTTP/1.1.
// The certificate: the TLS sample's (test/js/bun-serve/tls), self-signed ECDSA P-256 for localhost, 127.0.0.1 and ::1.
import tls from "node:tls";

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

const parked = (e: any) => e.code + " " + /\(parked: §17\.4, HTTP\/2\)/.test(String(e.message));
const show = async (p: Promise<Response>) => {
  try {
    const r = await p;
    return "ok " + r.status + " " + (await r.text());
  } catch (e) {
    return "rejected " + parked(e);
  }
};

try {
  Bun.serve({ port: 0, http2: true, fetch: () => new Response("x") });
  console.log("serve http2: served");
} catch (e) {
  console.log("serve http2: threw", parked(e));
}
// HTTP/1.1 switched off with nothing in its place is the caller's error, not the parked protocol's
for (const opts of [{ http1: false }, { http1: false, http2: true }]) {
  try {
    Bun.serve({ port: 0, ...opts, fetch: () => new Response("x") } as any);
    console.log("serve", JSON.stringify(opts) + ": served");
  } catch (e) {
    console.log("serve", JSON.stringify(opts) + ":", (e as any).code === "ERR_BUILTIN_NOT_PROVIDED" ? "parked" : String(e));
  }
}
const plain = Bun.serve({ port: 0, hostname: "127.0.0.1", fetch: () => new Response("h1") });
const secure = Bun.serve({ port: 0, hostname: "127.0.0.1", tls: { key: validKey, cert: validCert }, fetch: () => new Response("h1 over tls") });
console.log("protocol http2:", await show(fetch(plain.url, { protocol: "http2" } as any)));
console.log("protocol h2:", await show(fetch(secure.url, { protocol: "h2", tls: { ca: validCert } } as any)));
console.log("protocol http1.1:", await show(fetch(plain.url, { protocol: "http1.1" } as any)));
console.log("no flag, tls:", await show(fetch(secure.url, { tls: { ca: validCert } })));

process.env.BUN_FEATURE_FLAG_EXPERIMENTAL_HTTP2_CLIENT = "1";
console.log("flag, plain http:", await show(fetch(plain.url)));
console.log("flag, server takes http/1.1:", await show(fetch(secure.url, { tls: { ca: validCert } })));
// the server that takes only h2 (node:tls, ALPNProtocols); the program exits by process.exit, as node:tls's server side keeps
// the refused connections' sockets (pending beyond this slice)
// (a client that spoke HTTP/1.1 to it would wait for an answer: the timeout bounds the negative control's run)
const h2only = tls.createServer({ key: validKey, cert: validCert, ALPNProtocols: ["h2"] }, s => {
  s.on("error", () => {});
});
await new Promise<void>(r => h2only.listen(0, "127.0.0.1", () => r()));
const h2url = "https://127.0.0.1:" + (h2only.address() as any).port + "/";
console.log("flag, server takes h2:", await show(fetch(h2url, { tls: { ca: validCert }, signal: AbortSignal.timeout(5000) })));
console.log("flag, server takes h2, again:", await show(fetch(h2url, { tls: { ca: validCert }, signal: AbortSignal.timeout(5000) })));
h2only.close();
plain.stop(true);
secure.stop(true);
console.log("done");
process.exit(0);
