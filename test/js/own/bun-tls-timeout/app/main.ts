// fetch over TLS under AbortSignal.timeout(0) and (1), one after the other: each is over by its signal, long before the server answers
// (fetch-tls-abortsignal-timeout.test.ts asks it within 50 ms of six handshakes at once, at which our speed is on the edge:
// :speed-handshakes; here the limit is wide, so that what is held is the abort). The certificate: the TLS sample's
// (test/js/bun-serve/tls), self-signed ECDSA P-256 for localhost, 127.0.0.1 and ::1.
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

using server = Bun.serve({
  port: 0,
  tls: { cert: validCert, key: validKey },
  async fetch() { await Bun.sleep(3000); return new Response("late"); },
});
for (const ms of [0, 1]) {
  const from = performance.now();
  const said = await fetch(server.url, { tls: { ca: validCert }, signal: AbortSignal.timeout(ms) }).then(r => r.text(), e => e.name);
  const took = performance.now() - from;
  console.log(`timeout(${ms}):`, said, took < 1500 ? "before the server's answer" : took);
}
server.stop(true);
