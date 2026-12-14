// node:tls (doc/js/SPEC.md §17's JS10.11, JS10.15): rootCertificates, Mozilla's roots as Go's x509roots bundle carries them
// (frozen, PEM without a trailing newline), the defaults; since JS10.15 its sockets and servers over node:net (a TLS server
// and client on the loopback: secureConnection and secureConnect, authorized, the protocol, the peer's certificate, data
// both ways), the client's refusals (a certificate it does not trust, a name the certificate does not hold),
// checkServerIdentity's verdicts, createSecureContext, TLS over a socket given as socket, node:https's server and get, and
// node:crypto's X509Certificate. The certificate: serve/tls's, self-signed ECDSA P-256 for localhost, 127.0.0.1 and ::1,
// made for these samples by Go's crypto/x509.
import tls from "node:tls";
import net from "node:net";
import https from "node:https";
import { X509Certificate } from "node:crypto";
import { createRequire } from "node:module";
const roots = tls.rootCertificates;
console.log(Array.isArray(roots), Object.isFrozen(roots), roots.length > 100, roots === tls.rootCertificates);
console.log(roots.every(p => p.startsWith("-----BEGIN CERTIFICATE-----\n") && p.endsWith("\n-----END CERTIFICATE-----")));
console.log(new Set(roots).size === roots.length);
console.log(tls.DEFAULT_MIN_VERSION, tls.DEFAULT_MAX_VERSION, tls.DEFAULT_ECDH_CURVE, tls.CLIENT_RENEG_LIMIT, tls.CLIENT_RENEG_WINDOW);
console.log(createRequire(import.meta.url)("tls") === tls);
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
const once = (e, name) => new Promise((ok, no) => { e.once(name, ok); if (name !== "error") e.once("error", no); });
const errorOf = s => new Promise(ok => { s.on("error", e => ok(e.code)); s.on("secureConnect", () => { s.destroy(); ok("connected"); }); });

const server = tls.createServer({ key: validKey, cert: validCert }, s => {
  s.on("data", d => s.end("pong:" + d));
});
server.listen(0, "127.0.0.1");
await once(server, "listening");
const port = server.address().port;
const c = tls.connect({ port, host: "localhost", ca: validCert });
await once(c, "secureConnect");
console.log("client", c.encrypted, c.authorized, c.authorizationError, c.getProtocol(), c.getPeerCertificate().subject.CN);
c.write("ping");
let got = "";
c.on("data", d => (got += d));
await once(c, "end");
console.log("reply", got);
console.log("untrusted", await errorOf(tls.connect({ port, host: "localhost" })));
console.log("wrong name", await errorOf(tls.connect({ port, host: "127.0.0.1", servername: "example.com", ca: validCert })));
console.log("not rejected", await errorOf(tls.connect({ port, host: "localhost", rejectUnauthorized: false })));
const raw = net.connect(port, "127.0.0.1");
await once(raw, "connect");
const over = tls.connect({ socket: raw, servername: "localhost", ca: validCert });
await once(over, "secureConnect");
over.write("over");
let got2 = "";
over.on("data", d => (got2 += d));
await once(over, "end");
console.log("over a socket", over.authorized, got2);
server.close();

const cert = { subject: { CN: "x" }, subjectaltname: "DNS:*.example.com, IP Address:127.0.0.1" };
for (const h of ["a.example.com", "a.b.example.com", "example.com", "127.0.0.1", "foo。bar.example.com"]) {
  console.log("checkServerIdentity", h, tls.checkServerIdentity(h, cert)?.code ?? "ok");
}
console.log("context", typeof tls.createSecureContext({ key: validKey, cert: validCert }), tls.getCiphers().includes("tls_aes_128_gcm_sha256"));

const hs = https.createServer({ key: validKey, cert: validCert }, (req, res) => res.end("https " + req.method + " " + req.url));
hs.listen(0, "127.0.0.1");
await once(hs, "listening");
const body = await new Promise((ok, no) => {
  https.get({ host: "localhost", port: hs.address().port, path: "/x", ca: validCert, agent: false }, res => {
    let b = "";
    res.on("data", d => (b += d));
    res.on("end", () => ok(res.statusCode + " " + b));
  }).on("error", no);
});
console.log("https.get", body);
hs.close();

const x = new X509Certificate(validCert);
console.log("x509", x.subject, x.subjectAltName, x.ca, x.checkHost("localhost"), x.checkIP("127.0.0.1"), x.checkIssued(x));
console.log("x509", x.validFrom, x.serialNumber, x.fingerprint256.length, x.verify(x.publicKey));
