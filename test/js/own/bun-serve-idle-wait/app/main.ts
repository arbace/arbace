// A connection that waits for its request is not closed while JavaScript runs (queue 677, the user's 677-D3 (a)): a server of
// idleTimeout 1 and a client of the program's own, connected, whose request is written only after the loop was held for 2 s, by a
// timer and then by a handler; each request is still served. The fault idle-wait-at-once (the wait closed at the idle time, as
// before) closes each connection 1 s after it came, while the loop is held: no answer. The stall is twice the idle time, so the
// verdict does not depend on the host's speed.
import net from "node:net";

const hold = (ms: number) => { const t = performance.now(); while (performance.now() - t < ms); };
const request = (path: string) => `GET ${path} HTTP/1.1\r\nHost: localhost\r\nConnection: close\r\n\r\n`;

let waiting: net.Socket | undefined;
using server = Bun.serve({
  port: 0,
  idleTimeout: 1,
  fetch(req) {
    const path = new URL(req.url).pathname;
    if (path === "/hold") {
      hold(2000);
      waiting!.write(request("/after-handler"));
    }
    return new Response("served " + path);
  },
});

const open = () => new Promise<net.Socket>((resolve, reject) => {
  const c = net.connect(server.port, "127.0.0.1", () => resolve(c));
  c.once("error", reject);
});
// the answer's status line and body, or how the connection ended without one
const answer = (c: net.Socket) => new Promise<string>(resolve => {
  let got = "";
  c.on("data", d => (got += d));
  c.on("error", (e: NodeJS.ErrnoException) => resolve("error " + e.code));
  c.on("close", () => resolve(got ? got.split("\r\n")[0] + " / " + got.slice(got.indexOf("\r\n\r\n") + 4) : "closed, no answer"));
});

// a timer holds the loop for 2 s between the connection and its request
{
  const c = await open(), a = answer(c);
  setTimeout(() => { hold(2000); c.write(request("/after-timer")); }, 0);
  console.log("a request after a timer's stall:", await a);
}

// a handler holds the loop for 2 s and writes the waiting client's request at its end
{
  waiting = await open();
  const a = answer(waiting);
  const held = await fetch(new URL("/hold", server.url)).then(r => r.text());
  console.log("the handler that held the loop:", held);
  console.log("a request after a handler's stall:", await a);
}
