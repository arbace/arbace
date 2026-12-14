// fetch's proxy (doc/js/SPEC.md §17.4, JS11.4f; Bun's fetch.mdx, "Proxying requests"; RFC 9110 §9.3.6, RFC 9112 §3.2.2,
// §3.2.3): an http origin through an HTTP proxy in the absolute form, an https origin through a CONNECT tunnel (the 200 reply
// split across writes and carrying a Content-Length that a 2xx CONNECT ignores), Proxy-Authorization from the URL's userinfo
// (percent-decoded, Basic) and from the proxy's headers, a refused CONNECT as ERR_PROXY_TUNNEL with the proxy's status and
// headers, an unsupported proxy scheme, HTTP_PROXY with NO_PROXY, and proxy: false. The proxy is node:net's, on the loopback.
// The certificate: the TLS sample's (test/js/bun-serve/tls), self-signed ECDSA P-256 for localhost, 127.0.0.1 and ::1.
import net from "node:net";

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

type Seen = { method: string; target: string; auth: string; extra: string };
const seen: Seen[] = [];
let refuse = 0;
const proxy = net.createServer(client => {
  let head = Buffer.alloc(0);
  let up: net.Socket | undefined;
  client.on("error", () => {});
  client.on("data", async (chunk: Buffer) => {
    if (up) { up.write(chunk); return; }
    head = Buffer.concat([head, chunk]);
    const end = head.indexOf("\r\n\r\n");
    if (end < 0) return;
    const lines = head.subarray(0, end).toString("latin1").split("\r\n");
    const [method, target] = lines[0].split(" ");
    const h: Record<string, string> = {};
    for (const l of lines.slice(1)) { const i = l.indexOf(":"); h[l.slice(0, i).trim().toLowerCase()] = l.slice(i + 1).trim(); }
    seen.push({ method, target, auth: h["proxy-authorization"] ?? "-", extra: h["x-proxy-note"] ?? "-" });
    if (method === "CONNECT" && refuse) {
      client.end("HTTP/1.1 " + refuse + " Proxy Authentication Required\r\nProxy-Authenticate: Basic realm=\"own\"\r\nContent-Length: 4\r\nConnection: close\r\n\r\nnope");
      return;
    }
    const rest = head.subarray(end + 4);
    let host: string, port: number;
    if (method === "CONNECT") { const c = target.lastIndexOf(":"); host = target.slice(0, c); port = +target.slice(c + 1); }
    else { const u = new URL(target); host = u.hostname; port = +u.port; }
    up = net.connect(port, host === "localhost" ? "127.0.0.1" : host);
    up.on("error", () => client.destroy());
    up.on("data", d => client.write(d));
    up.on("end", () => client.end());
    client.on("end", () => up!.end());
    if (method === "CONNECT") {
      // the 200 reply in three writes, with a Content-Length that a 2xx CONNECT ignores
      const reply = "HTTP/1.1 200 Connection Established\r\nContent-Length: 12\r\n\r\n";
      for (const part of [reply.slice(0, 9), reply.slice(9, 30), reply.slice(30)]) {
        client.write(part);
        await new Promise(r => setTimeout(r, 5));
      }
      if (rest.length) up.write(rest);
    } else {
      const u = new URL(target);
      const fields = lines.slice(1).filter(l => !/^proxy-/i.test(l));
      up.write(method + " " + u.pathname + u.search + " HTTP/1.1\r\n" + fields.join("\r\n") + "\r\n\r\n");
      if (rest.length) up.write(rest);
    }
  });
});
await new Promise<void>(r => proxy.listen(0, "127.0.0.1", () => r()));
const proxyURL = "http://127.0.0.1:" + (proxy.address() as net.AddressInfo).port;

const plain = Bun.serve({ port: 0, hostname: "127.0.0.1", fetch: req => new Response("plain " + new URL(req.url).pathname) });
const secure = Bun.serve({
  port: 0, hostname: "127.0.0.1", tls: { cert: validCert, key: validKey },
  fetch: req => new Response("secure " + new URL(req.url).pathname),
});
const tlsOpt = { ca: validCert };
const last = () => { const s = seen[seen.length - 1]; return s ? s.method + " " + s.target.replace(/\d{4,5}/, "PORT") + " " + s.auth + " " + s.extra : "none"; };
const show = async (name: string, p: Promise<Response>) => {
  const before = seen.length;
  try {
    const r = await p;
    console.log(name + ": " + r.status + " " + (await r.text()) + " | proxied " + (seen.length - before) + " | " + (seen.length > before ? last() : "-"));
  } catch (e: any) {
    console.log(name + ": rejected " + e.code + (e.status ? " " + e.status + " " + e.statusText + " " + e.headers.get("proxy-authenticate") : "") + " | proxied " + (seen.length - before));
  }
};

await show("http origin", fetch("http://127.0.0.1:" + plain.port + "/a?b=1", { proxy: "http://al%20ice:p%40ss@127.0.0.1:" + (proxy.address() as net.AddressInfo).port, keepalive: false }));
await show("https origin", fetch("https://localhost:" + secure.port + "/c", { proxy: proxyURL, tls: tlsOpt, keepalive: false }));
await show("https origin, headers", fetch("https://127.0.0.1:" + secure.port + "/d", {
  proxy: { url: proxyURL, headers: { "Proxy-Authorization": "Bearer t0ken", "X-Proxy-Note": "hi" } }, tls: tlsOpt, keepalive: false,
}));
refuse = 407;
await show("refused CONNECT", fetch("https://127.0.0.1:" + secure.port + "/e", { proxy: proxyURL, tls: tlsOpt, keepalive: false }));
refuse = 0;
await show("socks5 proxy", fetch("http://127.0.0.1:" + plain.port + "/f", { proxy: "socks5://127.0.0.1:1" }));
await show("invalid proxy", fetch("http://127.0.0.1:" + plain.port + "/f", { proxy: "not a url" }));
process.env.HTTP_PROXY = proxyURL;
await show("HTTP_PROXY", fetch("http://127.0.0.1:" + plain.port + "/g", { keepalive: false }));
process.env.NO_PROXY = "localhost, 127.0.0.0/8";
await show("NO_PROXY", fetch("http://127.0.0.1:" + plain.port + "/h", { keepalive: false }));
await show("NO_PROXY, respectNoProxy false", fetch("http://127.0.0.1:" + plain.port + "/i", { proxy: { url: proxyURL, respectNoProxy: false }, keepalive: false }));
delete process.env.NO_PROXY;
await show("proxy false", fetch("http://127.0.0.1:" + plain.port + "/j", { proxy: false, keepalive: false }));
delete process.env.HTTP_PROXY;
plain.stop(true);
secure.stop(true);
proxy.close();
console.log("done");
