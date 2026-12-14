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

// URL Pattern: named groups, wildcards, regexp groups, modifiers and groups in braces, the constructor string, a base URL,
// the components' generated patterns, canonicalization, ignoreCase, exec's result, and the errors
const p = new URLPattern({ pathname: "/books/:id" });
eq("named group", [p.test("https://example.com/books/123"), p.exec("https://example.com/books/123").pathname.groups, p.test("https://example.com/books")], [true, { id: "123" }, false]);
eq("defaults are wildcards", [p.protocol, p.username, p.hostname, p.port, p.search, p.hash], ["*", "*", "*", "*", "*", "*"]);
const q = new URLPattern("https://*.example.com/:section/x?q=:term#:frag");
eq("constructor string", [q.protocol, q.hostname, q.pathname, q.search, q.hash, q.port], ["https", "*.example.com", "/:section/x", "q=:term", ":frag", ""]);
const m = q.exec("https://shop.example.com/toys/x?q=car#top");
eq("exec", [m.inputs, m.hostname, m.pathname.groups, m.search.groups, m.hash.groups.frag, m.protocol.input], [["https://shop.example.com/toys/x?q=car#top"], { input: "shop.example.com", groups: { 0: "shop" } }, { section: "toys" }, { term: "car" }, "top", "https"]);
eq("no match", q.exec("https://example.org/toys/x"), null);
eq("*? is an optional wildcard", new URLPattern("https://h/*?q").pathname, "/*?q");
const r = new URLPattern("/foo/:bar(\\d+)", "https://example.com");
eq("regexp group and base", [r.test("https://example.com/foo/42"), r.test("https://example.com/foo/x"), r.hasRegExpGroups, r.protocol, r.hostname, p.hasRegExpGroups], [true, false, true, "https", "example.com", false]);
const o = new URLPattern({ pathname: "/:a{-:b}?/*" });
eq("braces and optional", [o.exec({ pathname: "/x-y/z/w" }).pathname.groups, o.exec({ pathname: "/x/z" }).pathname.groups.b], [{ 0: "z/w", a: "x", b: "y" }, undefined]);
const plus = new URLPattern({ pathname: "/:p+" }), star = new URLPattern({ pathname: "/files/:f*" });
eq("repeats", [plus.exec({ pathname: "/a/b/c" }).pathname.groups.p, plus.test({ pathname: "/" }), star.test({ pathname: "/files" }), star.exec({ pathname: "/files/a/b" }).pathname.groups.f], ["a/b/c", false, true, "a/b"]);
eq("ignoreCase", [new URLPattern({ pathname: "/FOO" }, { ignoreCase: true }).test({ pathname: "/foo" }), new URLPattern({ pathname: "/FOO" }).test({ pathname: "/foo" })], [true, false]);
eq("escaped colon", [new URLPattern("data\\:foo*").protocol, new URLPattern("data\\:foo*").pathname], ["data", "foo*"]);
eq("IPv6 hostname", [new URLPattern({ hostname: "[\\:\\:1]" }).hostname, new URLPattern({ hostname: "[\\:\\:1]" }).test({ hostname: "[::1]" })], ["[\\:\\:1]", true]);
eq("default port dropped", [new URLPattern({ protocol: "http", port: "80" }).port, new URLPattern("https://example.com:8080/").port], ["", "8080"]);
eq("canonicalized", [new URLPattern({ pathname: "/a b/é" }).pathname, new URLPattern({ hostname: "EXAMPLE.com" }).hostname, new URLPattern({ protocol: "HTTPS" }).protocol], ["/a%20b/%C3%A9", "example.com", "https"]);
eq("pattern strings", [new URLPattern({ pathname: "/:a(b)c" }).pathname, new URLPattern({ pathname: "/(\\d+)" }).pathname, new URLPattern({ pathname: "/{a}?" }).pathname, new URLPattern({ pathname: "/:x([^\\/]+?)" }).pathname], ["/:a(b)c", "/(\\d+)", "/{a}?", "/:x"]);
eq("numbered groups", new URLPattern({ pathname: "/a/(.*)/(\\d+)" }).exec("https://x/a/b/c/7").pathname.groups, { 0: "b/c", 1: "7" });
eq("init input with baseURL", new URLPattern({ pathname: "c", baseURL: "https://h/a/b" }).pathname, "/a/c");
eq("relative input", r.test("/foo/7", "https://example.com"), true);
eq("bad input", [r.exec("not a url"), r.test({ port: "x" })], [null, false]);
throws("unbalanced", () => new URLPattern({ pathname: "/(foo" }), "TypeError");
throws("capturing group in regexp", () => new URLPattern({ pathname: "/((a))" }), "TypeError");
throws("relative without base", () => new URLPattern("/relative"), "TypeError");
throws("duplicate name", () => new URLPattern({ pathname: "/:a/:a" }), "TypeError");
throws("base with init", () => new URLPattern({ pathname: "/" }, "https://h"), "TypeError");
throws("exec base with init", () => p.exec({ pathname: "/" }, "https://h"), "TypeError");
eq("toStringTag", Object.prototype.toString.call(p), "[object URLPattern]");
