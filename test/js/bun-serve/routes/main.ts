// Bun.serve's routing and its server object (doc/js/SPEC.md §17.2's JS10.7; Bun's docs/runtime/http/routing.mdx,
// server.mdx): exact, parameter and wildcard routes by precedence, per-method handlers, static Responses, the fetch
// fallback, an async handler, the error handler, requestIP, reload, server.fetch, stop; every request over the loopback.
import { serve } from "bun";

type Hit = { status: number; type: string | null; body: string };
let version = "v1";
const server = serve({
  port: 0,
  routes: {
    "/api/users/me": () => new Response("Current user"),
    "/api/users/:id": (req: any) => new Response("User " + req.params.id),
    "/orgs/:org/repos/:repo": (req: any) => Response.json(req.params),
    "/api/*": () => new Response("API catch-all"),
    "/static": new Response("Ready", { headers: { "X-Ready": "1" } }),
    "/json": Response.json({ version: "1.0.0", env: "production" }),
    "/old": Response.redirect("/new"),
    "/posts": {
      GET: () => new Response("List posts"),
      POST: async (req: Request) => Response.json({ created: true, ...(await req.json()) }, { status: 201 }),
    },
    "/async": async () => {
      await new Promise(r => setTimeout(r, 10));
      return new Response("later");
    },
    "/boom": () => { throw new Error("boom"); },
    "/version": () => new Response(version),
  },
  fetch(req, srv) {
    const url = new URL(req.url);
    if (url.pathname === "/ip") {
      const a = srv.requestIP(req);
      return new Response(a ? a.address + " " + a.family + " " + (a.port > 0) : "none");
    }
    return new Response("Unmatched " + req.method + " " + url.pathname + url.search, { status: 404 });
  },
  error(e: Error) {
    return new Response("handled: " + e.message, { status: 500 });
  },
});

async function hit(path: string, init?: RequestInit): Promise<Hit> {
  const r = await fetch(new URL(path, server.url), init);
  return { status: r.status, type: r.headers.get("content-type"), body: await r.text() };
}

console.log("port", typeof server.port, server.port > 0, server.hostname, server.url.href === "http://localhost:" + server.port + "/");
for (const p of ["/api/users/me", "/api/users/42", "/api/users/caf%C3%A9", "/orgs/oven/repos/bun", "/api/other/deep",
  "/static", "/json", "/posts", "/async", "/boom", "/ip", "/nowhere?q=1"]) {
  console.log(p, JSON.stringify(await hit(p)));
}
console.log("POST /posts", JSON.stringify(await hit("/posts", { method: "POST", body: JSON.stringify({ title: "t" }) })));
console.log("DELETE /posts", JSON.stringify(await hit("/posts", { method: "DELETE" })));
const r = await fetch(new URL("/old", server.url), { redirect: "manual" });
console.log("/old", r.status, r.headers.get("location"));
const s = await fetch(new URL("/static", server.url));
console.log("static header", s.headers.get("x-ready"), await s.text());
// server.fetch reaches the fetch handler alone, the routes being the network's (Bun's doFetch, server_body.rs's on_fetch; JS11.4 D2)
console.log("server.fetch", await (await server.fetch(new Request("http://example.invalid/api/users/7"))).text());
server.reload({
  routes: { "/version": () => new Response("v2") },
  fetch: () => new Response("reloaded fallback"),
});
console.log("after reload", JSON.stringify(await hit("/version")), JSON.stringify(await hit("/nowhere")));
console.log("pending", server.pendingRequests, server.pendingWebSockets);
await server.stop();
console.log("stopped");
try {
  await fetch(new URL("/static", server.url));
  console.log("still served");
} catch (e: any) {
  console.log("refused after stop", e.code);
}
