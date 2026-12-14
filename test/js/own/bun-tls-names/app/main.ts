// The TLS client's name check (JS11.4 QC, Bun's fetch.tls.wildcard.test.ts): fetch, tls.checkServerIdentity and
// X509Certificate#checkHost against self-signed certificates made here. fetch and checkServerIdentity match as Node's
// lib/tls.js check() with Bun's rules beyond it (a host outside letters, digits, "-", "_" and "." matches nothing, a non-ASCII
// host on its UTS #46 ASCII form, "*" never an empty label, the CN only without a dNSName, an IP host by its address alone);
// checkHost as OpenSSL's X509_check_host. Both directions: the names a certificate holds are accepted, every other refused.
import crypto from "node:crypto";
import tls from "node:tls";
import { once } from "node:events";

const der = (tag: number, body: Buffer) => {
  const n = body.length;
  const len = n < 0x80 ? [n] : n < 0x100 ? [0x81, n] : [0x82, n >> 8, n & 255];
  return Buffer.concat([Buffer.from([tag, ...len]), body]);
};
const sq = (...xs: Buffer[]) => der(0x30, Buffer.concat(xs));
const oid = (hex: string) => der(0x06, Buffer.from(hex, "hex"));
const sigAlg = sq(oid("2a8648ce3d040302"));
const name = (cn: string) => sq(der(0x31, sq(oid("550403"), der(0x0c, Buffer.from(cn)))));

type San = [number, string];
function mint(cn: string, sans: San[]) {
  const { privateKey, publicKey } = crypto.generateKeyPairSync("ec", { namedCurve: "prime256v1" });
  const enc = ([tag, v]: San) => der(tag, tag === 0x87 ? Buffer.from(v.split(".").map(Number)) : Buffer.from(v));
  const ext = sans.length ? der(0xa3, sq(sq(oid("551d11"), der(0x04, sq(...sans.map(enc)))))) : Buffer.alloc(0);
  const tbs = sq(der(0xa0, der(0x02, Buffer.from([2]))), der(0x02, Buffer.from([7])), sigAlg, name(cn),
    sq(der(0x17, Buffer.from("250101000000Z")), der(0x17, Buffer.from("450101000000Z"))), name(cn),
    publicKey.export({ type: "spki", format: "der" }) as Buffer, ext);
  const sig = der(0x03, Buffer.concat([Buffer.from([0]), crypto.sign("sha256", tbs, privateKey)]));
  const b64 = sq(tbs, sigAlg, sig).toString("base64");
  const cert = "-----BEGIN CERTIFICATE-----\n" + b64.match(/.{1,64}/g)!.join("\n") + "\n-----END CERTIFICATE-----\n";
  return { cert, key: privateKey.export({ type: "pkcs8", format: "pem" }) as string, x509: new crypto.X509Certificate(cert) };
}
const DNS = 0x82, IP = 0x87, EMAIL = 0x81;

async function viaFetch(m: { cert: string; key: string }, host: string): Promise<string> {
  await using s = Bun.serve({ port: 0, tls: { cert: m.cert, key: m.key }, fetch: () => new Response("ok") });
  try {
    const r = await fetch(`https://127.0.0.1:${s.port}/`, { tls: { ca: m.cert, serverName: host }, keepalive: false });
    return await r.text();
  } catch (e: any) {
    return e.code ?? e.message;
  }
}
const csi = (m: any, host: string) => (tls.checkServerIdentity(host, m.x509.toLegacyObject()) === undefined ? "match" : "no");

async function rows(label: string, m: any, hosts: string[]) {
  for (const h of hosts) console.log(label, JSON.stringify(h), "fetch:", await viaFetch(m, h), "csi:", csi(m, h));
}

const wild = mint("cn-not-in-san.test", [[DNS, "*.wild.test"], [DNS, "f*.partial.test"], [DNS, "exact.test"]]);
// accepted: the names the certificate holds, in any case, with the root's dot, a non-ASCII host by its ASCII form
await rows("wild", wild, ["foo.wild.test", "FOO.WILD.TEST", "foo.wild.test.", "exact.test", "foo.partial.test", "f.partial.test",
  "foo_bar.wild.test", "xn--a.wild.test", "bücher.wild.test", "foo。wild.test", "ｆoo.partial.test"]);
// refused: two labels under "*", the bare domain, the CN beside a dNSName, a host a resolver or a URL parser reads otherwise
await rows("wild", wild, ["a.b.wild.test", "wild.test", "bar.partial.test", "cn-not-in-san.test", "other.test",
  "foo。bar.wild.test", "localhost/.wild.test", "localhost／.wild.test", "exact.test/.wild.test", "exact.test?.wild.test",
  "a b.wild.test", "a!b.wild.test", "*.wild.test", ".wild.test", "。wild.test", "user@foo.wild.test", "e%78act.test"]);
// the patterns Node's check() refuses: "*.tld" and an empty label
await rows("tld", mint("x", [[DNS, "*.test"]]), ["foo.test"]);
await rows("empty-label", mint("x", [[DNS, "a..b.test"]]), ["a..b.test"]);
// the CN without a dNSName (an email or IP entry does not suppress it), never beside one
await rows("cn-email", mint("emailcn.a.test", [[EMAIL, "a@x.test"]]), ["emailcn.a.test", "other.a.test"]);
await rows("cn-dns", mint("dnscn.a.test", [[DNS, "other.a.test"]]), ["dnscn.a.test", "other.a.test"]);
await rows("cn-wild", mint("*.cn.a.test", []), ["foo.cn.a.test", "localhost/.cn.a.test", "a.b.cn.a.test"]);
// an IP host by its address alone; IP shorthand is a name
await rows("ip", mint("127.1", [[IP, "127.0.0.1"]]), ["127.0.0.1", "127.1", "0x7f000001", "127.0.0.2"]);

// a NUL in the server name: refused before the connection (SNI and the check would see the name up to the NUL)
{
  await using s = Bun.serve({ port: 0, tls: { cert: wild.cert, key: wild.key }, fetch: () => new Response("ok") });
  for (const serverName of ["exact.test\0.wild.test", "exact.test\0"]) {
    const r = await fetch(`https://127.0.0.1:${s.port}/`, { tls: { ca: wild.cert, serverName }, keepalive: false }).then(r => r.text(), e => e.message);
    console.log("nul", JSON.stringify(serverName), r, "csi:", csi(wild, serverName));
  }
}

// checkHost: OpenSSL's rules (a partial wildcard at an edge, "*" over letters, digits and "-" alone, OpenSSL's subdomain form)
const ch = (m: any, host: string, opts?: any) => console.log("checkHost", JSON.stringify(host), JSON.stringify(opts ?? {}), String(m.x509.checkHost(host, opts)));
const P = mint("x", [[DNS, "f*.partial.test"]]);
ch(wild, "foo.wild.test");
ch(wild, "foo_bar.wild.test");
ch(wild, "a.b.wild.test", { multiLabelWildcards: true });
ch(wild, "a_b.c.wild.test", { multiLabelWildcards: true });
ch(P, "foo.partial.test");
ch(P, "foo.partial.test", { partialWildcards: false });
ch(P, "foo.bar.partial.test", { multiLabelWildcards: true });
ch(mint("x", [[DNS, "w*w.mid.test"]]), "wow.mid.test");
ch(mint("x", [[DNS, "*-.wild.test"]]), "foo-.wild.test");
ch(mint("x", [[DNS, "*-b.wild.test"]]), "a-b.wild.test");
ch(mint("x", [[DNS, "exact.test."]]), "exact.test");
ch(mint("x", [[DNS, "*foo.wild.test"]]), "xn--foo.wild.test");
const Sub = mint("x", [[DNS, "a.b.wild.test"]]);
ch(Sub, ".wild.test");
ch(Sub, ".wild.test", { singleLabelSubdomains: true });
ch(Sub, ".b.wild.test", { singleLabelSubdomains: true });

// the mismatch's message as Bun.connect reports it: an IP host (an IPv6 zone id kept as typed) against the canonical addresses,
// a name against the subjectAltName, a name against the CN
async function message(m: any, serverName: string) {
  await using s = Bun.serve({ port: 0, tls: { cert: m.cert, key: m.key }, fetch: () => new Response("ok") });
  const { promise, resolve, reject } = Promise.withResolvers<string>();
  const sock = await Bun.connect({
    hostname: "127.0.0.1", port: s.port!, tls: { ca: m.cert, serverName },
    socket: { handshake(t) { resolve(String(t.getAuthorizationError()?.message)); }, data() {}, error(_t, e) { reject(e); }, connectError(_t, e) { reject(e); } },
  });
  try {
    console.log("message", JSON.stringify(serverName), await promise);
  } finally {
    sock.end();
  }
}
const v6 = (...g: number[]) => g.flatMap(x => [x >> 8, x & 255]).join(".");
const ips = mint("x", [[IP, v6(0, 0, 0, 0, 0, 0, 0, 1)], [IP, v6(0xfe80, 0, 0, 0, 0, 0, 0, 1)], [IP, v6(0, 0, 0, 0, 0, 0, 0x0102, 0x0300)], [IP, "5.6.7.8"]]);
await message(ips, "fe80::2%eth0");
await message(ips, "fe80::1%eth0");
await message(wild, "other.test");
await message(mint("cn.a.test", []), "other.a.test");
for (const h of ["::1", "fe80::1%eth0", "fe80::1%a/b", "::1.2.3.0%lo", "5.6.7.8", "::ffff:5.6.7.8", "5.6.7.8%lo"]) console.log("csi ip", JSON.stringify(h), csi(ips, h));

// JSS100 (a): iPAddress entries BoringSSL loads and Go's parser refused (the Bun driver's crypto/x509 overlay): an IPv4-mapped
// IPv6 address (16 octets: ::ffff:1.2.3.4 is not 1.2.3.4) and a malformed one of 5 octets (printed <invalid>, no host's)
const mapped = mint("x", [[IP, v6(0, 0, 0, 0, 0, 0xffff, 0x0102, 0x0304)], [IP, "1.2.3.4.5"]]);
console.log("mapped san", mapped.x509.subjectAltName, mapped.x509.checkIP("::ffff:1.2.3.4"), mapped.x509.checkIP("1.2.3.4"));
await rows("mapped", mapped, ["::ffff:1.2.3.4", "::ffff:102:304", "::ffff:1.2.3.4%lo", "1.2.3.4", "::1.2.3.4", "1.2.3.4.5", "1.2.3.4%lo"]);
await message(mapped, "1.2.3.4");

// SNI for what the name check takes for a name alone: never an address (a zone id of Node's characters kept with it), a
// zoned host whose zone id is not one (or empty) is a name and is sent (JSS100 (a): the Bun driver's crypto/tls overlay)
{
  const names: string[] = [];
  const server = tls.createServer({ key: ips.key, cert: ips.cert, SNICallback(n: string, done: any) { names.push(n); done(null); } }, (s: any) => {
    s.on("error", () => {});
    s.end("HTTP/1.1 200 OK\r\nContent-Length: 2\r\nConnection: close\r\n\r\nok");
  });
  server.on("tlsClientError", () => {});
  const conns = new Set<any>();
  server.on("connection", (c: any) => conns.add(c));
  server.listen(0, "127.0.0.1");
  await once(server, "listening");
  const url = `https://127.0.0.1:${(server.address() as any).port}/`;
  const got: string[] = [];
  for (const serverName of ["fe80::1%eth0", "::1", "5.6.7.8", "fe80::1%br_lan", "fe80::1%", "name.test"]) {
    got.push(await fetch(url, { tls: { ca: ips.cert, serverName }, keepalive: false }).then(r => r.text(), e => e.code));
  }
  console.log("sni", JSON.stringify(got), JSON.stringify(names));
  server.close();
  for (const c of conns) c.destroy();
}

// JS11.4 QC round 3: a CA's IP name constraints hold for the entries the overlay loads, conservatively (an IPv4-mapped
// address read as its 16 octets under an IPv6 range and as its IPv4 address under an IPv4 range, excluded by either, permitted
// only by a range of a reading's family; a malformed entry refused under any IP constraint); a leaf the CA may issue passes
function issued(ca: any, leafSans: San[]) {
  const { privateKey, publicKey } = crypto.generateKeyPairSync("ec", { namedCurve: "prime256v1" });
  const enc = ([tag, v]: San) => der(tag, tag === 0x87 ? Buffer.from(v.split(".").map(Number)) : Buffer.from(v));
  const ext = der(0xa3, sq(sq(oid("551d11"), der(0x04, sq(...leafSans.map(enc))))));
  const tbs = sq(der(0xa0, der(0x02, Buffer.from([2]))), der(0x02, Buffer.from([8])), sigAlg, name(ca.cn),
    sq(der(0x17, Buffer.from("250101000000Z")), der(0x17, Buffer.from("450101000000Z"))), name("leaf"),
    publicKey.export({ type: "spki", format: "der" }) as Buffer, ext);
  const sig = der(0x03, Buffer.concat([Buffer.from([0]), crypto.sign("sha256", tbs, ca.key)]));
  return { cert: pemOf(sq(tbs, sigAlg, sig)), key: privateKey.export({ type: "pkcs8", format: "pem" }) as string };
}
function pemOf(d: Buffer) {
  return "-----BEGIN CERTIFICATE-----\n" + d.toString("base64").match(/.{1,64}/g)!.join("\n") + "\n-----END CERTIFICATE-----\n";
}
// a CA whose nameConstraints are the given iPAddress subtrees ([octets of the address and the mask] each)
function constrainedCA(cn: string, permitted: number[][], excluded: number[][]) {
  const { privateKey, publicKey } = crypto.generateKeyPairSync("ec", { namedCurve: "prime256v1" });
  const subtrees = (tag: number, xs: number[][]) => (xs.length ? der(tag, Buffer.concat(xs.map(x => sq(der(0x87, Buffer.from(x)))))) : Buffer.alloc(0));
  const exts = [sq(oid("551d13"), der(0x01, Buffer.from([0xff])), der(0x04, sq(der(0x01, Buffer.from([0xff])))))];
  if (permitted.length || excluded.length) {
    exts.push(sq(oid("551d1e"), der(0x01, Buffer.from([0xff])), der(0x04, sq(subtrees(0xa0, permitted), subtrees(0xa1, excluded)))));
  }
  const tbs = sq(der(0xa0, der(0x02, Buffer.from([2]))), der(0x02, Buffer.from([5])), sigAlg, name(cn),
    sq(der(0x17, Buffer.from("250101000000Z")), der(0x17, Buffer.from("450101000000Z"))), name(cn),
    publicKey.export({ type: "spki", format: "der" }) as Buffer, der(0xa3, sq(...exts)));
  const sig = der(0x03, Buffer.concat([Buffer.from([0]), crypto.sign("sha256", tbs, privateKey)]));
  return { cn, key: privateKey, cert: pemOf(sq(tbs, sigAlg, sig)) };
}
async function viaCA(ca: any, leaf: any, host: string): Promise<string> {
  await using s = Bun.serve({ port: 0, tls: { cert: leaf.cert, key: leaf.key }, fetch: () => new Response("ok") });
  try {
    return await (await fetch(`https://127.0.0.1:${s.port}/`, { tls: { ca: ca.cert, serverName: host }, keepalive: false })).text();
  } catch (e: any) {
    return e.code ?? e.message;
  }
}
const zeros = (n: number) => new Array(n).fill(0);
const any6 = [...zeros(16), ...zeros(16)], any4 = [...zeros(4), ...zeros(4)];
const db8 = [0x20, 0x01, 0x0d, 0xb8, ...zeros(12), 0xff, 0xff, 0xff, 0xff, ...zeros(12)];
const mappedSan: San = [IP, v6(0, 0, 0, 0, 0, 0xffff, 0x0102, 0x0304)], db8San: San = [IP, v6(0x2001, 0xdb8, 0, 0, 0, 0, 0, 1)];
const odd: San[] = [[IP, "1.2.3.4.5"], [DNS, "ok.test"]];
for (const [label, ca] of [
  ["nc-excl-all", constrainedCA("nc excludes every address", [], [any6, any4])],
  ["nc-excl-v4", constrainedCA("nc excludes IPv4", [], [any4])],
  ["nc-perm-db8", constrainedCA("nc permits 2001:db8::/32", [db8], [])],
  // an IPv4 range never permits a mapped address (BoringSSL's reading; Go's net.IPNet lets it)
  ["nc-perm-v4", constrainedCA("nc permits 1.2.3.0/24", [[1, 2, 3, 0, 255, 255, 255, 0]], [])],
  ["nc-none", constrainedCA("no constraints", [], [])],
] as [string, any][]) {
  console.log(label, "mapped", await viaCA(ca, issued(ca, [mappedSan]), "::ffff:1.2.3.4"),
    "malformed", await viaCA(ca, issued(ca, odd), "ok.test"),
    "db8", await viaCA(ca, issued(ca, [db8San]), "2001:db8::1"),
    "dns", await viaCA(ca, issued(ca, [[DNS, "ok.test"]]), "ok.test"));
}
// the same constraints on a client's certificate, verified by Bun.serve's requestCert against its ca
{
  const serverCA = constrainedCA("server CA", [], []), serverLeaf = issued(serverCA, [[DNS, "ok.test"]]);
  for (const [label, clientCA] of [["nc-excl-all", constrainedCA("client CA excludes every address", [], [any6, any4])], ["nc-none", constrainedCA("client CA", [], [])]] as [string, any][]) {
    const out: string[] = [];
    for (const sans of [[mappedSan], odd, [[DNS, "client.test"]]] as San[][]) {
      const client = issued(clientCA, sans);
      await using s = Bun.serve({ port: 0, tls: { cert: serverLeaf.cert, key: serverLeaf.key, ca: clientCA.cert, requestCert: true }, fetch: () => new Response("ok") });
      out.push(await fetch(`https://127.0.0.1:${s.port}/`, { tls: { ca: serverCA.cert, serverName: "ok.test", cert: client.cert, key: client.key }, keepalive: false })
        .then(r => r.text(), e => "refused"));
    }
    console.log("client cert", label, out.join(" "));
  }
}
