// JS11.4p: Headers as Bun has them (its errors, iteration, toJSON's order, Bun.inspect), bun:internal-for-testing's
// decodeURIComponentSIMD and lowercaseHeaderNameSIMD, the synthetic allocation limit, process.constrainedMemory, Bun.file's empty
// JSON, formData's error code, and Bun.serve's and fetch's wire: header values isomorphic-encoded, a response's Connection: close,
// static routes' ETag and preconditions (RFC 9110 §13.2.2), the chunked coding's framing (RFC 9112 §7.1), server.upgrade's 426;
// each checked against what Bun's tests, Node's documentation, the Fetch standard and the RFCs state.
import { decodeURIComponentSIMD, lowercaseHeaderNameSIMD, setSyntheticAllocationLimitForTesting } from "bun:internal-for-testing";
import net from "node:net";
import { once } from "node:events";

const code = (f: () => any) => {
  try {
    const v = f();
    return "ok " + JSON.stringify(v);
  } catch (e: any) {
    return e.constructor.name + " " + (e.code ?? "-") + " " + e.message;
  }
};
const hex = (s: string) => [...s].map(c => c.codePointAt(0)!.toString(16).padStart(2, "0")).join(" ");

// decodeURIComponentSIMD: "%HH" a byte, a bad escape one U+FFFD over three units, the bytes as UTF-8
for (const s of ["a%20b", "%GG%20test", "%ZZ%XX%YY", "%GG%F0%9F%98%80", "%E2%82", "x%", "%EF%BB%BFbom"]) console.log("decode", JSON.stringify(s), hex(decodeURIComponentSIMD(s)));
console.log("decode bytes", decodeURIComponentSIMD(new TextEncoder().encode("café%41")), hex(decodeURIComponentSIMD(new Uint8Array([0x61, 0xe9, 0x62]))));
console.log("lowercase", lowercaseHeaderNameSIMD("X-AbÀZ@[`{"), lowercaseHeaderNameSIMD(("QĀ").slice(0, 1)));

// Headers: Bun's errors (the name quoted, the value never), no-argument calls, forEach's refusal
console.log("name", code(() => new Headers({ "a b": "x" })), code(() => new Headers().has("aé")));
console.log("value", code(() => new Headers({ location: "a\nb" })), code(() => new Headers().set("X-Api-Key", "k\0")), code(() => new Headers({ "x-t": "okĀ" })));
console.log("latin1", code(() => new Headers({ "x-t": "café".normalize("NFC") }).get("x-t")));
console.log("args", code(() => (new Headers() as any).get()), code(() => (new Headers() as any).delete()), code(() => new Headers().forEach({} as any)));
// iteration: sorted, Set-Cookie last a value each; by index over the current list; done stays done; forEach sees its changes
const h = new Headers([["Set-Cookie", "a=1"], ["X-Last", "1"], ["Set-Cookie", "b=2"], ["Accept", "*/*"]]);
console.log("entries", JSON.stringify([...h]));
const it = h.keys();
it.next();
h.delete("accept");
console.log("after delete", JSON.stringify([...it]));
const it2 = new Headers({ a: "1" }).entries();
it2.next();
console.log("done", JSON.stringify(it2.next()));
const seen: string[] = [];
const fe = new Headers({ a: "1", c: "3", d: "4" });
fe.forEach((_, k) => {
  seen.push(k);
  if (k === "a") fe.set("b", "2");
});
console.log("forEach", seen.join(","));
// toJSON and Bun.inspect: the names Bun knows first, then the others, each in the order given
const j = new Headers({ "X-Custom": "1", "user-agent": "bun", "cache-control": "no" });
console.log("json", JSON.stringify(j.toJSON()));
console.log(Bun.inspect(j));
console.log(Bun.inspect(new Headers()));

// the synthetic allocation limit: a joined value past it, bodies' and Blobs' text, json and bytes, Bun.file's
const half = Buffer.alloc(600, "a").toString();
const prev = setSyntheticAllocationLimitForTesting(1024);
const hl = new Headers([["accept", half]]);
console.log("limit append", code(() => hl.append("accept", half)), hl.get("accept")!.length);
const blob = new Blob([new Uint8Array(2000)]);
for (const m of ["text", "json", "bytes", "arrayBuffer"]) {
  const r = await (blob as any)[m]().then((v: any) => "ok " + (v.byteLength ?? v.length), (e: any) => e.constructor.name + " " + (e.code ?? "-") + " " + e.message);
  console.log("limit blob", m, r);
}
console.log("limit response", await new Response(blob).text().catch((e: any) => e.code));
setSyntheticAllocationLimitForTesting(prev);
console.log("limit restored", (await new Response(blob).text()).length);

// process.constrainedMemory: a number, the sandbox's address-space limit or 0
console.log("constrainedMemory", typeof process.constrainedMemory(), process.constrainedMemory() >= 0);

// Bun.file's JSON of an empty file, formData's error code
await Bun.write("/tmp/empty.json", "");
console.log("empty json", await Bun.file("/tmp/empty.json").json().catch((e: any) => e.constructor.name + " " + e.message));
console.log("formData", await new Response("x").formData().catch((e: any) => e.constructor.name + " " + e.code));

// raw HTTP over a socket: the response's head and body as latin1, until the server closes
async function raw(port: number, req: string, untilClose = true): Promise<string> {
  const s = net.connect(port, "127.0.0.1");
  s.on("error", () => {});
  await once(s, "connect");
  s.write(req, "latin1");
  let out = "";
  await new Promise<void>(resolve => {
    s.on("data", d => {
      out += d.toString("latin1");
      if (!untilClose && out.includes("\r\n\r\n")) resolve();
    });
    s.on("close", () => resolve());
  });
  s.destroy();
  return out;
}
const headOf = (r: string) => r.split("\r\n\r\n")[0].split("\r\n").filter(l => !/^date:/i.test(l)).join(" | ");

// Bun.serve: a header value's code units below 256 one byte each; a response's Connection: close ends the connection
{
  let handled = 0;
  using server = Bun.serve({
    port: 0,
    development: false,
    routes: {
      "/s": new Response("static-body", { headers: { etag: '"s1"', "last-modified": "Wed, 21 Oct 2015 07:28:00 GMT" } }),
      "/auto": new Response("auto"),
    },
    fetch(req) {
      handled++;
      if (new URL(req.url).pathname === "/close") return new Response("bye", { headers: { Connection: "close" } });
      return new Response("ok", { headers: { "x-t": new TextDecoder("utf-16le").decode(new Uint16Array([0x63, 0xe9, 0xff])), "x-in": req.headers.get("x-in") ?? "" } });
    },
  });
  const r = await raw(server.port, "GET /iso HTTP/1.1\r\nHost: x\r\nX-In: \xe9\xff\r\nConnection: close\r\n\r\n");
  const line = (n: string) => r.split("\r\n").find(l => l.toLowerCase().startsWith(n + ":"))!;
  console.log("iso out", hex(line("x-t").slice(5)), "in", hex(line("x-in").slice(6)));
  const res = await fetch(server.url + "iso", { headers: { "x-in": "é" } });
  console.log("iso fetch", hex(res.headers.get("x-t")!), hex(res.headers.get("x-in")!));
  const c = await raw(server.port, "GET /close HTTP/1.1\r\nHost: x\r\n\r\n");
  console.log("close", headOf(c), "handled", handled);

  // static routes: an ETag made for a body without one, the preconditions in RFC 9110's order
  const get = async (path: string, headers: Record<string, string>, method = "GET") => {
    const x = await fetch(server.url + path.slice(1), { method, headers });
    return x.status + " " + x.headers.get("etag") + " " + JSON.stringify(await x.text());
  };
  const auto = (await fetch(server.url + "auto")).headers.get("etag")!;
  console.log("auto etag", /^"[0-9a-f]+"$/.test(auto), await get("/auto", { "If-None-Match": auto }) === "304 " + auto + ' ""');
  for (const [hs, m] of [
    [{ "If-Match": '"zz"' }, "GET"],
    [{ "If-Match": 'W/"s1"' }, "GET"],
    [{ "If-Match": '"a", "s1"' }, "HEAD"],
    [{ "If-Unmodified-Since": "Mon, 01 Jan 2001 00:00:00 GMT", "If-None-Match": '"s1"' }, "GET"],
    [{ "If-Match": '"s1"', "If-None-Match": 'W/"s1"' }, "GET"],
    [{ "If-None-Match": '"a,s1,b"' }, "GET"],
    [{ "If-Modified-Since": "Wed, 21 Oct 2015 07:28:00 GMT" }, "HEAD"],
    [{ "If-None-Match": '"x"', "If-Modified-Since": "Wed, 21 Oct 2015 07:28:00 GMT" }, "GET"],
    [{ "If-None-Match": "*" }, "POST"],
  ] as [Record<string, string>, string][]) console.log("static", m, JSON.stringify(hs), await get("/s", hs, m));
}

// server.upgrade with an unsupported version: answered 426, and what the handler throws next dropped
{
  let errors = 0;
  using server = Bun.serve({
    port: 0,
    error() {
      errors++;
      return new Response("e");
    },
    fetch(req, srv) {
      if (srv.upgrade(req)) return;
      throw new Error("E");
    },
    websocket: { message() {} },
  });
  const r = await raw(server.port, "GET / HTTP/1.1\r\nHost: x\r\nUpgrade: websocket\r\nConnection: Upgrade\r\nSec-WebSocket-Key: dGhlIHNhbXBsZSBub25jZQ==\r\nSec-WebSocket-Version: 12\r\n\r\n", false);
  console.log("upgrade", headOf(r), "errors", errors);
}

// fetch's chunked framing: a chunk size of hex digits then the line's end or ";", every line ended by CRLF
for (const body of ["5\r\nhello\r\n0\r\n\r\n", "5;e=1\r\nhello\r\n0\r\n\r\n", "5 \r\nhello\r\n0\r\n\r\n", "0x5\r\nhello\r\n0\r\n\r\n", "5\nhello\r\n0\r\n\r\n", "5\r\nhello\r\r\n0\r\n\r\n", "5\r\nhel"]) {
  const srv = net.createServer(s => {
    s.on("error", () => {});
    s.once("data", () => s.end("HTTP/1.1 200 OK\r\nTransfer-Encoding: chunked\r\n\r\n" + body));
  });
  srv.listen(0, "127.0.0.1");
  await once(srv, "listening");
  const port = (srv.address() as net.AddressInfo).port;
  const out = await fetch(`http://127.0.0.1:${port}/`).then(r => r.text()).then(t => "ok " + t, e => "err " + e.code);
  srv.close();
  console.log("chunked", JSON.stringify(body), out);
}

// Bun.sleep past its saturation never resolves (the child is killed while it waits)
const child = Bun.spawn({ cmd: [process.execPath, "-e", "console.log('start'); Bun.sleep(Infinity).then(() => console.log('woke'))"], stdout: "pipe" });
const reader = child.stdout.getReader();
const first = new TextDecoder().decode((await reader.read()).value);
await Bun.sleep(200);
const running = child.exitCode;
child.kill();
await child.exited;
console.log("sleep", JSON.stringify(first), running, child.signalCode);
