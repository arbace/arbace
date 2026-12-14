// bun:test's fake timers (JS11.4, fake.go): a clock of the test's own that only the test moves, with the timers set on it, Date,
// performance.now and process.hrtime; the program's real timers go on apart. Arbace's own, from Bun's documentation
// (docs/test/time.mdx) and Jest's.
const { jest, expect } = (Bun as any).jest(import.meta.path);
const attempt = (f: () => any) => { try { return f(); } catch (e: any) { return `${e.name} ${e.code ?? ""}: ${e.message}`; } };

const real = new Promise<string>((r) => setTimeout(() => r("the real timer ran"), 20));
console.log("active", jest.isFakeTimers(), attempt(() => jest.advanceTimersByTime(1)));
jest.useFakeTimers({ now: 1_000_000 });
console.log("active", jest.isFakeTimers(), "now", Date.now(), jest.now(), "clock" in setTimeout);

const log: string[] = [];
const at = (name: string) => () => log.push(`${name}@${Date.now() - 1_000_000}`);
setTimeout(at("b"), 20);
setTimeout(at("a"), 10);
setTimeout(at("zero"), 0);
const every = setInterval(at("every"), 15);
let immediates = 0;
setImmediate(() => { immediates++; }); // an immediate is not the clock's
const p0 = performance.now(), h0 = process.hrtime.bigint();
console.log("pending", jest.getTimerCount());
jest.advanceTimersByTime(9);
console.log(log.splice(0).join(" "));
jest.advanceTimersByTime(21);
console.log(log.splice(0).join(" "));
console.log("performance", performance.now() - p0, "hrtime", process.hrtime.bigint() - h0);
jest.advanceTimersToNextTimer();
console.log(log.splice(0).join(" "), "pending", jest.getTimerCount());
clearInterval(every);

// timers set by timers: runOnlyPendingTimers runs the ones there, runAllTimers all
setTimeout(() => { log.push("outer"); setTimeout(() => log.push("inner"), 5); }, 5);
jest.runOnlyPendingTimers();
console.log(log.splice(0).join(" "), jest.getTimerCount());
jest.runAllTimers();
console.log(log.splice(0).join(" "), jest.getTimerCount());
// a delay of 0 asked by a callback is the next millisecond's, after what is due in this one: setTimeout's, and Bun.sleep's
setTimeout(() => { Bun.sleep(0); }, 1);
jest.advanceTimersByTime(1);
console.log("sleep(0) in a callback waits", jest.getTimerCount());
jest.advanceTimersByTime(1);
console.log("and is over", jest.getTimerCount());
const t0 = Date.now();
setTimeout(() => { setTimeout(() => log.push(`next@${Date.now() - t0}`), 0); }, 3);
setTimeout(() => log.push(`same@${Date.now() - t0}`), 3);
jest.advanceTimersByTime(3);
console.log(log.splice(0).join(" "), jest.getTimerCount());
jest.advanceTimersByTime(1);
console.log(log.splice(0).join(" "), jest.getTimerCount());

// Bun.sleep and AbortSignal.timeout are on it too
let slept = false;
const sleeping = Bun.sleep(1000).then(() => { slept = true; });
const signal = AbortSignal.timeout(500);
jest.advanceTimersByTime(499);
const before = signal.aborted;
jest.advanceTimersByTime(501);
await sleeping;
console.log("slept", slept, "aborted", before, signal.aborted, signal.reason.name);

jest.setSystemTime(new Date("2020-02-29T00:00:00Z"));
console.log(new Date().toISOString(), jest.getTimerCount());
setTimeout(at("dropped"), 1);
jest.clearAllTimers();
console.log("cleared", jest.getTimerCount(), attempt(() => jest.advanceTimersByTime(-1)), "|", attempt(() => jest.useFakeTimers({ now: "x" })));
setTimeout(at("dropped"), 1);
jest.useRealTimers();
console.log("active", jest.isFakeTimers(), "clock" in setTimeout, Math.abs(Date.now() - 1_000_000) > 1e9);
console.log(await real, "immediates", immediates, log.length);
expect(log).toEqual([]);
