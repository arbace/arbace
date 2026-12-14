// Bun.serve's and node:http's request framing as Bun's server decides it (JS11.4 QD; Bun's request-smuggling.test.ts and
// serve.test.ts): every request whose body two readers could frame differently is refused with 400 before a handler sees it
// (Transfer-Encoding lists beside or after chunked, Transfer-Encoding with Content-Length, unequal or empty Content-Length, an
// empty line before the request line, a trailer section where the last chunk's CRLF belongs), node:http keeping llhttp's own
// leniencies (a coding before chunked, an empty Transfer-Encoding field), and request.url made from the Host field only when it
// holds an authority's bytes (an absolute form's authority never trusted, routed by its path).
import net from "node:net";
import { createServer } from "node:http";

const seen: string[] = [];
using server = Bun.serve({
  port: 0,
  routes: { "/admin/secret": req => new Response("route " + req.url) },
  async fetch(req) {
    const body = req.method === "POST" ? await req.text() : "";
    seen.push(new URL(req.url, "http://x").pathname);
    return new Response(req.url + (body ? " body=" + body : ""));
  },
});

function raw(port: number, payload: string): Promise<string> {
  return new Promise(resolve => {
    const c = net.connect(port, "127.0.0.1", () => c.write(Buffer.from(payload, "latin1")));
    let out = "";
    c.on("data", d => (out += d.toString("latin1")));
    c.on("error", () => {});
    c.on("close", () => resolve(out));
  });
}
const status = (r: string) => r.match(/^HTTP\/1\.[01] (\d{3})/)?.[1] ?? "none";
const body = (r: string) => r.slice(r.indexOf("\r\n\r\n") + 4);
const post = (fields: string, rest: string) => `POST /a HTTP/1.1\r\nHost: h\r\nConnection: close\r\n${fields}\r\n${rest}`;
const chunked5 = "5\r\nhello\r\n0\r\n\r\n";

const serveCases: [string, string][] = [
  ["TE gzip, chunked", post("Transfer-Encoding: gzip, chunked\r\n", chunked5)],
  ["TE identity, chunked", post("Transfer-Encoding: identity, chunked\r\n", chunked5)],
  ["TE chunked, chunked", post("Transfer-Encoding: chunked, chunked\r\n", chunked5)],
  ["TE gzip + TE chunked", post("Transfer-Encoding: gzip\r\nTransfer-Encoding: chunked\r\n", chunked5)],
  ["TE chunked + empty TE", post("Transfer-Encoding: chunked\r\nTransfer-Encoding:\r\n", chunked5)],
  ["TE chunked-false", post("Transfer-Encoding: chunked-false\r\n", chunked5)],
  ["TE empty alone", post("Transfer-Encoding:\r\n", "")],
  ["empty TE, then chunked", post("Transfer-Encoding:\r\nTransfer-Encoding: chunked\r\n", chunked5)],
  ["TE chunked with CL", post("Transfer-Encoding: chunked\r\nContent-Length: 5\r\n", chunked5)],
  ["CL empty then CL 5", post("Content-Length:\r\nContent-Length: 5\r\n", "hello")],
  ["CL 5, 5", post("Content-Length: 5, 5\r\n", "hello")],
  ["CL 5 and CL 05", post("Content-Length: 5\r\nContent-Length: 05\r\n", "hello")],
  ["CL 5 twice", post("Content-Length: 5\r\nContent-Length: 5\r\n", "hello")],
  ["HTTP/1.0 with TE", "POST /a HTTP/1.0\r\nTransfer-Encoding: chunked\r\n\r\n" + chunked5],
  ["leading CRLF", "\r\nGET /a HTTP/1.1\r\nHost: h\r\nConnection: close\r\n\r\n"],
  ["leading LF", "\nGET /a HTTP/1.1\r\nHost: h\r\nConnection: close\r\n\r\n"],
  ["trailer smuggling", post("Transfer-Encoding: chunked\r\n", "0\r\nX:POST /admin HTTP/1.1\r\nHost: h\r\nContent-Length: 5\r\n\r\nadmin")],
  ["Host a b", "GET /p HTTP/1.1\r\nHost: a b\r\nConnection: close\r\n\r\n"],
  ["Host Example.COM:8080", "GET /p HTTP/1.1\r\nHost: Example.COM:8080\r\nConnection: close\r\n\r\n"],
  ["Host empty", "GET /p HTTP/1.1\r\nHost:\r\nConnection: close\r\n\r\n"],
  ["Host with DEL", "GET /p HTTP/1.1\r\nHost: a\x7fb\r\nConnection: close\r\n\r\n"],
  ["HTTP/1.0 no Host", "GET /p HTTP/1.0\r\n\r\n"],
  ["absolute form", "GET https://spoofed.example/admin/secret?q=1 HTTP/1.1\r\nHost: real.example\r\nConnection: close\r\n\r\n"],
];
for (const [name, payload] of serveCases) {
  const r = await raw(server.port!, payload);
  console.log("Bun.serve " + name + ": " + status(r) + (status(r) === "200" ? " " + body(r) : ""));
}
console.log("handler saw /admin:", seen.includes("/admin"));

const node = createServer((req, res) => {
  const chunks: Buffer[] = [];
  req.on("data", c => chunks.push(c));
  req.on("end", () => res.end("body=" + Buffer.concat(chunks).toString("latin1")));
});
await new Promise<void>(r => node.listen(0, "127.0.0.1", r));
const nport = (node.address() as net.AddressInfo).port;
const nodeCases: [string, string][] = [
  ["TE chunked, chunked", post("Transfer-Encoding: chunked, chunked\r\n", chunked5)],
  ["TE chunked,chunked", post("Transfer-Encoding: chunked,chunked\r\n", chunked5)],
  ["TE chunked + TE chunked", post("Transfer-Encoding: chunked\r\nTransfer-Encoding: chunked\r\n", chunked5)],
  ["TE gzip, chunked", post("Transfer-Encoding: gzip, chunked\r\n", chunked5)],
  ["empty TE, CL 5", post("Transfer-Encoding:\r\nContent-Length: 5\r\n", "hello")],
  ["CL 5, empty TE", post("Content-Length: 5\r\nTransfer-Encoding:\r\n", "hello")],
  ["TE chunked with CL", post("Transfer-Encoding: chunked\r\nContent-Length: 5\r\n", chunked5)],
  ["CL 5, 5", post("Content-Length: 5, 5\r\n", "hello")],
];
for (const [name, payload] of nodeCases) {
  const r = await raw(nport, payload);
  console.log("node:http " + name + ": " + status(r) + (status(r) === "200" ? " " + body(r) : ""));
}
node.close();
