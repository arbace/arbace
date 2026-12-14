// JS11.4 slice F2 (Bun's js/web/fetch/fetch.test.ts: header and credential policy, file: URLs, maxRedirects, the idle limit):
// - a Blob a Response's body makes has Bun's table's type for a known essence (text/html; charset=utf-8 is text/html;charset=utf-8),
//   any other type as it is;
// - Response.json(): no argument an empty body, a number the status, undefined, a symbol, a function and a BigInt refused at the top;
//   Response.redirect(url, init) keeps the init's headers, the Location the URL's;
// - a URL's userinfo is sent as Basic credentials (percent-decoded) unless the request names its Authorization, kept on a same-origin
//   redirect whose Location leaves it out, dropped on a cross-origin one, never on the request line;
// - a redirect to another origin drops Authorization, Proxy-Authorization and Cookie; one that makes the method GET drops the body's
//   Content-* fields;
// - maxRedirects: a non-negative integer (refused otherwise), the redirects followed at most, past it TooManyRedirects;
// - timeout: the idle limit bounds the whole response head (a peer that drips the head byte by byte does not re-arm it), then each
//   body read; 0 none; past it a TimeoutError;
// - fetch of a file: URL reads the file through the mounts; a host but localhost, an encoded slash and an encoded NUL refused as
//   node:url and node:fs refuse them.
import net from "node:net";

const show = (e: any) => `${e?.name} ${e?.code}: ${e?.message}`;

// a Blob's type from a Response's Content-Type
for (const t of ["text/html; charset=utf-8", "application/json; charset=latin1", "multipart/form-data;boundary=b", "octet/stream"]) {
  console.log("blob type:", t, "->", (await new Response("x", { headers: { "content-type": t } }).blob()).type);
}

// Response.json and Response.redirect
console.log("json():", JSON.stringify(await Response.json().text()), "json(x, 407):", Response.json("x", 407).status);
for (const [name, v] of [["undefined", undefined], ["symbol", Symbol("s")], ["function", () => 1], ["bigint", 1n]] as [string, any][]) {
  try { Response.json(v); console.log("json", name, "taken"); } catch (e) { console.log("json", name, "->", show(e)); }
}
{
  const r = Response.redirect("https://example.com", { headers: { "x-hello": "world", Location: "https://wrong.example" }, status: 307 });
  console.log("redirect:", r.status, r.headers.get("x-hello"), r.headers.get("location"));
}

// credentials, redirects and the fields they drop
const seen: string[] = [];
using other = Bun.serve({
  port: 0,
  fetch(req) {
    seen.push(`other ${new URL(req.url).pathname} auth=${req.headers.get("authorization")} cookie=${req.headers.get("cookie")}`);
    return new Response("other");
  },
});
using server = Bun.serve({
  port: 0,
  fetch(req) {
    const p = new URL(req.url).pathname;
    seen.push(`${req.method} ${p} auth=${req.headers.get("authorization")} lang=${req.headers.get("content-language")}`);
    if (p === "/same") return Response.redirect(`http://localhost:${server.port}/landed`, 302);
    if (p === "/cross") return Response.redirect(`http://localhost:${other.port}/landed`, 302);
    if (p === "/see-other") return new Response(null, { status: 303, headers: { Location: "/landed" } });
    if (p.startsWith("/hop/")) {
      const hop = Number(p.slice(5));
      return hop >= 3 ? new Response("done") : new Response(null, { status: 302, headers: { Location: `/hop/${hop + 1}` } });
    }
    return new Response(req.url);
  },
});
const base = `localhost:${server.port}`;
console.log("request line:", await (await fetch(`http://user:p%40ss@${base}/a`)).text() === `http://${base}/a`);
await fetch(`http://user@${base}/b`);
await fetch(`http://user:pass@${base}/c`, { headers: { authorization: "Bearer given" } });
await fetch(`http://user:pass@${base}/same`);
await fetch(`http://user:pass@${base}/cross`, { headers: { cookie: "a=1" } });
await fetch(`http://${base}/see-other`, { method: "POST", headers: { "content-language": "en" } });
for (const s of seen.splice(0)) console.log("seen:", s);

// maxRedirects
console.log("maxRedirects 3:", await (await fetch(`http://${base}/hop/0`, { maxRedirects: 3 })).text());
console.log("maxRedirects 2:", await fetch(`http://${base}/hop/0`, { maxRedirects: 2 }).then(() => "followed", show));
for (const v of [-1, 1.5, NaN, "3"]) console.log("maxRedirects", String(v), "->", await fetch(`http://${base}/hop/0`, { maxRedirects: v as any }).then(() => "taken", show));
seen.length = 0;

// the idle limit: a head dripped a byte at a time, a body dripped after a whole head
const drip = net.createServer(sock => {
  sock.on("error", () => {});
  sock.once("data", chunk => {
    const head = "HTTP/1.1 200 OK\r\nContent-Length: 3\r\n\r\n";
    const headDrip = chunk.includes("/head ");
    if (!headDrip) sock.write(head);
    const bytes = headDrip ? head.slice(0, 6) : "abc";
    const rest = headDrip ? head.slice(6) + "abc" : "";
    let i = 0;
    const iv = setInterval(() => {
      if (sock.destroyed) return clearInterval(iv);
      if (i < bytes.length) sock.write(bytes[i++]);
      else { clearInterval(iv); sock.end(rest); }
    }, 400);
  });
});
await new Promise<void>(r => drip.listen(0, "127.0.0.1", () => r()));
const dport = (drip.address() as net.AddressInfo).port;
const settle = (p: string, init: any) => fetch(`http://127.0.0.1:${dport}${p}`, init).then(async r => "200 " + (await r.text()), show);
console.log("idle:", JSON.stringify(await Promise.all([settle("/head", { timeout: 1000 }), settle("/body", { timeout: 1000 }), settle("/head", { timeout: 0 })])));
drip.close();

// file: URLs
const self = new URL(import.meta.url);
console.log("file:", (await (await fetch(self)).text()) === (await Bun.file(self.pathname).text()), (await fetch(self)).url === self.href);
console.log("file localhost:", (await fetch(`file://localhost${self.pathname}`)).status);
for (const u of [`file://any.host${self.pathname}`, `file://${self.pathname.replace(/\/main\.ts$/, "%2Fmain.ts")}`, `${self.href}%00`, "file:///app/missing.txt"]) {
  console.log("file refused:", await fetch(u).then(r => "taken " + r.status, show));
}
