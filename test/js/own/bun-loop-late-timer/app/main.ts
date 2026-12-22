// A late timer runs before the completions queued behind it (queue 677, the user's 677-D3 (a)): 16 node:net clients each write a
// byte to a server of the program's own while the loop is held for 400 ms, so their 16 reads are queued as completions when the
// loop turns again, behind a timer of 1 ms that is then 400 ms late. Node's and Bun's loops run their due timers once a turn: the
// timer runs before any of the reads. The fault timers-behind-io (every queued completion first, as before) runs the reads first.
// Judged by order, not by time: the stall is four times the rule's 100 ms.
import net from "node:net";

const hold = (ms: number) => { const t = performance.now(); while (performance.now() - t < ms); };
const N = 16;

let got = 0, accepted = 0;
let allIn = () => {}, allRead = () => {};
const server = net.createServer(s => {
  if (++accepted === N) allIn();
  s.on("data", () => { if (++got === N) allRead(); });
});
await new Promise<void>(r => server.listen(0, "127.0.0.1", r));
const port = (server.address() as net.AddressInfo).port;

const connected = new Promise<void>(r => (allIn = r));
const clients = await Promise.all(Array.from({ length: N }, () => new Promise<net.Socket>(r => {
  const c = net.connect(port, "127.0.0.1", () => r(c));
})));
await connected;

const read = new Promise<void>(r => (allRead = r));
const timer = new Promise<number>(r => setTimeout(() => r(got), 1));
for (const c of clients) c.write("x");
hold(400);
const before = await timer;
await read;
console.log("reads before the late timer:", before === 0 ? "none" : "some");
console.log("reads in all:", got);
for (const c of clients) c.destroy();
server.close();
