// WebSocket over Bun.serve's upgrade and the WebSocket client (doc/js/SPEC.md §17.2's JS10.7; RFC 6455; Bun's
// docs/runtime/http/websockets.mdx): the handshake's bytes on a raw socket, upgrade with data and headers, open, message
// (text and binary), pub/sub, ping and pong, close codes both ways, a fragmented message and a protocol error from a raw
// client, pendingWebSockets; all on the loopback.
const log = [];
const server = Bun.serve({
  port: 0,
  fetch(req, server) {
    const url = new URL(req.url);
    if (server.upgrade(req, { data: { name: url.searchParams.get("name") || "raw" }, headers: { "X-Room": "lobby" } })) return;
    return new Response("Upgrade failed", { status: 500 });
  },
  websocket: {
    open(ws) {
      log.push("open " + ws.data.name);
      ws.subscribe("chat");
      ws.send("hello " + ws.data.name);
    },
    message(ws, msg) {
      if (typeof msg !== "string") { log.push(ws.data.name + " binary " + Array.from(msg).join(",")); ws.send(msg); return; }
      log.push(ws.data.name + " text " + msg);
      if (msg === "count") ws.send("subscribers " + server.subscriberCount("chat") + ", sockets " + server.pendingWebSockets);
      else if (msg === "leave") ws.close(4001, "asked to leave");
      else server.publish("chat", ws.data.name + ": " + msg);
    },
    ping(ws, data) { log.push(ws.data.name + " ping " + new TextDecoder().decode(data)); },
    close(ws, code, reason) { log.push("close " + ws.data.name + " " + code + " " + JSON.stringify(reason)); },
  },
});
const url = "ws://localhost:" + server.port + "/";

function client(name, script) {
  return new Promise(resolve => {
    const ws = new WebSocket(url + "?name=" + name);
    ws.binaryType = "arraybuffer";
    const seen = [];
    ws.onopen = () => { seen.push("open"); script(ws, "open"); };
    ws.onmessage = e => {
      seen.push(typeof e.data === "string" ? e.data : "bytes " + Array.from(new Uint8Array(e.data)).join(","));
      script(ws, e.data);
    };
    ws.onclose = e => { seen.push("closed " + e.code + " " + JSON.stringify(e.reason) + " clean " + e.wasClean); resolve(seen); };
  });
}

let bob, annWs;
const ann = client("ann", (ws, m) => {
  if (m === "hello ann") {
    annWs = ws;
    bob = client("bob", (ws2, m2) => {
      if (m2 === "hello bob") { ws2.send("count"); }
      else if (typeof m2 === "string" && m2.startsWith("subscribers")) { ws2.send("hi all"); }
      else if (m2 === "bob: hi all") { ws2.send(new Uint8Array([7, 8, 9])); }
      else if (typeof m2 !== "string") { ws2.send("leave"); }
    });
  }
});
await new Promise(r => { const t = setInterval(() => { if (bob) { clearInterval(t); r(); } }, 1); });
console.log("bob:", (await bob).join(" | "));
// ann closes once the server has logged bob's close (its handshake ends after bob's client saw it), so the log's order is fixed
await new Promise(r => {
  const t = setInterval(() => { if (log.some(l => l.startsWith("close bob"))) { clearInterval(t); r(); } }, 1);
});
annWs.close(1000, "done");
console.log("ann:", (await ann).join(" | "));

function raw(bytes) {
  return new Promise(resolve => {
    const parts = [];
    Bun.connect({ hostname: "127.0.0.1", port: server.port, socket: {
      open(s) { for (const b of bytes) s.write(b); },
      data(s, d) { parts.push(d); },
      close() {
        const all = new Uint8Array(parts.reduce((n, p) => n + p.length, 0));
        let o = 0;
        for (const p of parts) { all.set(p, o); o += p.length; }
        resolve(all);
      },
    } });
  });
}
const enc = new TextEncoder();
// a masked client frame: FIN and opcode, the mask bit and length, the mask key, the payload xored
function frame(op, payload, fin = true) {
  const key = [1, 2, 3, 4];
  const p = typeof payload === "string" ? enc.encode(payload) : payload;
  return new Uint8Array([(fin ? 0x80 : 0) | op, 0x80 | p.length, ...key, ...p.map((b, i) => b ^ key[i & 3])]);
}
const handshake = "GET /?name=raw HTTP/1.1\r\nHost: x\r\nUpgrade: websocket\r\nConnection: Upgrade\r\n" +
  "Sec-WebSocket-Key: dGhlIHNhbXBsZSBub25jZQ==\r\nSec-WebSocket-Version: 13\r\n\r\n";
const got = await raw([enc.encode(handshake), frame(1, "frag", false), frame(0, "mented"), frame(9, "p!"), frame(8, new Uint8Array([3, 232]))]);
let end = 0;
while (!(got[end] === 13 && got[end + 1] === 10 && got[end + 2] === 13 && got[end + 3] === 10)) end++;
const head = new TextDecoder().decode(got.subarray(0, end + 4));
console.log(head.replace(/Date: [^\r]*/, "Date: <now>").replace(/\r\n/g, "\\r\\n\n"));
const frames = [];
for (let i = end + 4; i < got.length;) {
  const op = got[i] & 15, n = got[i + 1] & 127;
  frames.push(op + ":" + JSON.stringify(new TextDecoder().decode(got.subarray(i + 2, i + 2 + n))));
  i += 2 + n;
}
console.log("server frames:", frames.join(" "));
const bad = await raw([enc.encode(handshake), new Uint8Array([0x81, 0x02, 0x68, 0x69])]);
const at = bad.indexOf(0x88);
console.log("an unmasked client frame: the server closes with", bad[at + 2] << 8 | bad[at + 3]);
const notWs = await fetch(server.url + "plain");
console.log("not a handshake:", notWs.status, await notWs.text());
await server.stop();
console.log(log.join("\n"));
console.log("pendingWebSockets", server.pendingWebSockets);
