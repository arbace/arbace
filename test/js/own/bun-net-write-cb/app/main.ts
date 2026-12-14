// node:net: every write's callback is called once, also when the connection goes while the write waits, and before 'close'
// (JS11.4 STR; Bun's serve-pending-promise-abort-leak.test.ts writes to a server that has answered 413 and closed).
import { connect, createServer } from "node:net";

// a peer that reads nothing, then resets: the writes after the first wait in the socket
let peer: any, over = false;
const peers: any[] = [];
const server = createServer({ pauseOnConnect: true }, s => {
  peer = s;
  s.on("error", () => {});
  // a paused socket that nobody reads does not see its end: each is destroyed at the program's
  if (over) s.destroy();
  else peers.push(s);
});
await new Promise<void>(r => server.listen(0, "127.0.0.1", r));
const { port } = server.address() as any;

async function cut(how: (s: any) => void): Promise<string> {
  const s = connect(port, "127.0.0.1");
  await new Promise<void>(r => s.once("connect", r));
  while (!peer) await Bun.sleep(1);
  let called = 0, failed = 0, atClose = -1;
  const total = 64, piece = Buffer.alloc(1 << 20);
  const closed = new Promise<void>(r => s.once("close", () => { atClose = called; r(); }));
  s.on("error", () => {});
  for (let i = 0; i < total; i++) s.write(piece, e => { called++; if (e) failed++; });
  await Bun.sleep(50);
  const before = called;
  how(s);
  await closed;
  peer = undefined;
  return `${called}/${total} called, ${before < total ? "some waited" : "none waited"}, at close ${atClose}, with an error ${failed > 0}`;
}
console.log("destroyed here:", await cut(s => s.destroy()));
console.log("reset by the peer:", await cut(() => peer.resetAndDestroy()));

// a connection that never comes: the write that waited for it is told
const refused = connect(port, "127.0.0.1");
server.close();
const told = new Promise(r => refused.on("error", () => {}).write("x", (e: any) => r(e?.code)));
refused.destroy();
console.log("never connected:", await told);
over = true;
for (const p of peers) p.destroy();
