// Queue 695: bun:internal-for-testing's proxyInternals, as proxy.test.ts's "proxy resolution" reaches them: noProxyMatches and
// proxyFor are fetch's own reading of NO_PROXY and of the proxy variables (the serve glue's, under an environment given whole,
// never the process's), parseURL an HTTP client's userinfo, host and port as written (a \ ends the authority of the special
// schemes alone, the userinfo ends at its last @). Cases of Arbace's own.
import { proxyInternals } from "bun:internal-for-testing";
const { noProxyMatches, proxyFor, parseURL } = proxyInternals;
const show = (label: string, args: unknown[], v: unknown) => console.log(label, JSON.stringify(args), "->", JSON.stringify(v));
for (const c of [
  ["example.test", "api.example.test", 80],
  ["example.test", "badexample.test", 80],
  [".example.test:8080", "api.example.test", 80],
  [".example.test:8080", "api.example.test", 8080],
  ["127.0.0.0/8", "127.9.9.9", 80],
  ["127.0.0.0/8", "[::ffff:127.0.0.2]", 80],
  ["::1", "[::1]", 443],
  ["*", "anything.test", 1],
  ["a.test;example.test", "example.test", 80],
  ["0x7f.0.0.1", "127.0.0.1", 80],
] as [string, string, number][]) show("noProxyMatches", c, noProxyMatches(...c));
process.env.HTTP_PROXY = "http://from-the-process.test:1";
for (const c of [
  [{}, "http://x.test/"],
  [{ HTTPS_PROXY: "http://p.test:1" }, "https://x.test/"],
  [{ HTTPS_PROXY: "http://p.test:1" }, "http://x.test/"],
  [{ http_proxy: "http://lower.test:1", HTTP_PROXY: "http://upper.test:1" }, "http://x.test/"],
  [{ ALL_PROXY: "socks5://s.test:1" }, "http://x.test/"],
  [{ ALL_PROXY: "p.test:3128", HTTP_PROXY: "''" }, "http://x.test/"],
  [{ HTTP_PROXY: "http://p.test:1", no_proxy: "x.test" }, "http://x.test/"],
  [{ HTTP_PROXY: "http://p.test:1", NO_PROXY: "x.test:8080" }, "http://x.test/"],
  [{ HTTP_PROXY: "http://p.test:1", NO_PROXY: "x.test:8080" }, "http://x.test:8080/"],
] as [Record<string, string>, string][]) show("proxyFor", c, proxyFor(...c));
console.log("the process's HTTP_PROXY kept:", process.env.HTTP_PROXY);
for (const h of [
  "http://user:pass@example.test:8080/p",
  "http://u:p@ss@example.test/",
  "http://example.test/a@b",
  String.raw`http://user:pass@example.test\x@other.test/`,
  String.raw`wss://example.test\@other.test/`,
  String.raw`socks5://user:pass@example.test\x@other.test/`,
  "http://[::1]:3000/x",
  "http:other.test://example.test/",
]) {
  const { username, password, hostname, port } = parseURL(h);
  show("parseURL", [h], [username, password, hostname, port]);
}
