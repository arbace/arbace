// Request and response bodies on the Bun host (doc/js/SPEC.md §17's JS10.11): Bun's direct ReadableStream (type "direct", Bun's
// docs/runtime/streams.mdx: pull's controller writes, flush and end) as a response, as a request body and read by a reader;
// Bun's new Request({ url, ... }); a streamed response whose Content-Length the handler gave (the request's, echoed), written
// as it comes and the connection kept; and the globals navigator and performance.
const direct = parts => new ReadableStream({
  type: "direct",
  async pull(controller) {
    for (const p of parts) { controller.write(p); await Bun.sleep(1); }
    controller.end();
  },
});
const server = Bun.serve({
  port: 0,
  hostname: "127.0.0.1",
  async fetch(req) {
    const path = new URL(req.url).pathname;
    if (path === "/direct") return new Response(direct(["di", "rect", " body"]));
    if (path === "/echo") return new Response(req.body, { headers: req.headers });
    return new Response(req.method + " " + (await req.text()));
  },
});
const base = server.url.href;
console.log("direct response:", await (await fetch(base + "direct")).text());
console.log("direct request body:", await (await fetch(base + "upload", { method: "POST", body: direct(["stre", "amed"]) })).text());
const r = direct(["a", "b", "c"]).getReader();
const seen = [];
for (let x = await r.read(); !x.done; x = await r.read()) seen.push(new TextDecoder().decode(x.value));
console.log("direct by a reader:", JSON.stringify(seen));
const req = new Request({ url: base + "object", method: "PUT", body: "from an object" });
console.log("Request({url}):", req.method, new URL(req.url).pathname, await (await fetch(req)).text());
const body = "0123456789".repeat(1000);
const echo = await fetch(base + "echo", { method: "POST", body, headers: { "X-Kept": "yes" } });
const back = await echo.text();
console.log("echoed with its Content-Length:", echo.headers.get("content-length"), echo.headers.get("transfer-encoding"), back === body);
console.log("then on the same server:", await (await fetch(base + "after")).text());
console.log("navigator:", navigator.userAgent, navigator.platform, navigator.hardwareConcurrency, Object.prototype.toString.call(navigator));
console.log("navigator's members are getters:", Object.keys(navigator).join(","), typeof Object.getOwnPropertyDescriptor(navigator, "userAgent").get);
const t0 = performance.now();
await Bun.sleep(20);
const t1 = performance.now();
console.log("performance:", typeof performance.timeOrigin, t1 - t0 >= 20, t1 >= t0);
performance.mark("a");
performance.mark("b");
console.log("marks:", performance.getEntriesByType("mark").map(e => e.name).join(","), performance.measure("ab", "a", "b").entryType);
server.stop(true);
