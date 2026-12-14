// The sandbox's network (doc/js/SPEC.md §17.4, JSS75 (a)): servers bind the loopback alone (an unspecified address taken
// as the loopback, another address refused), and fetch, Bun.connect and WebSocket reach only 127.0.0.1, ::1 and
// localhost; node:net and node:http connect to loopback alone (JS10.13: a connection elsewhere errs with ERR_ACCESS_DENIED); every refusal is made before any connection, and nothing here leaves the host. https: is held to the loopback as http: is (JS10.11's TLS).
const show = async (what, f) => {
  try { const v = await f(); console.log(what + ": ok", v === undefined ? "" : v); }
  catch (e) { console.log(what + ": refused, " + e.name + " " + e.code); }
};
const any = Bun.serve({ hostname: "0.0.0.0", port: 0, fetch: () => new Response("loopback") });
console.log("0.0.0.0 served as", any.hostname);
await show("fetch 127.0.0.1", async () => (await fetch("http://127.0.0.1:" + any.port + "/")).text());
await show("fetch localhost", async () => (await fetch("http://localhost:" + any.port + "/")).text());
await show("Bun.serve on 192.0.2.1", () => { Bun.serve({ hostname: "192.0.2.1", port: 0, fetch: () => new Response("") }); });
await show("Bun.serve on example.com", () => { Bun.serve({ hostname: "example.com", port: 0, fetch: () => new Response("") }); });
await show("fetch 192.0.2.1", () => fetch("http://192.0.2.1:" + any.port + "/"));
await show("fetch example.com", () => fetch("http://example.com/"));
await show("fetch https off the loopback", () => fetch("https://192.0.2.1/"));
await show("Bun.connect 192.0.2.1", () => Bun.connect({ hostname: "192.0.2.1", port: 80, socket: {} }));
await show("Bun.listen on 192.0.2.1", () => { Bun.listen({ hostname: "192.0.2.1", port: 0, socket: {} }); });
await show("a redirect off the loopback", () => fetch("http://localhost:" + any.port + "/").then(() => {
  const hop = Bun.serve({ port: 0, fetch: () => Response.redirect("http://192.0.2.1/elsewhere") });
  return fetch(hop.url).finally(() => hop.stop());
}));
await new Promise(resolve => {
  const ws = new WebSocket("ws://192.0.2.1/");
  ws.onerror = () => console.log("WebSocket 192.0.2.1: an error event");
  ws.onclose = e => { console.log("WebSocket 192.0.2.1: closed", e.code); resolve(); };
});
await show("node:http 10.0.0.1", () => import("node:http").then(http => new Promise((res, rej) => http.get("http://10.0.0.1/", res).on("error", rej))));
await show("node:net 10.0.0.1", () => import("node:net").then(net => new Promise((res, rej) => net.connect(80, "10.0.0.1").on("error", rej).on("connect", res))));
const bun = await import("bun");
console.log("the module bun:", bun.serve === Bun.serve, bun.default === Bun, typeof bun.listen, typeof bun.connect);
await any.stop();
console.log("done");
