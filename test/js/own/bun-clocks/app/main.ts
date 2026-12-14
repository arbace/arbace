// The program's clocks in real time (JS11.4, net.go's step): with a server up the loop waits, and what the program computes
// between two waits counts as the waits do, once: performance.now, Date.now, Bun.nanoseconds and process.hrtime agree, and the Date
// of a response is not ahead of the program's. Arbace's own.
const work = (n: number) => { let x = 0; for (let i = 0; i < n; i++) x += i % 7; return x; };
await using server = Bun.serve({ port: 0, fetch: () => new Response("OK") });
// the Date of an answer is made at most once a second: the first just before a second's end, another after it, the same
for (let ms = Date.now() % 1000; ms < 820 || ms > 950; ms = Date.now() % 1000) await Bun.sleep((1830 - ms) % 1000);
const dateOf = async () => (await fetch(server.url)).headers.get("Date")!;
const before = Date.now(), first = await dateOf();
await Bun.sleep(200);
const second = await dateOf(), after = Date.now();
console.log("one Date over a second's turn", first === second || after - before > 900, Math.floor(before / 1000) < Math.floor(after / 1000));

const p0 = performance.now(), d0 = Date.now(), n0 = Bun.nanoseconds(), h0 = process.hrtime.bigint();
for (let i = 0; i < 8; i++) {
  await Bun.sleep(50);
  work(100_000);
  await (await fetch(server.url)).text();
}
const p = performance.now() - p0, d = Date.now() - d0, n = (Bun.nanoseconds() - n0) / 1e6, h = Number(process.hrtime.bigint() - h0) / 1e6;
const near = (a: number, b: number) => Math.abs(a - b) < 100;
console.log("the sleeps at least", p >= 399, "Date as performance", near(d, p), "nanoseconds", near(n, p), "hrtime", near(h, p));
const sent = Date.parse(await dateOf());
console.log("the server's Date not ahead", sent <= Date.now(),);

// a child run to its end blocks the loop: its time counts once too
const t0 = performance.now(), b0 = Bun.nanoseconds();
Bun.spawnSync({ cmd: [process.execPath, "-e", "await Bun.sleep(300); const t = Date.now(); while (Date.now() - t < 200);"], stdout: "ignore", stderr: "ignore" });
const t1 = performance.now() - t0, b1 = (Bun.nanoseconds() - b0) / 1e6;
console.log("a child's run", t1 >= 190, "the clocks agree", near(t1, b1));
