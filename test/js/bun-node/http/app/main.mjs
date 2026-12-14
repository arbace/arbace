// node:http (doc/js/SPEC.md §17.2's JS10.13): a server and a client on loopback over node:net: the request's method, URL,
// headers (lowercased, duplicates joined) and body (Content-Length and chunked), the response's framing chosen as Node chooses
// it (end alone: Content-Length; writes: chunked; HEAD and 204: no body), Date, Connection and Keep-Alive after the program's
// headers, keep-alive with two requests on one connection, a malformed request answered 400, the client's request and get,
// fetch against the server, and the server's close.
import http from "node:http";
import net from "node:net";
const srv = http.createServer((req, res) => {
  let body = "";
  req.setEncoding("utf8");
  req.on("data", d => (body += d));
  req.on("end", () => {
    if (req.url === "/chunked") {
      res.writeHead(201, { "X-Kind": "chunked" });
      res.write("a");
      res.end("b");
    } else if (req.url === "/empty") {
      res.statusCode = 204;
      res.end();
    } else {
      res.setHeader("X-Got", [req.method, req.url, req.headers["x-dup"], req.httpVersion].join(" "));
      res.end("echo:" + body);
    }
  });
});
await new Promise(r => srv.listen(0, "127.0.0.1", r));
const port = srv.address().port;

// the bytes on the wire, read raw: two requests on one connection, then a malformed one
const raw = await new Promise(resolve => {
  const c = net.connect(port, "127.0.0.1");
  let got = "";
  c.on("data", d => (got += d));
  c.on("close", () => resolve(got));
  c.write("POST /a HTTP/1.1\r\nHost: x\r\nX-Dup: 1\r\nX-Dup: 2\r\nContent-Length: 3\r\n\r\nabc");
  c.write("GET /chunked HTTP/1.1\r\nHost: x\r\n\r\n");
  setTimeout(() => c.write("GET / HTTP/1.1\r\nBad Header\r\n\r\n"), 50);
});
console.log(raw.replace(/Date: [^\r]*/g, "Date: D").split("\r\n").join("|"));

const viaClient = await new Promise((resolve, reject) => {
  const req = http.request({ port, host: "127.0.0.1", method: "PUT", path: "/p?q=1", headers: { "X-Dup": "z" } }, res => {
    let d = "";
    res.setEncoding("utf8");
    res.on("data", c => (d += c));
    res.on("end", () => resolve([res.statusCode, res.statusMessage, res.headers["x-got"], res.headers["transfer-encoding"], d].join(" | ")));
  });
  req.on("error", reject);
  req.write("one,");
  req.end("two");
});
console.log(viaClient);
const viaGet = await new Promise(resolve =>
  http.get(`http://127.0.0.1:${port}/empty`, res => {
    res.resume();
    res.on("end", () => resolve(res.statusCode + " " + JSON.stringify(res.headers["content-length"])));
  }),
);
console.log(viaGet);
const viaFetch = await fetch(`http://127.0.0.1:${port}/chunked`, { method: "HEAD" });
console.log(viaFetch.status, viaFetch.headers.get("x-kind"), JSON.stringify(await viaFetch.text()));
http.globalAgent.destroy();
await new Promise(r => srv.close(r));
console.log("closed", http.STATUS_CODES[418], http.METHODS.includes("QUERY"));
