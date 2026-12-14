// The serve glue of JS10.15 (doc/js/SPEC.md §17; Bun's docs/runtime/http/cookies.mdx, docs/runtime/http/routing.mdx,
// docs/runtime/networking/fetch.mdx): a request's cookies as a CookieMap (req.cookies, read from the Cookie header, a name
// given twice kept twice), the cookies a handler sets sent as Set-Cookie fields, Headers' getAll("set-cookie") and its
// refusal for another name, a route matched with its slashes doubled, and fetch whose body is a Bun.file that does not exist
// rejected with ENOENT before any connection.
const server = Bun.serve({
  port: 0,
  hostname: "127.0.0.1",
  routes: {
    "/a/b": req => {
      const c = req.cookies;
      const before = [c.size, c.get("n"), c.has("gone")].join(" ");
      c.set("seen", "yes", { path: "/" });
      c.delete("gone");
      return new Response(before + " " + c.has("gone"));
    },
  },
  fetch: () => new Response("fallback", { status: 404 }),
});
const base = "http://127.0.0.1:" + server.port;
const r = await fetch(base + "/a/b", { headers: { cookie: "n=1; m=2; n=3; gone=x" } });
console.log(r.status, await r.text());
console.log(r.headers.getAll("set-cookie").join(" | "));
try {
  r.headers.getAll("content-type");
} catch (e) {
  console.log(e.constructor.name);
}
const r2 = await fetch(base + "//a//b", { headers: { cookie: "n=4" } });
console.log(r2.status, await r2.text());
let connections = 0;
const counter = Bun.serve({ port: 0, hostname: "127.0.0.1", fetch: () => (connections++, new Response("x")) });
try {
  await fetch("http://127.0.0.1:" + counter.port + "/", { method: "POST", body: Bun.file("no-such-file.txt") });
  console.log("resolved");
} catch (e) {
  console.log(e.code, e.syscall, connections);
}
counter.stop(true);
server.stop(true);
