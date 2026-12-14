// Bun.serve's idle time while the program's loop is held, by Bun's rule (its loop looks at the sockets' timeouts once in 4 s of the
// world's time, between two turns): one long stall counts for 4 s at most, so a stream behind it is not cut though the stall
// outlasts the idle time; the stalls of a loop that computes in short turns count whole, so a stream that gives nothing meanwhile is
// cut at its idle time, as one is when the loop is free (JS11.4 STR; serve.test.ts's "should allow use of custom timeout").
const hold = (ms: number) => { const t = performance.now(); while (performance.now() - t < ms); };

let quiet: () => void = () => {};
const serve = (idleTimeout: number, body: (c: ReadableStreamDefaultController) => Promise<void>) => Bun.serve({
  port: 0,
  idleTimeout,
  fetch: () => new Response(new ReadableStream({ async pull(c) { c.enqueue("first;"); await body(c); c.enqueue("second"); c.close(); }, cancel() { quiet(); } })),
});
const read = (s: { url: URL }) => fetch(s.url).then(r => r.text()).catch(e => e.code);

// 6.5 s held in one turn, 0.3 s free: 6.8 s without a byte, of which 4.3 s count
using long = serve(5, async () => { await Bun.sleep(10); hold(6500); await Bun.sleep(300); });
console.log("a stream behind one long stall:", await read(long));

// 0.6 s held in every 0.65, from the start on: the second piece would come after 3 s
using short = serve(1, () => Bun.sleep(3000));
let busy = true;
(async () => { while (busy) { hold(600); await Bun.sleep(50); } })();
const t1 = performance.now(), cut = await read(short), took1 = performance.now() - t1;
busy = false;
console.log("a stream that gives nothing beside short stalls:", cut, took1 > 900 && took1 < 2800 ? "at its idle time" : took1);

const told = new Promise<string>(r => (quiet = () => r("told")));
using free = serve(1, () => new Promise(() => {}));
const t2 = performance.now(), ended = await read(free), took2 = performance.now() - t2;
console.log("a stream that gives nothing:", ended, took2 > 900 && took2 < 4000 ? "at its idle time" : took2, await told);
