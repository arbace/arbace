// Arbace's own case of the WHATWG classes (doc/js/SPEC.md §17.2's JS10.6): each check prints "ok NAME" when the value is the
// standard's, else "FAIL NAME: got ... want ..."; want.out is every line ok.
const eq = (name, got, want) => {
  const g = JSON.stringify(got), w = JSON.stringify(want);
  console.log(g === w ? "ok " + name : "FAIL " + name + ": got " + g + " want " + w);
};
const throws = (name, f, want) => {
  try { f(); console.log("FAIL " + name + ": no exception"); } catch (e) { eq(name, e.name, want); }
};
const rejects = async (name, p, want) => {
  try { await p; console.log("FAIL " + name + ": no rejection"); } catch (e) { eq(name, e.name, want); }
};

// URL: the WHATWG URL parser's normalizations, relative resolution, hosts (IPv4, IPv6, punycode), setters, URLSearchParams
const u = new URL("HTTPS://User:Pa ss@EXAMPLE.com:443/a/./b/../c?x=1&y=2#frag");
eq("href", u.href, "https://User:Pa%20ss@example.com/a/c?x=1&y=2#frag");
eq("parts", [u.protocol, u.username, u.password, u.host, u.port, u.pathname, u.search, u.hash, u.origin], ["https:", "User", "Pa%20ss", "example.com", "", "/a/c", "?x=1&y=2", "#frag", "https://example.com"]);
eq("relative", [new URL("../d?q", "http://h/a/b/c").href, new URL("//other/p", "https://h/x").href, new URL("?z", "http://h/p?y#f").href], ["http://h/a/d?q", "https://other/p", "http://h/p?z"]);
eq("IPv4", [new URL("http://0x7f.1/").host, new URL("http://3232235777/").host, new URL("http://127.0.0.1.").host], ["127.0.0.1", "192.168.1.1", "127.0.0.1"]);
eq("IPv6", [new URL("http://[0:0:0:0:0:0:0:1]/").host, new URL("http://[2001:db8:0:0:1:0:0:1]:8080/").host, new URL("http://[::ffff:1.2.3.4]/").host], ["[::1]", "[2001:db8::1:0:0:1]:8080", "[::ffff:102:304]"]);
eq("punycode", new URL("http://münchen.de/").hostname, "xn--mnchen-3ya.de");
eq("default port dropped", [new URL("http://h:80/").port, new URL("ws://h:81/").port], ["", "81"]);
eq("file", [new URL("file:///C:/x/../y").href, new URL("file://host/share").href, new URL("file:c:\\a\\b").href], ["file:///C:/y", "file://host/share", "file:///c:/a/b"]);
eq("opaque path", [new URL("mailto:A@B.c").pathname, new URL("data:text/plain,hi there").href], ["A@B.c", "data:text/plain,hi there"]);
eq("backslashes", new URL("http:\\\\h\\a\\b").href, "http://h/a/b");
eq("percent-encoding", new URL("http://h/a b/ü?q=a b&é#f g").href, "http://h/a%20b/%C3%BC?q=a%20b&%C3%A9#f%20g");
throws("invalid", () => new URL("http://"), "TypeError");
throws("relative without base", () => new URL("/x"), "TypeError");
throws("bad host", () => new URL("http://a b/"), "TypeError");
throws("bad port", () => new URL("http://h:99999/"), "TypeError");
eq("canParse", [URL.canParse("x:"), URL.canParse("/x"), URL.canParse("/x", "http://h")], [true, false, true]);
eq("parse", [URL.parse("nope"), URL.parse("b", "http://h/a").href], [null, "http://h/b"]);
const s = new URL("http://h/p");
s.protocol = "https";
s.hostname = "Other.ORG";
s.port = "8443";
s.pathname = "x y";
s.search = "a=1";
s.hash = "h";
s.username = "me";
eq("setters", s.href, "https://me@other.org:8443/x%20y?a=1#h");
s.port = "443";
eq("default port by setter", s.host, "other.org");
s.protocol = "file";
eq("special to file refused", s.protocol, "https:");
eq("toJSON", JSON.stringify({ u: new URL("http://h") }), '{"u":"http://h/"}');
const p = new URLSearchParams("?b=2&a=1&b=3&c=%20+x");
eq("params", [p.get("b"), p.getAll("b"), p.get("c"), p.has("a"), p.has("b", "3"), p.size], ["2", ["2", "3"], "  x", true, true, 4]);
p.sort();
eq("sort stable", p.toString(), "a=1&b=2&b=3&c=++x");
p.delete("b", "2");
p.append("d", "é&=");
eq("append and delete", p.toString(), "a=1&b=3&c=++x&d=%C3%A9%26%3D");
eq("from record and pairs", [new URLSearchParams({ x: "1", y: "2" }).toString(), new URLSearchParams([["k", "v"]]).toString()], ["x=1&y=2", "k=v"]);
const live = new URL("http://h/?a=1");
live.searchParams.set("b", "2");
eq("live search", live.search, "?a=1&b=2");
live.search = "z=9";
eq("live params", live.searchParams.get("z"), "9");
eq("entries", [...new URLSearchParams("a=1&b=2")], [["a", "1"], ["b", "2"]]);
eq("toStringTag", [Object.prototype.toString.call(u), Object.prototype.toString.call(p)], ["[object URL]", "[object URLSearchParams]"]);
