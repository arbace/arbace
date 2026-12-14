// The notes server (doc/js/SPEC.md §17.2's JS10.10): Bun.serve as a user's app writes it, from Bun's documented API
// (docs/runtime/http/server.mdx, routing.mdx, websockets.mdx) and the Streams standard (a ReadableStream body). Arbace's own
// code.
//
//   GET    /health              a static Response
//   GET    /api/notes[?tag=T]   the notes as JSON;            POST /api/notes   {title, body, tags}: 201, else 400
//   GET    /api/notes/:id       a note, else 404;             DELETE            204, else 404
//   GET    /api/summary         the server fetching its own /api/notes over the loopback, summed
//   GET    /stream/:n           n lines streamed as a ReadableStream body (chunked), one a timer tick
//   GET    /ws                  a WebSocket echo: text echoed upper-cased with a count, binary echoed reversed
//   else                         404 by the fetch fallback; a thrown error answered by the error handler
import type { Server } from "bun";
import { Notes, parseNote } from "./notes.ts";

const json = (v: unknown, status = 200) => Response.json(v, { status });

export function start(port = 0): Server {
  const notes = new Notes();
  const server: Server = Bun.serve({
    port,
    hostname: "127.0.0.1",
    routes: {
      "/health": new Response("ok\n", { headers: { "Content-Type": "text/plain;charset=utf-8", "X-App": "notes" } }),
      "/api/notes": {
        GET: req => {
          const tag = new URL(req.url).searchParams.get("tag");
          return json(notes.list(tag ?? undefined));
        },
        POST: async req => {
          let body: unknown;
          try {
            body = await req.json();
          } catch {
            return json({ error: "the body is not JSON" }, 400);
          }
          const p = parseNote(body);
          if (typeof p === "string") return json({ error: "a note needs " + p }, 400);
          return json(notes.add(p.title, p.body, p.tags), 201);
        },
      },
      "/api/notes/:id": {
        GET: req => {
          const n = notes.get(Number(req.params.id));
          return n ? json(n) : json({ error: "no note " + req.params.id }, 404);
        },
        DELETE: req => (notes.remove(Number(req.params.id)) ? new Response(null, { status: 204 }) : json({ error: "no note " + req.params.id }, 404)),
      },
      "/api/summary": async () => {
        const r = await fetch(new URL("/api/notes", server.url));
        const all = (await r.json()) as { title: string; tags: string[] }[];
        const tags = [...new Set(all.flatMap(n => n.tags))].sort();
        return json({ count: all.length, titles: all.map(n => n.title), tags, via: r.status });
      },
      "/stream/:n": req => {
        const n = Math.min(Number(req.params.n) || 0, 100);
        let i = 0;
        const body = new ReadableStream<Uint8Array>({
          async pull(c) {
            if (i === n) {
              c.close();
              return;
            }
            await Bun.sleep(5);
            i++;
            c.enqueue(new TextEncoder().encode("line " + i + " of " + n + "\n"));
          },
        });
        return new Response(body, { headers: { "Content-Type": "text/plain;charset=utf-8" } });
      },
      "/boom": () => {
        throw new Error("the handler failed");
      },
    },
    fetch(req, srv) {
      const url = new URL(req.url);
      if (url.pathname === "/ws") {
        if (srv.upgrade(req, { data: { count: 0 } })) return undefined;
        return new Response("a WebSocket handshake expected\n", { status: 426 });
      }
      return new Response("no route " + req.method + " " + url.pathname + "\n", { status: 404 });
    },
    error(e) {
      return new Response("error: " + e.message + "\n", { status: 500 });
    },
    websocket: {
      open(ws) {
        ws.send("welcome");
      },
      message(ws, msg) {
        const d = ws.data as { count: number };
        d.count++;
        if (typeof msg === "string") ws.send(d.count + " " + msg.toUpperCase());
        else ws.send(new Uint8Array(msg).reverse());
      },
      close(ws, code, reason) {
        console.log("server: socket closed", code, reason, "after", (ws.data as { count: number }).count, "messages");
      },
    },
  });
  return server;
}
