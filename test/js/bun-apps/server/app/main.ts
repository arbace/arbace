// The notes server's run (doc/js/SPEC.md §17.2's JS10.10): the server started on a free loopback port and driven by its own
// client, as a user's smoke test would: the routes, a streamed body, the WebSocket echo, the server's fetch of itself, stop.
import { start } from "./server.ts";

const server = start(0);
console.log("listening on 127.0.0.1:", server.port > 0, server.hostname);

async function show(label: string, path: string, init?: RequestInit) {
  const r = await fetch(new URL(path, server.url), init);
  const type = r.headers.get("content-type");
  const text = r.status === 204 ? "" : await r.text();
  console.log(label + ":", r.status, type ?? "-", text.trimEnd());
  return r;
}

const health = await show("health", "/health");
console.log("health header:", health.headers.get("x-app"));
const post = (note: unknown) =>
  show("post", "/api/notes", { method: "POST", headers: { "Content-Type": "application/json" }, body: JSON.stringify(note) });
await post({ title: "Groceries", body: "eggs, flour", tags: ["home"] });
await post({ title: " Release ", body: "tag v1", tags: ["work", "urgent"] });
await post({ title: "Taxes", body: "file by April", tags: ["home", "urgent"] });
await post({ title: "", body: "x" });
await show("post (not JSON)", "/api/notes", { method: "POST", body: "{not json" });
await show("list", "/api/notes");
await show("list tag=urgent", "/api/notes?tag=urgent");
await show("get 2", "/api/notes/2");
await show("delete 1", "/api/notes/1", { method: "DELETE" });
await show("delete 1 again", "/api/notes/1", { method: "DELETE" });
await show("get 1", "/api/notes/1");
await show("summary", "/api/summary");
await show("boom", "/boom");
await show("unknown", "/nowhere?x=1", { method: "PUT" });
await show("ws without upgrade", "/ws");

// the streamed body, read chunk by chunk
const s = await fetch(new URL("/stream/5", server.url));
console.log("stream:", s.status, "transfer-encoding", s.headers.get("transfer-encoding"), "content-length", s.headers.get("content-length"));
const reader = s.body!.getReader();
const dec = new TextDecoder();
let text = "";
for (;;) {
  const { done, value } = await reader.read();
  if (done) break;
  text += dec.decode(value, { stream: true });
}
console.log(text.trimEnd());

// the WebSocket echo
const ws = new WebSocket(new URL("/ws", server.url).href.replace(/^http/, "ws"));
ws.binaryType = "arraybuffer";
const got: string[] = [];
await new Promise<void>((resolve, reject) => {
  ws.onerror = () => reject(new Error("socket error"));
  ws.onmessage = e => {
    got.push(typeof e.data === "string" ? e.data : "bytes " + [...new Uint8Array(e.data)].join(","));
    if (e.data === "welcome") ws.send("hello");
    else if (e.data === "1 HELLO") ws.send(new Uint8Array([1, 2, 3]));
    else if (typeof e.data !== "string") ws.send("bye");
    else ws.close(1000, "done");
  };
  ws.onclose = e => {
    got.push("closed " + e.code + " clean " + e.wasClean);
    resolve();
  };
});
console.log("ws:", got.join(" | "));

await server.stop();
console.log("stopped");
