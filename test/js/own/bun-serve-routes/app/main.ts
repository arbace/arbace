// Bun.serve's routes object and its responses' framing (JS11.4 QB1): what a route's value may be and what is refused, false and
// the methods a path lacks, HEAD, what a reload keeps, a cloned request's params and cookies; then, each followed by another
// request on the same connection, the statuses without content, the handler's own framing fields, and Response's 101
import { wire } from "./wire";

const said = (f: () => any) => { try { f(); return "accepted"; } catch (e: any) { return e.name + ": " + e.message.split("\n")[0]; } };
const tries = (name: string, options: any) => console.log(name + ":", said(() => Bun.serve({ port: 0, ...options }).stop(true)));
const ok = () => new Response("ok");
tries("a number", { routes: { "/": 1 } });
tries("null", { routes: { "/": null } });
tries("an object without a method", { routes: { "/": { get: ok } } });
tries("a Blob of bytes", { routes: { "/": new Blob(["b"]) } });
tries("undefined, with fetch", { routes: { "/": undefined }, fetch: ok });
tries("undefined alone", { routes: { "/": undefined } });
tries("false alone", { routes: { "/": false } });
tries("no slash", { routes: { "x": ok } });
tries("not ASCII", { routes: { "/é": ok } });
tries("a digit", { routes: { "/:1a": ok } });
tries("a name twice", { routes: { "/:a/b/:a": { GET: ok } } });
tries("Response.error()", { routes: { "/": Response.error() } });
tries("Response.error() under a method", { routes: { "/": { GET: Response.error() } } });
tries("routes an array, with fetch", { routes: [1], fetch: ok });
tries("routes an array", { routes: [ok] });
tries("routes a string", { routes: "/" });
tries("nothing", {});
tries("fetch no function", { fetch: 1 });
for (const k of ["requestCert", "rejectUnauthorized", "lowMemoryMode"]) tries("tls." + k, { fetch: ok, tls: { [k]: "yes" } });
tries("tls booleans without a key", { fetch: ok, tls: { requestCert: false, rejectUnauthorized: true } });

const seen: string[] = [];
const named = (name: string) => (req: any) => { seen.push(name + " " + req.method); return new Response(name); };
const server = Bun.serve({
  port: 0,
  development: false,
  routes: {
    "/both": { GET: named("get"), POST: named("post") },
    "/head": { GET: named("get"), HEAD: new Response(null, { headers: { "X-Head": "its own" } }) },
    "/static": { GET: new Response("static get") },
    "/post": { POST: named("post") },
    "/off": false,
    "/off/*": named("under off"),
    "/a/b": { GET: named("exact") },
    "/a/:x": { PUT: named("param") },
    "/a/*": { DELETE: named("a wildcard") },
    "/*": { PATCH: named("wildcard") },
    "/clone/:id": (req: any) => {
      req.params[0] = "zero";
      const first = req.clone();
      req.cookies.set("made", "1");
      const c = req.clone();
      c.params.id = "changed";
      c.cookies.set("clone", "2");
      return Response.json([c.params, req.params, first.cookies.toJSON(), c.cookies.toJSON(), req.cookies.toJSON(), req.clone().cookies.get("made")]);
    },
  },
  fetch: named("fetch"),
});
const port = server.port!;
const ask = async (method: string, path: string) => { const r = await fetch(new URL(path, server.url), { method }); return method + " " + path + " " + r.status + " " + JSON.stringify(await r.text()) + " " + r.headers.get("content-length"); };
for (const [m, p] of [["GET", "/both"], ["HEAD", "/both"], ["PUT", "/both"], ["HEAD", "/head"], ["HEAD", "/static"], ["HEAD", "/post"], ["GET", "/off"], ["GET", "/off/x"],
  ["GET", "/a/b"], ["PUT", "/a/b"], ["DELETE", "/a/b"], ["PATCH", "/a/b"], ["POST", "/a/b"]]) console.log(await ask(m, p));
console.log(seen.join(", "));
const cl = await fetch(new URL("/clone/7", server.url), { headers: { cookie: "a=b" } });
console.log(await cl.text(), cl.headers.getSetCookie());

// what a reload that names no handler keeps
const only = Bun.serve({ port: 0, routes: { "/f": () => new Response("function"), "/s": new Response("static"), "/m": { GET: ok, POST: new Response("static post") } } });
const states = async (name: string) => console.log(name + ":", (await Promise.all([["GET", "/f"], ["GET", "/s"], ["GET", "/m"], ["POST", "/m"]].map(async ([m, p]) => (await fetch(new URL(p, only.url), { method: m })).status))).join(" "));
await states("before");
console.log("routes: {}:", said(() => only.reload({ routes: {} } as any)));
await states("the refused reload left it");
only.reload({ development: false } as any);
await states("a reload of no handler keeps the functions");
only.reload({ routes: { "/s": new Response("static") } });
await states("a reload of routes replaces them all");
console.log("static alone:", said(() => only.reload({ error: ok } as any)));
only.reload({ fetch: () => new Response("fetch", { status: 203 }) });
only.reload({ routes: {} } as any);
await states("a fetch handler stays");
await only.stop(true);
const node = Bun.serve({ port: 0, onNodeHTTPRequest() {} } as any);
console.log("node:http's handler alone:", said(() => node.reload({ error: ok } as any)));
await node.stop(true);

// ---- framing
const stream = (note: string) => new ReadableStream({ pull(c) { c.enqueue("never"); }, cancel() { notes.push(note + " cancelled"); } });
const notes: string[] = [];
const res: Record<string, () => Response> = {};
for (const status of [101, 204, 205, 304]) {
  res["/" + status] = () => new Response("data", { status });
  res["/" + status + "-null"] = () => new Response(null, { status });
  res["/" + status + "-stream"] = () => new Response(stream(String(status)), { status });
  res["/" + status + "-framed"] = () => new Response(null, { status, headers: { "Content-Length": "7", "Transfer-Encoding": "chunked" } });
}
res["/304-bad"] = () => new Response(null, { status: 304, headers: { "Content-Length": "7x" } });
res["/304-body"] = () => new Response("data", { status: 304, headers: { "Content-Length": "7" } });
res["/null-999"] = () => new Response(null, { headers: { "Content-Length": "999" } });
res["/null-chunked"] = () => new Response(null, { headers: { "Transfer-Encoding": "chunked" } });
res["/body-framed"] = () => new Response("four", { headers: { "Content-Length": "999", "Transfer-Encoding": "chunked" } });
res["/z"] = () => new Response("z");
const framed = Bun.serve({
  port: 0,
  routes: { "/s101": new Response("data", { status: 101 }), "/s204": new Response(null, { status: 204 }), "/s205": new Response("data", { status: 205 }), "/s304": new Response(null, { status: 304, headers: { "Content-Length": "7" } }) },
  fetch: req => res[new URL(req.url).pathname](),
});
const z = await wire(framed.port!, "GET /z\n");
for (const path of [...Object.keys(res).filter(p => p !== "/z"), "/s101", "/s204", "/s205", "/s304"]) {
  // the first answer on a line, then whether the second is the one a fresh connection gives
  for (const method of ["GET", "HEAD"]) {
    const got = await wire(framed.port!, method + " " + path + "\n", "GET /z\n");
    console.log(method + " " + path + ":", JSON.stringify(got.endsWith(z) ? got.slice(0, -z.length) : got), got.endsWith(z) ? "then z" : "DESYNCHRONIZED");
  }
}
console.log(notes.join(", "));
await framed.stop(true);
await server.stop(true);

// Response's statuses: 101 alone of the 1xx
for (const status of [100, 101, 102, 103, 199, 200, 599, 600]) console.log(status, said(() => new Response(null, { status })));
// a fetched response's headers are the program's
const two = Bun.serve({ port: 0, fetch: () => new Response("", { headers: [["Set-Cookie", "a=1"], ["Set-Cookie", "b=2"]] }) });
const r = await fetch(two.url), copy = r.clone();
r.headers.delete("Set-Cookie");
console.log(r.headers.getSetCookie(), copy.headers.getSetCookie());
await two.stop(true);
