// node:url's legacy API and the WHATWG URL of JS11.4 (nodefs-url), each against Node's url documentation and the URL Standard:
// url.parse (IPv6 hosts, backslashes, the characters it escapes, query parsing to a null-prototype object, invalid hosts as
// ERR_INVALID_URL carrying the input), url.format (auth escaping, the pathname's # and ?), url.resolve and resolveObject,
// the file URL helpers, URL's errors (message, code, input, base), origin, inspect and the lazy sync of searchParams.
import url, { fileURLToPath, fileURLToPathBuffer, pathToFileURL, urlToHttpOptions } from "node:url";
import { inspect } from "node:util";

const err = (f: () => unknown) => {
  try {
    f();
    return "no error";
  } catch (e: any) {
    return e.name + " " + e.code + (e.input !== undefined ? " input=" + JSON.stringify(e.input) : "");
  }
};

// parse
const p = url.parse("http://user@[::1]:3000/foo/bar?a=1#baz");
console.log("ipv6:", p.host, p.hostname, p.port, p.auth, p.pathname, p.search, p.hash);
console.log("ipv6 without a protocol:", url.parse("[::1]").pathname);
console.log("lenient ipv6:", url.parse("https://[:::1]").host);
console.log("bad ipv6:", err(() => url.parse("https://[::1")));
console.log("bad port after ipv6:", err(() => url.parse("https://[::1]::")));
console.log("backslashes:", url.parse("http:\\\\evil-phisher\\foo.html#h\\a\\s\\h").href);
console.log("escaped characters:", url.parse("weird:ja vasc'ript:").href, url.parse("http://google.com\" onload=\"alert(42)/").href);
console.log("query object:", Object.getPrototypeOf(url.parse("/a?x=1&y=2", true).query), url.parse("/a?x=1&y=2", true).query.y);
console.log("no query asked:", url.parse("/a", true).search, Object.getPrototypeOf(url.parse("/a", true).query));
console.log("not a string:", err(() => (url.parse as any)(1)));
console.log("bad host:", err(() => url.parse("http://[127.0.0.1\x00c8763]:8000/")));

// format
console.log("format auth:", url.format({ protocol: "http", auth: "a b:c@d", host: "h.example", pathname: "/p#q?r", search: "?s#t", hash: "u" }));
console.log("format ipv6:", url.format({ protocol: "http", hostname: "::1", port: 80, pathname: "/" }));
console.log("format URL:", url.format(new URL("https://u:p@example.com/a?b#c"), { auth: false, fragment: false, search: false }));
console.log("format a number:", err(() => (url.format as any)(1)));

// resolve
console.log("resolve:", [url.resolve("/one/two/three", "four"), url.resolve("http://example.com/one", "/two"), url.resolve("http://a/b/c/d;p?q", "../g"), url.resolve("foo/bar", "../../../baz"), url.resolve("foo:a/b", "../c"), url.resolve("mailto:a@b", "c@d")].join(" | "));
console.log("resolveObject of nothing:", url.resolveObject("", "/foo"));

// file URL helpers
console.log("fileURLToPath:", fileURLToPath("file:///tmp/a%20b"), fileURLToPath("file://localhost/tmp/x"), err(() => fileURLToPath("file://host/x")), err(() => fileURLToPath("file:///a%2Fb")), err(() => fileURLToPath("http://a/")));
console.log("fileURLToPath windows:", fileURLToPath("file:///C:/a/b", { windows: true }), fileURLToPath("file://server/share/x", { windows: true }));
console.log("fileURLToPathBuffer:", [...fileURLToPathBuffer("file:///%82%A0")].join(","), fileURLToPathBuffer("file:///tmp/%ZZx").toString());
console.log("pathToFileURL:", pathToFileURL("/tmp/a b#c?d%e").href, pathToFileURL("/tmp/dir/").href, pathToFileURL("C:\\a\\b", { windows: true }).href, pathToFileURL("\\\\h\\s\\f", { windows: true }).href);
console.log("Bun.pathToFileURL:", Bun.pathToFileURL("/a[b]^c|d~e").href);
const o = urlToHttpOptions(new URL("http://user:pass@foo.bar.com:21/aaa/zzz?l=24#test"));
console.log("urlToHttpOptions:", Object.getPrototypeOf(o), o.port, o.auth, o.path);

// URL
console.log("URL errors:", err(() => new URL("")), err(() => new (URL as any)()), err(() => URL.canParse.call(URL)));
try {
  new URL("//[", "http://x");
} catch (e: any) {
  console.log("error fields:", e.message, e.code, e.input, e.base);
}
console.log("origin:", new URL("blob:https://example.com/1").origin, new URL("blob:file:///a/b").origin, new URL("blob:kjka://example.com").origin, new URL("ftp://h/").origin);
console.log("punycode:", new URL("https://xn--ls8h.com/").hostname, URL.canParse("https://xn--a.com/"), URL.canParse("https://xn--ascii-.com/"), new URL("https://\u{1F4A9}.com").hostname);
console.log("mapped hosts:", new URL("http://GOO\u200b\u2060\ufeffgoo.com").hostname, new URL("http://\uff27\uff4f.com").hostname);
console.log("inspect:", inspect(new URL("https://example.com/a?b=1")));
console.log("inspect hidden:", inspect(new URL("foo:/.//?x"), { showHidden: true }));
const u = new URL("http://h/");
for (let i = 0; i < 3; i++) u.searchParams.append("k" + i, "v" + i);
console.log("lazy sync:", u.href, u.search, u.searchParams.size);
u.pathname = "/z";
u.searchParams.delete("k1");
console.log("lazy sync after a setter:", u.href);
