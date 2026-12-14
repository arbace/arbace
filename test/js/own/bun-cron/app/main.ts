// Bun.cron (JS11.4, js/bun/bun/cron.ts): the expressions' syntax, the next match, the in-process job on a test's clock; and
// Bun.randomUUIDv5. Arbace's own, from Bun's documentation (docs/runtime/cron.mdx) and RFC 9562.
const { jest } = (Bun as any).jest(import.meta.path);
const { cron, randomUUIDv5 } = Bun as any;
const attempt = (f: () => any) => { try { return f(); } catch (e: any) { return `${e.name}: ${e.message}`; } };
const from = new Date("2026-01-01T00:00:00Z"); // a Thursday
const next = (e: string, f: any = from) => attempt(() => { const d = cron.parse(e, f); return d && d.toISOString(); });
for (const e of ["* * * * *", "*/15 * * * *", "30 9 * * MON-FRI", "0 0 13 * 5", "0 0 29 2 *", "0 0 30 2 *", "@weekly", "0 9 1 january,JUN *", "0 0 * * 7", "5-10/5 22 * * *", "0 0 31 12 *"]) console.log(e, next(e));
for (const e of ["", "* * * *", "* * * * * *", "60 * * * *", "* 24 * * *", "* * 0 * *", "* * * 13 *", "* * * * 8", "1,,3 * * * *", "*/0 * * * *", "5-1 * * * *", "* * * * Mond", "@never"]) console.log(JSON.stringify(e), next(e).slice(0, 35));
console.log(next("* * * * *", 8.64e15), next("* * * * *", 8.64e15 - 60_000), next("* * * * *", NaN));
console.log(attempt(() => cron.parse("* * * * *", 0, { tz: "utc" }).toISOString()), attempt(() => cron.parse("* * * * *", 0, { tz: 4 })), attempt(() => cron.parse("* * * * *", 0, { tz: "" })).slice(0, 29));

jest.useFakeTimers({ now: new Date("2026-01-01T12:00:30Z") });
const fired: string[] = [];
let release: any;
const job = cron("*/2 * * * *", function (this: any) {
  fired.push(new Date().toISOString().slice(11, 19) + (this === job ? "" : " not the job"));
  if (fired.length === 2) return new Promise((r) => { release = r; });
});
console.log(job.cron, job.unref() === job, job.ref() === job, typeof job[Symbol.dispose]);
jest.advanceTimersByTime(89_999);
console.log(fired.length);
jest.advanceTimersByTime(1);
jest.advanceTimersByTime(600_000);
console.log(fired.join(" "));
// the second call's promise holds the next one back
release();
await Promise.resolve();
await Promise.resolve();
jest.advanceTimersByTime(120_000);
console.log(fired.join(" "));
job.stop();
jest.advanceTimersByTime(600_000);
console.log(fired.length, jest.getTimerCount());
jest.useRealTimers();
console.log(attempt(() => cron("0 0 30 2 *", () => {})), "|", attempt(() => cron("./job.ts", "* * * * *", "a-title")), "|", attempt(() => cron("./job.ts", "* * * * *", "a title")));

console.log(randomUUIDv5("www.example.com", "dns"), randomUUIDv5("www.example.com", "URL"), randomUUIDv5(new TextEncoder().encode("www.example.com"), new Uint8Array(16), "base64url"));
console.log(randomUUIDv5("a", "dns", "buffer"), attempt(() => randomUUIDv5("a", "no uuid")), "|", attempt(() => randomUUIDv5("a", new Uint8Array(3))), "|", attempt(() => randomUUIDv5("a", "dns", "utf8")));
