// The event loop with real I/O beside the virtual clock (doc/js/SPEC.md §17.4): with no I/O outstanding the clock moves to
// the next timer at once (Date.now() advances by exactly a 5-second timeout's delay, and the run costs no wall time: the check's cap); with a
// server listening the loop waits in real time, its completions and the timers interleaved in order; an unref'd server
// does not keep the process alive; stop's promise resolves once every connection has closed.
const t0 = Date.now();
await new Promise(r => setTimeout(r, 5000));
console.log("virtual: Date advanced", Date.now() - t0, "ms");

const order = [];
const server = Bun.serve({
  port: 0,
  async fetch(req) {
    const ms = Number(new URL(req.url).searchParams.get("ms"));
    await new Promise(r => setTimeout(r, ms));
    order.push("served " + ms);
    return new Response(String(ms));
  },
});
const w1 = Date.now();
setTimeout(() => order.push("timer 40"), 40);
const answers = await Promise.all([120, 5, 70].map(ms => fetch(server.url + "?ms=" + ms).then(r => r.text())));
order.push("all answered");
console.log("answers", answers.join(","));
console.log("real: the fetches took their written time:", Date.now() - w1 >= 120);
console.log(order.join(" | "));
let stopped = false;
const p = server.stop().then(() => { stopped = true; });
console.log("stopped before the promise:", stopped);
await p;
console.log("stopped after:", stopped);

const idle = Bun.serve({ port: 0, fetch: () => new Response("idle") });
idle.unref();
setTimeout(() => console.log("an unref'd server keeps nothing alive: the loop ends after this timer"), 100);
