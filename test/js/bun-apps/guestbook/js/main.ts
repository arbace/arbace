// The guestbook (doc/js/SPEC.md §17.2's JS11.3; JSS21 (a)'s app): Bun.serve serves JS3's page build (public/, read through
// node:fs) and the guestbook's API over bun:sqlite (Bun's docs/runtime/http/server.mdx, routing.mdx, docs/runtime/sqlite.mdx).
// Arbace's own code, written from Bun's documented API.
//
//   GET  /api/entries   the entries, oldest first: [{id, name, message, at}]
//   POST /api/entries   {name, message} (1-40 and 1-280 characters, trimmed): 201 and the entry, else 400
//   GET  /...           public/'s files (a directory's index.html), else 404
//
// The environment: PORT (default 3000; 0 a free port), GUESTBOOK_HOST (default 127.0.0.1), GUESTBOOK_DB (default
// /data/guestbook.sqlite: a file on a writable mount), GUESTBOOK_PUBLIC (default /app/public). GUESTBOOK_CHECK=1 adds the
// check's two routes (POST /api/stop: the server stopped and the database closed, so the process ends; GET
// /api/external?url=URL: a fetch made by the app, its outcome as JSON); GUESTBOOK_SELFTEST=1 runs the self test
// (selftest.ts) against the server and stops.
import { readFileSync, statSync } from "node:fs";
import { Book, limits, valid } from "./book.js";

const env = process.env;
const port = Number(env.PORT ?? "3000");
const hostname = env.GUESTBOOK_HOST ?? "127.0.0.1";
const publicDir = env.GUESTBOOK_PUBLIC ?? "/app/public";
const checking = env.GUESTBOOK_CHECK === "1" || env.GUESTBOOK_SELFTEST === "1";

const types: Record<string, string> = {
  ".html": "text/html;charset=utf-8",
  ".js": "text/javascript;charset=utf-8",
  ".json": "application/json;charset=utf-8",
  ".wgsl": "text/plain;charset=utf-8",
  ".edn": "text/plain;charset=utf-8",
  ".wasm": "application/wasm",
};

function typeOf(p: string): string {
  const dot = p.lastIndexOf(".");
  return (dot > p.lastIndexOf("/") && types[p.slice(dot)]) || "application/octet-stream";
}

const notFound = () => new Response("Not Found\n", { status: 404, headers: { "Content-Type": "text/plain;charset=utf-8" } });

function publicFile(pathname: string): Response {
  let rel: string;
  try {
    rel = decodeURIComponent(pathname);
  } catch {
    return notFound();
  }
  if (rel.endsWith("/")) rel += "index.html";
  if (rel.split("/").some(s => s === ".." || s === ".")) return notFound();
  const file = publicDir + rel;
  try {
    if (!statSync(file).isFile()) return notFound();
    return new Response(readFileSync(file), { headers: { "Content-Type": typeOf(rel) } });
  } catch {
    return notFound();
  }
}

const book = new Book(env.GUESTBOOK_DB ?? "/data/guestbook.sqlite");

const routes: Record<string, any> = {
  "/api/entries": {
    GET: () => Response.json(book.list()),
    POST: async (req: Request) => {
      let body: unknown = null;
      try {
        body = await req.json();
      } catch {}
      const e = valid(body);
      if (!e) {
        return Response.json(
          { error: `a name of 1 to ${limits.name} characters and a message of 1 to ${limits.message}` },
          { status: 400 },
        );
      }
      return Response.json(book.add(e.name, e.message, new Date().toISOString()), { status: 201 });
    },
  },
};

if (checking) {
  routes["/api/stop"] = {
    POST: () => {
      setTimeout(() => {
        server.stop(true);
        book.close();
      }, 20);
      return Response.json({ stopping: true });
    },
  };
  routes["/api/external"] = {
    GET: async (req: Request) => {
      const url = new URL(req.url).searchParams.get("url") ?? "";
      try {
        const r = await fetch(url);
        return Response.json({ fetched: true, status: r.status });
      } catch (e: any) {
        return Response.json({ fetched: false, error: String(e?.name), code: e?.code ?? null });
      }
    },
  };
}

const server = Bun.serve({
  port,
  hostname,
  routes,
  fetch(req: Request) {
    if (req.method !== "GET" && req.method !== "HEAD") return new Response("Method Not Allowed\n", { status: 405 });
    return publicFile(new URL(req.url).pathname);
  },
});

if (env.GUESTBOOK_SELFTEST === "1") {
  console.log("guestbook: listening");
  const { selftest } = await import("./selftest.js");
  await selftest(server.url.href);
} else {
  console.log(`guestbook: listening on http://${hostname}:${server.port}/`);
}
