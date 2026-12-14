// A round of immediates looks at the sockets: 400 round trips of one byte over node:net beside a loop that goes from one immediate to
// the next, the turns of that loop counted until the echo is heard (JS11.4; serve-direct-readable-stream.test.ts's generator, whose 50
// rounds were over before its client's hang-up was seen). The program ends by itself on an immediate: one that has run keeps no process
// alive (setImmediate.test.js's "should not keep the process alive forever", which our start is too slow to show in its 500 ms).
import net from "node:net";

const server = net.createServer(s => s.on("data", d => s.write(d)));
await new Promise<void>(r => server.listen(0, "127.0.0.1", r));
const client = net.connect((server.address() as net.AddressInfo).port, "127.0.0.1");
client.setNoDelay(true);
await new Promise<void>(r => client.on("connect", r));

// a round trip gives up after 2,000 turns, and the rest with it
let turns = 0, going = true, from = 0, heard = () => {};
(function turn() { turns++; if (turns - from > 2000) heard(); if (going) setImmediate(turn); })();

const late: number[] = [];
for (let i = 0; i < 400 && !late.some(n => n > 2000); i++) {
  from = turns;
  await new Promise<void>(r => { heard = r; client.once("data", r); client.write("x"); });
  if (turns - from > 30) late.push(turns - from);
}
going = false;
console.log("round trips over 30 turns:", late.length === 0 ? "none of 400" : late.join(" "));
client.destroy();
server.close();
setImmediate(() => { console.log("the last immediate"); return { a: 1 }; });
