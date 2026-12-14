// TLS over Go's crypto/tls (doc/js/SPEC.md §17's JS10.11; Bun's docs/runtime/http/tls.mdx and docs/runtime/networking/fetch.mdx):
// Bun.serve's tls (key and cert), fetch over https: on the loopback with its tls option (ca, rejectUnauthorized, serverName),
// the client's verification named as OpenSSL's results are (a self-signed certificate untrusted, an expired one, a name the
// certificate does not hold), NODE_TLS_REJECT_UNAUTHORIZED=0, a plain request to a TLS server, the keep-alive pool kept apart
// by configuration, the tls option's refusals, and HTTP/3's refusal (§17.4: not provided, never served over TCP in its place).
// The certificates: self-signed ECDSA P-256 for localhost, 127.0.0.1 and ::1, made for this sample by Go's crypto/x509.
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
const expiredCert = `-----BEGIN CERTIFICATE-----
MIIBqTCCAU+gAwIBAgIEXgvhADAKBggqhkjOPQQDAjAYMRYwFAYDVQQDEw1hcmJh
Y2Utc2FtcGxlMB4XDTIwMDEwMTAwMDAwMFoXDTIxMDEwMTAwMDAwMFowGDEWMBQG
A1UEAxMNYXJiYWNlLXNhbXBsZTBZMBMGByqGSM49AgEGCCqGSM49AwEHA0IABN5e
fwX5kgZVNVsUyBQ2EFaxkNjTuhElqtl+gdFNSF/S0PutytXEMCQeyyu5l/vUeliG
+eYOWTctLPBL051XSH+jgYYwgYMwDgYDVR0PAQH/BAQDAgKEMBMGA1UdJQQMMAoG
CCsGAQUFBwMBMA8GA1UdEwEB/wQFMAMBAf8wHQYDVR0OBBYEFLL7bwI4ZzsllJ4m
GMBVp/U0zJvSMCwGA1UdEQQlMCOCCWxvY2FsaG9zdIcEfwAAAYcQAAAAAAAAAAAA
AAAAAAAAATAKBggqhkjOPQQDAgNIADBFAiEAur5W6eDnGYtuS8RUVMXcWgIDzyI9
K6Xbr0eIx/S8SfACIC9GNYVhqfLlYufuPQOjPuEhyZcVaE2blaW3hNUPpe83
-----END CERTIFICATE-----
`;
const expiredKey = `-----BEGIN PRIVATE KEY-----
MIGHAgEAMBMGByqGSM49AgEGCCqGSM49AwEHBG0wawIBAQQgOp1UI9gf87WUvora
WP0INglOkgRr55AD5FarUjtbW7WhRANCAATeXn8F+ZIGVTVbFMgUNhBWsZDY07oR
JarZfoHRTUhf0tD7rcrVxDAkHssruZf71HpYhvnmDlk3LSzwS9OdV0h/
-----END PRIVATE KEY-----
`;
const TRUST = validCert;
const code = async p => { try { await p; return "ok"; } catch (e) { return e.code || e.name; } };
const server = Bun.serve({
  port: 0,
  hostname: "127.0.0.1",
  tls: { key: validKey, cert: validCert },
  fetch(req) { return new Response("hello over " + new URL(req.url).protocol + " " + req.method); },
});
console.log("protocol", server.protocol, server.url.protocol);
const url = server.url.href;
console.log("trusted:", await (await fetch(url, { tls: { ca: TRUST } })).text());
console.log("again (the pool):", await (await fetch(url, { tls: { ca: TRUST } })).text());
console.log("POST:", await (await fetch(url, { method: "POST", body: "x", tls: { ca: [TRUST] } })).text());
console.log("untrusted:", await code(fetch(url)));
try { await fetch(url); } catch (e) { console.log("  message:", e.message); }
console.log("rejectUnauthorized false:", await (await fetch(url, { tls: { rejectUnauthorized: false } })).text());
console.log("then true again:", await code(fetch(url, { tls: { rejectUnauthorized: true } })));
process.env.NODE_TLS_REJECT_UNAUTHORIZED = "0";
console.log("NODE_TLS_REJECT_UNAUTHORIZED=0:", await (await fetch(url)).text());
delete process.env.NODE_TLS_REJECT_UNAUTHORIZED;
console.log("by localhost:", await (await fetch("https://localhost:" + server.port + "/", { tls: { ca: TRUST } })).text());
console.log("serverName not held:", await code(fetch(url, { tls: { ca: TRUST, serverName: "example.com" } })));
console.log("plain http to it:", await code(fetch("http://127.0.0.1:" + server.port + "/")));
const old = Bun.serve({ port: 0, hostname: "127.0.0.1", tls: { key: expiredKey, cert: expiredCert }, fetch: () => new Response("old") });
console.log("expired:", await code(fetch(old.url, { tls: { ca: expiredCert } })));
old.stop(true);
for (const bad of [1, "string", true]) {
  try { Bun.serve({ port: 0, tls: bad, fetch: () => new Response("") }).stop(true); console.log("tls", bad, "taken"); }
  catch (e) { console.log("tls", JSON.stringify(bad), "refused:", e.message); }
}
const plain = Bun.serve({ port: 0, hostname: "127.0.0.1", tls: null, fetch: () => new Response("plain") });
console.log("tls null:", plain.protocol, await (await fetch(plain.url)).text());
plain.stop(true);
try { Bun.serve({ port: 0, tls: { key: validKey, cert: validCert }, http3: true, fetch: () => new Response("") }); }
catch (e) { console.log("http3 server:", e.message); }
console.log("http3 fetch:", await code(fetch(url, { protocol: "http3", tls: { ca: TRUST } })));
server.stop(true);
