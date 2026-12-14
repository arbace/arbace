// The server's bytes as Bun writes them (doc/js/SPEC.md §17.2's JS10.7), read on a raw socket: the status line, header names
// as the program gave them (the common fields in their one spelling, Set-Cookie first), Date once, Content-Length or the
// chunked coding, keep-alive across pipelined requests, HEAD and 204 without content, and the errors a malformed request
// gets. The Date the server adds is masked; nothing else is.
const server = Bun.serve({
  port: 0,
  fetch(req) {
    const path = new URL(req.url, "http://x").pathname;
    switch (path) {
      case "/names":
        return new Response("names", {
          headers: [["x-lower-case", "1"], ["X-Upper-Mixed", "2"], ["content-TYPE", "text/x-mine"], ["Set-Cookie", "a=1"],
            ["set-cookie", "b=2"], ["etag", "\"e1\""], ["x-Custom", "3"]],
        });
      case "/date":
        return new Response("d", { headers: { date: "Mon, 01 Jan 2001 00:00:00 GMT" } });
      case "/stream": {
        let n = 0;
        return new Response(new ReadableStream({
          pull(c) { n++; c.enqueue(new TextEncoder().encode("x".repeat(n * 5))); if (n === 3) c.close(); },
        }));
      }
      case "/empty":
        return new Response(null, { status: 204, headers: { "X-Why": "nothing" } });
      case "/echo":
        return req.text().then(t => new Response(req.method + " " + t.length + " " + JSON.stringify(t.slice(0, 12)) + " " +
          [...req.headers.keys()].join(",")));
      default:
        return new Response("ok " + path);
    }
  },
});

function raw(text) {
  return new Promise((resolve, reject) => {
    const chunks = [];
    Bun.connect({ hostname: "127.0.0.1", port: server.port, socket: {
      open(s) { s.write(text); },
      data(s, d) { chunks.push(new TextDecoder().decode(d)); },
      close() { resolve(chunks.join("").replace(/\r\nDate: [A-Z][a-z]{2}, \d\d [A-Z][a-z]{2} 20[2-9]\d \d\d:\d\d:\d\d GMT\r\n/g, "\r\nDate: <now>\r\n")); },
      error(s, e) { reject(e); },
    } }).catch(reject);
  });
}
const show = (title, s) => console.log("== " + title + "\n" + s.replace(/\r\n/g, "\\r\\n\n"));

show("names", await raw("GET /names HTTP/1.1\r\nHost: x\r\nConnection: close\r\n\r\n"));
show("a given Date, once", await raw("GET /date HTTP/1.1\r\nHost: x\r\nConnection: close\r\n\r\n"));
show("chunked", await raw("GET /stream HTTP/1.1\r\nHost: x\r\nConnection: close\r\n\r\n"));
show("HTTP/1.0 streamed: close-delimited", await raw("GET /stream HTTP/1.0\r\n\r\n"));
show("HEAD", await raw("HEAD /names HTTP/1.1\r\nHost: x\r\nConnection: close\r\n\r\n"));
show("204", await raw("GET /empty HTTP/1.1\r\nHost: x\r\nConnection: close\r\n\r\n"));
show("keep-alive, pipelined", await raw("GET /one HTTP/1.1\r\nHost: x\r\n\r\nGET /two HTTP/1.1\r\nHost: x\r\n\r\nGET /three HTTP/1.1\r\nHost: x\r\nConnection: close\r\n\r\n"));
show("a chunked request with an extension", await raw("POST /echo HTTP/1.1\r\nHost: x\r\nTransfer-Encoding: chunked\r\nConnection: close\r\n\r\n4;ext=1\r\nWiki\r\n5\r\npedia\r\n0\r\n\r\n"));
// Bun.serve reads no trailer section: a field where the last chunk's CRLF belongs is a 400 (JS11.4 QD, request-smuggling.test.ts)
show("a chunked request with a trailer", await raw("POST /echo HTTP/1.1\r\nHost: x\r\nTransfer-Encoding: chunked\r\nConnection: close\r\n\r\n4;ext=1\r\nWiki\r\n5\r\npedia\r\n0\r\nX-Trailer: t\r\n\r\n"));
show("Content-Length", await raw("PUT /echo HTTP/1.1\r\nHost: x\r\nContent-Length: 11\r\nX-Mixed-Name: v\r\nConnection: close\r\n\r\nhello world"));
show("Expect: 100-continue", await raw("POST /echo HTTP/1.1\r\nHost: x\r\nExpect: 100-continue\r\nContent-Length: 2\r\nConnection: close\r\n\r\nok"));
show("no Host", await raw("GET / HTTP/1.1\r\n\r\n"));
show("space before the colon", await raw("GET / HTTP/1.1\r\nHost : x\r\n\r\n"));
show("obs-fold", await raw("GET / HTTP/1.1\r\nHost: x\r\nX: a\r\n b\r\n\r\n"));
show("two Content-Lengths", await raw("POST / HTTP/1.1\r\nHost: x\r\nContent-Length: 1\r\nContent-Length: 2\r\n\r\nab"));
show("HTTP/2.0", await raw("GET / HTTP/2.0\r\nHost: x\r\n\r\n"));
show("a header section too large", (await raw("GET / HTTP/1.1\r\nHost: x\r\nX-Big: " + "v".repeat(20000) + "\r\n\r\n")).slice(0, 60));
await server.stop();
console.log("stopped");
