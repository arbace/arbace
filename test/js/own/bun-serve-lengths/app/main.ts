// The forms of a Content-Length (JS11.4 CHUNKS; RFC 9110 §8.6, RFC 9112 §6.3): 1*DIGIT and nothing else is a length. Any other
// value is refused, never read as some number: by Bun.serve and node:http's server with 400 and the connection closed, so that the
// bytes after the request are read by nobody (each request below is followed by a second one, to /smuggled), and by fetch and
// node:http's client with an error. A length too great for a body is refused too (2^59 and more by Bun's server; what wraps round to
// 5 in 32, 63 or 64 bits among them), one past maxRequestBodySize answered 413.
import net from "node:net";
import { createServer, get } from "node:http";

const seen: string[] = [];
using server = Bun.serve({
  port: 0,
  async fetch(req) {
    seen.push(new URL(req.url).pathname);
    return new Response("body=" + (await req.text()));
  },
});
const node = createServer((req, res) => {
  seen.push(req.url!);
  const chunks: Buffer[] = [];
  req.on("data", c => chunks.push(c));
  req.on("end", () => res.end("body=" + Buffer.concat(chunks).toString("latin1")));
});
await new Promise<void>(r => node.listen(0, "127.0.0.1", r));

// raw: every byte the peer answers with until it closes
function raw(port: number, payload: string): Promise<string> {
  return new Promise(resolve => {
    const c = net.connect(port, "127.0.0.1", () => c.write(Buffer.from(payload, "latin1")));
    let out = "";
    c.on("data", d => (out += d.toString("latin1")));
    c.on("error", () => {});
    c.on("close", () => resolve(out));
  });
}
const answers = (r: string) => [...r.matchAll(/HTTP\/1\.1 (\d{3})/g)].map(m => m[1]).join(" ") || "none";
const show = (v: string) => JSON.stringify(v).replace(/[\x7f-\xff]/g, c => "\\x" + c.charCodeAt(0).toString(16));

// refused by both servers and both clients: [the field's value, or values]
const refused: string[][] = [
  ["+5"], ["-5"], ["-0"], ["0x5"], ["0b101"], ["5 5"], ["5_0"], ["5'0"], ["5.0"], ["5e0"], ["5,"], ["5, 5"], ["5,6"], ["5;"], ["five"], [""],
  ["5\xa0"], ["\xa05"], ["\xc2\x855"], ["\xd9\xa5"], ["5\x7f"], ["5\x0b"],
  ["18446744073709551621"], ["9223372036854775813"], ["-18446744073709551611"], ["576460752303423488"], ["0000000000000000005"],
  ["5", "6"], ["", "5"], ["5", ""], ["5", "+5"],
];
const fields = (vs: string[]) => vs.map(v => "Content-Length: " + v + "\r\n").join("");
const after = "GET /smuggled HTTP/1.1\r\nHost: h\r\nConnection: close\r\n\r\n";
for (const vs of refused) {
  const req = "POST /a HTTP/1.1\r\nHost: h\r\n" + fields(vs) + "\r\nhello" + after;
  console.log("refused", vs.map(show).join(" + ") + ":", "Bun.serve", answers(await raw(server.port!, req)), "node:http",
    answers(await raw((node.address() as net.AddressInfo).port, req)));
}
console.log("seen:", JSON.stringify(seen));

// accepted: the same body read, and the request after it answered
for (const vs of [["5"], ["05"], ["000000000000000005"], ["  5\t "], ["5", "5"]]) {
  const req = "POST /a HTTP/1.1\r\nHost: h\r\n" + fields(vs) + "\r\nhello" + after;
  for (const [name, port] of [["Bun.serve", server.port!], ["node:http", (node.address() as net.AddressInfo).port]] as const) {
    const r = await raw(port, req);
    console.log("accepted", vs.map(show).join(" + ") + ":", name, answers(r), JSON.stringify(r.match(/body=\w*/g)));
  }
}
console.log("accepted \"0\":", answers(await raw(server.port!, "POST /a HTTP/1.1\r\nHost: h\r\nContent-Length: 0\r\n\r\n" + after)));
// a length, though of no body this server takes
for (const v of ["4294967301", "576460752303423487"]) {
  console.log("too large", v + ":", answers(await raw(server.port!, "POST /a HTTP/1.1\r\nHost: h\r\nContent-Length: " + v + "\r\n\r\nhello" + after)));
}

// the clients' reading of a response's
let head = "";
const origin = net.createServer(s => {
  s.on("error", () => {});
  s.once("data", () => s.end(Buffer.from("HTTP/1.1 200 OK\r\n" + head + "\r\nhello", "latin1")));
});
await new Promise<void>(r => origin.listen(0, "127.0.0.1", r));
const url = "http://127.0.0.1:" + (origin.address() as net.AddressInfo).port + "/";
const viaFetch = () => fetch(url, { keepalive: false }).then(r => r.text(), e => e.code);
const viaGet = () => new Promise<string>(resolve => {
  const r = get(url, { agent: false }, res => {
    let t = "";
    res.on("data", d => (t += d)).on("end", () => resolve(t)).on("error", () => resolve("error"));
  });
  r.on("error", () => resolve("error"));
});
const wrong: string[] = [];
for (const vs of refused) {
  head = fields(vs);
  // a control byte in a field's value is the head's failure, not the length's
  const want = /[\x00-\x08\x0a-\x1f\x7f]/.test(vs.join("")) ? "Malformed_HTTP_Response" : "InvalidContentLength";
  const f = await viaFetch(), g = await viaGet();
  if (f !== want || g !== "error") wrong.push(vs.map(show).join(" + ") + ": fetch " + f + ", http.get " + g);
}
console.log("clients refuse", refused.length - wrong.length, "of", refused.length, wrong.join("; "));
for (const vs of [["5"], ["05"], ["  5\t "], ["5", "5"]]) {
  head = fields(vs);
  console.log("clients take", vs.map(show).join(" + ") + ":", await viaFetch(), await viaGet());
}
origin.close();
node.close();
