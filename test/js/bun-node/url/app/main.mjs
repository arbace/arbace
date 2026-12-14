// node:url (doc/js/SPEC.md §17.2's JS10.4): the legacy API and the file URL helpers.
import url from "node:url";
const u = url.parse("https://user:pw@Example.com:8080/a/b?x=1&y=2#h", true);
console.log(u.protocol, u.slashes, u.auth, u.host, u.hostname, u.port, u.pathname, u.search, JSON.stringify(u.query), u.hash, u.path, u.href);
const v = url.parse("/just/a/path?q");
console.log(v.protocol, v.host, v.pathname, v.query, v.href);
console.log(url.parse("mailto:someone@example.com").href, url.parse("//host/p", false, true).host);
console.log(url.resolve("http://a.com/b/c/d", "../e"), url.resolve("http://a.com/b", "/x?y"), url.resolve("http://a.com/b/", "http://other.org/"), url.resolve("/one/two", "three"));
console.log(url.format({ protocol: "http", hostname: "h", port: 81, pathname: "/p", query: { a: 1, b: "x y" } }), url.format({ protocol: "https:", host: "h.com", hash: "f", search: "q=1" }));
console.log(url.fileURLToPath("file:///tmp/a%20b"), url.fileURLToPath("file://localhost/etc/x"), url.pathToFileURL("/tmp/a b#c").href);
try { url.fileURLToPath("http://x/y") } catch (e) { console.log(e.code, e.message) }
try { url.fileURLToPath("file://host/y") } catch (e) { console.log(e.code, e.message) }
