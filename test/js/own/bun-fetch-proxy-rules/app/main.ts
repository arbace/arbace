// JS11.4: which proxy fetch takes from the environment, and how it reads the variables (proxy.test.ts, whose imports of npm's axios
// keep it from loading): a login as it is written (an empty user, a domain account), a proxy of a kind fetch cannot speak to, what
// NO_PROXY exempts (names, addresses, blocks, ports), an https proxy named otherwise than by its address, a CA that does not parse.
import net from "node:net";
import tls from "node:tls";

// the TLS sample's certificate (test/js/bun-serve/tls), self-signed for localhost, 127.0.0.1 and ::1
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

const env = process.env as Record<string, string>;
const only = (vars: Record<string, string>) => {
  for (const k of Object.keys(env)) if (/_proxy$/i.test(k)) delete env[k];
  Object.assign(env, vars);
};
const origin = Bun.serve({ port: 0, hostname: "127.0.0.1", fetch: () => new Response("origin") });
let login = "none";
const proxy = Bun.serve({
  port: 0,
  hostname: "127.0.0.1",
  fetch(req) {
    const a = req.headers.get("proxy-authorization");
    login = a ? atob(a.slice(6)) : "none";
    return new Response("proxy");
  },
});
const P = "127.0.0.1:" + proxy.port, O = origin.port;
const get = (host = "127.0.0.1", init: any = {}) =>
  fetch("http://" + host + ":" + O + "/", { keepalive: false, ...init }).then(r => r.text(), e => e.code);

console.log("logins");
for (const user of ["", "ann:pw@", ":pw@", "ann@", "ann:@", String.raw`CORP\ann:pw@`, "ann:p%40w@", "ann:p@w@"]) {
  only({ http_proxy: "http://" + user + P });
  console.log(" ", JSON.stringify(user), await get(), login);
}
only({});
console.log("  option", await get("127.0.0.1", { proxy: "http://:pw@" + P }), login);

console.log("variables");
for (const vars of [
  { HTTP_PROXY: P }, { http_proxy: "HTTP://" + P }, { HTTPS_PROXY: P }, { ALL_PROXY: P }, { http_proxy: '""', HTTP_PROXY: P },
  { http_proxy: "socks5://" + P }, { all_proxy: "socks5://" + P }, { http_proxy: "socks5://" + P, NO_PROXY: "127.0.0.0/8" },
] as Record<string, string>[]) {
  only(vars);
  console.log(" ", JSON.stringify(vars).replaceAll(P, "P"), await get());
}

console.log("NO_PROXY");
for (const [list, host] of [
  ["", "localhost"], ["*", "localhost"], ["b.test localhost", "localhost"], ["b.test;localhost", "localhost"], ["LocalHost.", "localhost"],
  ["*.localhost", "localhost"], ["host", "localhost"], ["localhost:" + O, "localhost"], ["localhost:1", "localhost"], ["localhost:", "localhost"],
  ["127.0.0.1", "127.0.0.1"], ["0.0.1", "127.0.0.1"], ["127.1", "127.0.0.1"], ["::ffff:127.0.0.1", "127.0.0.1"],
  ["126.0.0.0/7", "127.0.0.1"], ["128.0.0.0/7", "127.0.0.1"], ["127.0.0.0/33", "127.0.0.1"], ["::/0", "127.0.0.1"], ["0.0.0.0/0", "localhost"],
  ["127.0.0.1:" + O, "127.0.0.1"], ["[::ffff:7f00:1]:" + O, "127.0.0.1"],
]) {
  only({ http_proxy: P, no_proxy: list });
  console.log(" ", JSON.stringify(list.replace(String(O), "PORT")), host, await get(host));
}

console.log("an https proxy's name");
let sni: string | null = null;
const secure = tls.createServer({ key: validKey, cert: validCert, SNICallback: (name, cb) => { sni = name; cb(null, tls.createSecureContext({ key: validKey, cert: validCert })); } }, s => {
  s.on("error", () => {});
  s.once("data", () => s.end("HTTP/1.1 200 OK\r\nContent-Length: 5\r\nConnection: close\r\n\r\nproxy"));
});
await new Promise<void>(r => secure.listen(0, "127.0.0.1", () => r()));
for (const host of ["localhost", "127.0.0.1", "127.0.0.001", "0x7f.1"]) {
  only({ http_proxy: "https://" + host + ":" + (secure.address() as any).port });
  sni = null;
  console.log(" ", host, await get("127.0.0.1", { tls: { ca: validCert } }), sni);
}

console.log("a CA that does not parse");
only({});
const tunnel = net.createServer(s => { s.on("error", () => {}); s.once("data", () => s.write("HTTP/1.1 200 OK\r\n\r\n")); });
await new Promise<void>(r => tunnel.listen(0, "127.0.0.1", () => r()));
const bad = { tls: { ca: "no certificate" } };
const code = (url: string, init: any) => fetch(url, init).then(r => r.status, e => e.code + ", " + e.message + ", cause " + (e.cause instanceof Error));
console.log("  https:", await code("https://127.0.0.1:" + (secure.address() as any).port + "/", bad));
console.log("  through a proxy:", await code("https://origin.invalid/", { ...bad, proxy: "http://127.0.0.1:" + (tunnel.address() as any).port }));
console.log("  http:", await code(String(origin.url), bad));
process.exit(0);
