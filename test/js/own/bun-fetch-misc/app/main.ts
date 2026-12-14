// JS11.4h: Buffer's fill by doubling, Bun's Response.redirect, body and clone errors, Bun.serve's options (port, hostname,
// websocket), server.fetch, a socket's data as a Buffer, a child's output and stdin while it runs, and directory routes (routes: { "/x/*": { dir } }), each checked
// against what Bun's documentation and RFC 9110 state.
const code = (f: () => any) => {
  try {
    f();
    return "no error";
  } catch (e: any) {
    return e.constructor.name + " " + (e.code ?? "-") + " " + e.message;
  }
};

// Buffer.fill: a pattern written once, then copied after itself (a multi-byte pattern, an offset, an end, encodings)
const t0 = performance.now();
const big = Buffer.alloc(4 * 1024 * 1024 + 3, "abcdefghij");
console.log("fill big", big.length, big.toString("latin1", 0, 12), big.toString("latin1", big.length - 3), performance.now() - t0 < 2000);
console.log("fill", Buffer.alloc(7, "abc").toString(), Buffer.alloc(2, "abc").toString(), Buffer.alloc(5, Buffer.from("xy")).toString());
const c = Buffer.from("0123456789");
c.fill("ab", 2, 7);
console.log("fill range", c.toString());
const d = Buffer.from("0123456789");
d.fill(d.subarray(0, 3), 3);
console.log("fill own", d.toString());
console.log("fill enc", Buffer.alloc(5, "aGk=", "base64").toString(), Buffer.alloc(4, "é").toString("hex"), Buffer.alloc(3, new Uint16Array([0x4142])).toString("hex"));

// Response.redirect: a ResponseInit's status, 302 for an argument neither a number nor an object
console.log("redirect", Response.redirect("http://x/a b", { status: 308 }).status, (Response as any).redirect(400, "a").status, Response.redirect("http://x/a b").headers.get("location"));
console.log("redirect bad", code(() => Response.redirect("u", { status: 400 })), code(() => Response.redirect("u", 200)));

// a body read twice, a clone of a used or locked body, a keepalive request with a stream
const r = new Response("x");
await r.text();
try {
  await r.text();
} catch (e: any) {
  console.log("used", e.constructor.name, e.code, e.message);
}
console.log("clone used", code(() => r.clone()));
const locked = new Response(new ReadableStream({}));
locked.body!.getReader();
console.log("clone locked", code(() => locked.clone()));
console.log("keepalive", code(() => new Request("http://x/", { method: "PUT", body: new ReadableStream({}), keepalive: true } as any)));

// Bun.serve's port, hostname and websocket options
const noop = () => new Response("");
for (const port of [65536, "abc", 1.5, -1, 2 ** 32 + 8080]) console.log("port", JSON.stringify(port), code(() => Bun.serve({ port: port as any, fetch: noop }).stop(true)));
for (const websocket of [{ idleTimeout: 961 }, { perMessageDeflate: { compress: "Shared" } }, { perMessageDeflate: { decompress: 1 } }, { idleTimeout: 960, perMessageDeflate: { compress: "16KB", decompress: true } }]) {
  console.log("websocket", JSON.stringify(websocket), code(() => Bun.serve({ port: 0, websocket: { message() {}, ...websocket } as any, fetch: noop }).stop(true)));
}
{
  const s = Bun.serve({ port: 0, hostname: "0.0.0.0", fetch: req => new Response(req.headers.get("x-i") ?? "none") });
  console.log("hostname", s.hostname, String(s.url).startsWith("http://localhost:"));
  console.log("reload port", code(() => s.reload({ port: 70000, fetch: noop })));
  const url = "http://localhost:" + s.port + "/";
  const res = await s.fetch(url, { headers: { "x-i": "7" } });
  console.log("server.fetch", await res.text(), res.url === url);
  s.stop(true);
  const n = Bun.serve({ port: 0, hostname: null as any, fetch: noop });
  console.log("hostname null", n.hostname);
  n.stop(true);
  const v6 = Bun.serve({ port: 0, hostname: "[::1]", fetch: () => new Response("six") });
  const six = await fetch("http://[::1]:" + v6.port + "/");
  const sixText = await six.text();
  console.log("hostname [::1]", v6.hostname, sixText);
  v6.stop(true);
}

// directory routes
console.log("dir path", code(() => Bun.serve({ port: 0, routes: { "/static": { dir: "/app/public" } } as any })));
console.log("dir params", code(() => Bun.serve({ port: 0, routes: { "/u/:id/*": { dir: "/app/public" } } as any })));
console.log("dir empty", code(() => Bun.serve({ port: 0, routes: { "/a//*": { dir: "/app/public" } } as any })));
console.log("dir missing", code(() => Bun.serve({ port: 0, routes: { "/x/*": { dir: "/app/none" } } as any })).split(",")[0]);
const server = Bun.serve({
  port: 0,
  routes: { "/static/admin/*": () => new Response("auth", { status: 401 }), "/static/*": { dir: "/app/public" } } as any,
  fetch: () => new Response("fallback", { status: 404 }),
});
const base = "http://127.0.0.1:" + server.port;
const show = async (path: string, init?: RequestInit) => {
  const res = await fetch(base + path, { redirect: "manual", ...init });
  const h = (n: string) => res.headers.get(n);
  return [res.status, JSON.stringify(await res.text()), h("content-type"), h("content-range"), h("location"), h("accept-ranges")].join(" ");
};
for (const p of ["/static/", "/static/sub/", "/static/sub?v=1", "/static", "/static/data.bin/", "/static/hello%20world.txt", "/static/style.CSS", "/static/nope.txt", "/static/%61dmin/secret.txt", "/static/admin/secret.txt"]) {
  console.log("get", p, await show(p));
}
console.log("head", await show("/static/data.bin", { method: "HEAD" }));
console.log("range", await show("/static/data.bin", { headers: { range: "bytes=2-5" } }));
console.log("range suffix", await show("/static/data.bin", { headers: { range: "bytes=-3" } }));
console.log("range unsatisfiable", await show("/static/data.bin", { headers: { range: "bytes=100-200" } }));
const first = await fetch(base + "/static/data.bin");
const etag = first.headers.get("etag")!;
const lm = first.headers.get("last-modified")!;
await first.text();
console.log("etag", /^W\/"[0-9a-f]+-[0-9a-f]+"$/.test(etag), etag.startsWith('W/"a-'));
console.log("if-none-match", (await fetch(base + "/static/data.bin", { headers: { "if-none-match": etag } })).status);
console.log("if-modified-since", (await fetch(base + "/static/data.bin", { headers: { "if-modified-since": lm } })).status, (await fetch(base + "/static/data.bin", { headers: { "if-modified-since": "Sat, 01 Jan 2000 00:00:00 GMT" } })).status);
console.log("if-range date", await show("/static/data.bin", { headers: { range: "bytes=2-5", "if-range": lm } }));
console.log("if-range etag", await show("/static/data.bin", { headers: { range: "bytes=2-5", "if-range": etag } }));

// a raw request over Bun.connect: its data a Buffer
async function raw(path: string) {
  const { promise, resolve } = Promise.withResolvers<string>();
  let buf = "";
  let isBuffer = false;
  const sock = await Bun.connect({
    hostname: "127.0.0.1",
    port: server.port,
    socket: {
      data(_s, chunk) {
        isBuffer = Buffer.isBuffer(chunk);
        buf += chunk.toString("latin1");
      },
      close() {
        resolve(buf);
      },
      error() {
        resolve(buf);
      },
    },
  });
  sock.write("GET " + path + " HTTP/1.1\r\nHost: x\r\nConnection: close\r\n\r\n");
  const full = await promise;
  return [isBuffer, full.slice(9, 12), full.includes("SECRET") ? "secret" : "-"].join(" ");
}
for (const p of ["/static/data.bin", "/static/a/../data.bin", "/static/./data.bin", "/static/%2e%2e/admin/secret.txt", "/static/admin%2Fsecret.txt", "/static//data.bin", "/static/a%00.txt", "http://x/static/data.bin"]) {
  console.log("raw", p, await raw(p));
}
server.stop(true);

// a child bun that prints a line, then reads its standard input to the end: the line reaches the parent while the child
// runs (its output flushed soon, not at its exit), and the child's loop keeps running while it waits for its input
const child = Bun.spawn({
  cmd: [process.execPath, "-e", "console.log('ready'); process.stdin.setEncoding('utf8'); process.stdin.on('data', d => console.log('got ' + d)); process.stdin.on('end', () => console.log('end'));"],
  stdin: "pipe",
  stdout: "pipe",
});
const reader = child.stdout.getReader();
const first = await reader.read();
console.log("child first", JSON.stringify(new TextDecoder().decode(first.value)));
child.stdin.write("x");
child.stdin.end();
let rest = "";
for (;;) {
  const r = await reader.read();
  if (r.done) break;
  rest += new TextDecoder().decode(r.value);
}
const childCode = await child.exited;
console.log("child rest", JSON.stringify(rest), childCode);
// a redirect's Location with its protocol left out ("://host/path") goes to that host, not to a path of this one (fetch-gzip.test.ts)
{
  const asked: string[] = [];
  using there = Bun.serve({ port: 0, fetch: (req) => (asked.push("there " + new URL(req.url).pathname), new Response("there")) });
  using here = Bun.serve({ port: 0, fetch: (req) => (asked.push("here " + new URL(req.url).pathname), Response.redirect(`://${there.url.host}/r`)) });
  const r = await fetch(here.url, { signal: AbortSignal.timeout(5000) });
  console.log("redirect ://", await r.text(), r.redirected, new URL(r.url).port === String(there.port), asked.join(", "));
}
