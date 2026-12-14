// The loop's clock (JS11.4, net.go's step): each round of immediates reads the real clock and the due timers run between two
// rounds, so a loop of immediates waiting for a timer ends; setTimeout's delays out of range are 1 ms with a warning; a timeout
// given a _repeat repeats, from its own callback too; a timer set after a computation that read no clock starts then. Arbace's
// own, from Node's and Bun's documentation.
let stop = false, rounds = 0;
const t0 = performance.now();
setTimeout(() => { stop = true; }, 50);
while (!stop && rounds < 500_000) { // (the program reads no clock here: only the loop does)
  await new Promise<void>((r) => setImmediate(r));
  rounds++;
}
const took = performance.now() - t0;
console.log("the timer stopped the immediates", stop, "after its delay", took >= 49, "soon", took < 10_000, "rounds", rounds > 1);

// a busy wait sees the clock move, and Date with it
const d0 = Date.now();
while (Date.now() - d0 < 5);
console.log("a busy wait ends", Date.now() - d0 >= 5);

// a timer starts when it is set: what the program computed before, without a look at the clock, is not counted as waited
let sum = 0;
for (let i = 0; i < 3_000_000; i++) sum += i & 3;
const early = await new Promise<number>((r) => { let set = 0; setTimeout(() => r(performance.now() - set), 60); set = performance.now(); });
console.log("a timer after a computation", sum, "after its delay", early >= 59);

// delays out of range: 1 ms, a warning each kind
process.removeAllListeners("warning"); // the print on standard error is a listener too
const warnings: string[] = [];
process.on("warning", (w: any) => warnings.push(`${w.name}: ${w.message.split("\n")[0]}`));
const ran: string[] = [];
await new Promise<void>((resolve) => {
  setTimeout(() => ran.push("overflow"), 2 ** 31);
  setTimeout(() => ran.push("negative"), -5);
  setTimeout(() => ran.push("NaN"), NaN);
  setTimeout(resolve, 30);
});
await new Promise<void>((r) => setImmediate(r));
console.log(ran.join(" "));
for (const w of warnings) console.log(w);

// a timeout's _repeat set in its own callback: it fires again, each time from its last firing
let fired = 0;
await new Promise<void>((resolve) => {
  const t: any = setTimeout(() => {
    if (++fired === 1) t._repeat = 2;
    if (fired === 4) { clearTimeout(t); resolve(); }
  }, 1);
});
await Bun.sleep(10);
console.log("repeated", fired);
