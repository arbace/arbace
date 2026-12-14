// Bun's fetch client reserving a body of a known length once (JS11.4 QD; fetch-leak.test.ts, "fetch().arrayBuffer() of a
// large Content-Length body peaks at ~1x the payload"): a 96 MiB body with its Content-Length read by arrayBuffer() in a
// child process grows the child's resident set by about the body (one buffer of the length, filled as the bytes arrive),
// under 1.5x; bytes() the same; the bytes as they were sent; a body of no length (chunked) and one taken by a reader after
// some of it was queued still read whole and right. A resident set depends on when the collector runs, so the child makes a small
// fetch first and the least of three children's counts: a client that does not reserve the length is near 3x in every one.
import net from "node:net";

const size = 96 * 1024 * 1024;
const chunk = Buffer.alloc(256 * 1024);
for (let i = 0; i < chunk.length; i++) chunk[i] = (i * 31) & 0xff;
const server = net.createServer(socket => {
  socket.on("error", () => {});
  socket.once("data", d => {
    const chunked = String(d).startsWith("GET /chunked");
    if (String(d).startsWith("GET /small")) return void socket.end("HTTP/1.1 200 OK\r\nContent-Length: 5\r\nConnection: close\r\n\r\nsmall");
    socket.write(`HTTP/1.1 200 OK\r\n${chunked ? "Transfer-Encoding: chunked" : "Content-Length: " + size}\r\nConnection: close\r\n\r\n`);
    let sent = 0;
    const pump = () => {
      while (sent < size) {
        const n = Math.min(chunk.length, size - sent);
        sent += n;
        const part = n === chunk.length ? chunk : chunk.subarray(0, n);
        let ok = true;
        if (chunked) ok = socket.write(n.toString(16) + "\r\n") && ok;
        ok = socket.write(part) && ok;
        if (chunked) ok = socket.write("\r\n") && ok;
        if (!ok) return void socket.once("drain", pump);
      }
      socket.end(chunked ? "0\r\n\r\n" : undefined);
    };
    pump();
  });
});
await new Promise<void>(r => server.listen(0, "127.0.0.1", r));
const url = `http://127.0.0.1:${(server.address() as net.AddressInfo).port}/`;

const child = `
  const [url, how] = process.argv.slice(1);
  const size = ${size};
  await (await fetch(url + "small")).arrayBuffer();
  Bun.gc(true);
  const before = process.memoryUsage.rss();
  const res = await fetch(url + how);
  let buf;
  if (how === "late") {
    await Bun.sleep(50);
    buf = new Uint8Array(await res.arrayBuffer());
  } else buf = how === "bytes" ? await res.bytes() : new Uint8Array(await res.arrayBuffer());
  const after = process.memoryUsage.rss();
  let ok = buf.length === size;
  for (let i = 0; ok && i < size; i += 4099) if (buf[i] !== ((i % (256 * 1024)) * 31 & 0xff)) ok = false;
  console.log(JSON.stringify({ ok, ratio: (after - before) / size }));
`;
for (const how of ["arrayBuffer", "bytes", "late", "chunked"]) {
  let r: any = {}, err = "";
  for (let run = 0; run < 3 && !(how === "chunked" ? r.ok : r.ok && r.ratio < 1.5); run++) {
    await using p = Bun.spawn({ cmd: [process.execPath, "-e", child, url, how], stdout: "pipe", stderr: "pipe" });
    const [out, e] = await Promise.all([p.stdout.text(), p.stderr.text()]);
    await p.exited;
    err = e;
    try { r = JSON.parse(out); } catch { console.log(how + " raw: " + JSON.stringify(out.slice(0, 300))); }
    if (!r.ok) break;
  }
  const peak = how === "chunked" ? "" : " peak under 1.5x: " + (r.ratio < 1.5);
  console.log(how + ": bytes right: " + r.ok + peak + (err ? " stderr: " + err.trim().split("\n")[0] : ""));
}
server.close();
