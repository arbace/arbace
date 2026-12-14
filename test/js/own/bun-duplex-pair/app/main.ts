// JS11.4 (node:stream's duplexPair): what is written to one side is read from the other, both ways; the writer sees the reader's
// backpressure (a write is done when the other side has read on, the next ones wait behind the high water mark); end() is the
// other side's 'end', its own 'finish' after that; destroy with an error closes the other side without it, without an error it
// ends the other's reading.
import { duplexPair, Duplex } from "node:stream";
import { once } from "node:events";
import * as stream from "node:stream";

const tick = () => new Promise((r) => setImmediate(r));

{
  const [a, b] = duplexPair();
  console.log("both Duplex:", a instanceof Duplex && b instanceof Duplex, "on the default export:", (stream as any).default.duplexPair === duplexPair);
  a.write("to b");
  b.write("to a");
  const [[atB], [atA]] = await Promise.all([once(b, "data"), once(a, "data")]);
  console.log("b read:", String(atB), "| a read:", String(atA));
}
{
  const [a, b] = duplexPair({ highWaterMark: 4 });
  const done: string[] = [];
  const took = ["abcd", "efgh", "ij"].map((s) => a.write(s, () => done.push(s)));
  await tick();
  console.log("write says:", took.join(" "), "| need drain:", a.writableNeedDrain, "| done before a read:", done.join(" ") || "none");
  const got: string[] = [];
  b.on("readable", () => {
    let c;
    while ((c = b.read()) !== null) got.push(String(c));
  });
  await once(a, "drain");
  console.log("read:", got.join(" "), "| done:", done.join(" "));
}
{
  const [a, b] = duplexPair();
  const events: string[] = [];
  a.on("finish", () => events.push("a finish"));
  b.on("end", () => events.push("b end"));
  a.end("last");
  await tick();
  events.push("b reads");
  b.on("data", (c) => events.push("b data " + c));
  await once(a, "finish");
  console.log("end:", events.join(", "), "| b still writable:", b.writable);
}
{
  const [a, b] = duplexPair();
  const events: string[] = [];
  a.on("error", (e) => events.push("a error " + e.message));
  b.on("error", (e) => events.push("b error " + e.message));
  a.destroy(new Error("boom"));
  await once(b, "close");
  console.log("destroy(err):", events.join(", "), "| b destroyed:", b.destroyed);
}
{
  const [a, b] = duplexPair();
  const ended = once(b, "end");
  b.resume();
  a.destroy();
  await ended;
  console.log("destroy(): b ended, a destroyed:", a.destroyed);
}
