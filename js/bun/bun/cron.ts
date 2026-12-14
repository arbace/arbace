// Bun.cron (doc/js/SPEC.md §17.2, JS11.4): cron expressions parsed and walked (Bun.cron.parse), and the in-process job,
// Bun.cron(schedule, handler), a CronJob over setTimeout, so jest's fake timers drive it. Bun.cron(path, schedule, title) and
// Bun.cron.remove ask the operating system's cron daemon, which the sandbox does not have: they check their arguments and
// refuse by name. The local zone is the layer's Date's (UTC); another IANA zone waits for ECMA-402 (JSS8). Arbace's own, from
// the documentation (docs/runtime/cron.mdx) and the messages Bun's tests state.
import { absent } from "arbace:layer/bun/misc";

const DAY = 86_400_000, MINUTE = 60_000, MAX = 8.64e15, LONGEST = 2 ** 31 - 1;
const months = ["january", "february", "march", "april", "may", "june", "july", "august", "september", "october", "november", "december"];
const days = ["sunday", "monday", "tuesday", "wednesday", "thursday", "friday", "saturday"];
const nicknames: Record<string, string> = {
  __proto__: null as any, "@yearly": "0 0 1 1 *", "@annually": "0 0 1 1 *", "@monthly": "0 0 1 * *", "@weekly": "0 0 * * 0",
  "@daily": "0 0 * * *", "@midnight": "0 0 * * *", "@hourly": "0 * * * *",
};

// A schedule: each field's values as a set of booleans; run: whether the minute or the hour is *, so that a repeated hour's
// minutes fire again; either: the day of month and the day of week both restricted, one of them enough
interface Schedule { minute: boolean[]; hour: boolean[]; date: boolean[]; month: boolean[]; day: boolean[]; run: boolean; either: boolean }

function invalid(expr: string): TypeError {
  return new TypeError(`Invalid cron expression '${expr}': expected 5 space-separated fields (minute hour day-of-month month day-of-week) or a nickname like @daily`);
}

function field(text: string, lo: number, hi: number, names: string[] | null, base: number): boolean[] | null {
  const set: boolean[] = new Array(hi + 1).fill(false);
  const value = (s: string): number => {
    if (/^\d{1,3}$/.test(s)) return +s;
    const i = names === null ? -1 : names.findIndex(n => n === s.toLowerCase() || n.slice(0, 3) === s.toLowerCase());
    return i < 0 ? NaN : i + base;
  };
  for (const item of text.split(",")) {
    const m = /^(\*|[A-Za-z0-9]+)(?:-([A-Za-z0-9]+))?(?:\/(\d{1,3}))?$/.exec(item);
    if (m === null || (m[1] === "*" && m[2] !== undefined)) return null;
    const from = m[1] === "*" ? lo : value(m[1]);
    const to = m[2] !== undefined ? value(m[2]) : m[1] === "*" || m[3] !== undefined ? hi : from;
    const step = m[3] === undefined ? 1 : +m[3];
    if (!(from >= lo && to <= hi && from <= to && step > 0)) return null;
    for (let v = from; v <= to; v += step) set[v] = true;
  }
  return set;
}

function schedule(expr: string): Schedule {
  const trimmed = expr.trim();
  const f = (trimmed[0] === "@" ? nicknames[trimmed.toLowerCase()] ?? "" : trimmed).split(/[ \t]+/);
  if (f.length !== 5) throw invalid(expr);
  const minute = field(f[0], 0, 59, null, 0), hour = field(f[1], 0, 23, null, 0), date = field(f[2], 1, 31, null, 0);
  const month = field(f[3], 1, 12, months, 1);
  // 0 and 7 are both Sunday, the * and an open step ending on Saturday
  const day = field(f[4].replace(/^\*(?=\/|$)/, "0-6"), 0, 7, days, 0);
  if (!minute || !hour || !date || !month || !day) throw invalid(expr);
  if (day[7]) day[0] = true;
  return { minute, hour, date, month, day, run: f[0] === "*" || f[1] === "*", either: f[2][0] !== "*" && f[4][0] !== "*" };
}

function dayMatches(s: Schedule, d: Date): boolean {
  if (!s.month[d.getMonth() + 1]) return false;
  const date = s.date[d.getDate()], day = s.day[d.getDay()];
  return s.either ? date || day : date && day;
}

// next: the first instant after from that s matches, or null when there is none within 8 years or within a Date's range
function next(s: Schedule, from: number): number | null {
  const start = new Date(from);
  const at = (t: number) => (t > from && t <= MAX ? t : null);
  const last = from + 8 * 366 * DAY;
  if (s.run) {
    // minute by minute, a day or an hour that does not match passed over: both halves of a repeated hour are walked
    let t = (Math.floor(from / MINUTE) + 1) * MINUTE;
    while (t <= MAX && t <= last) {
      const d = new Date(t);
      if (!dayMatches(s, d)) {
        const n = !s.month[d.getMonth() + 1] ? new Date(d.getFullYear(), d.getMonth() + 1, 1) : new Date(d.getFullYear(), d.getMonth(), d.getDate() + 1);
        if (d.getFullYear() < 100) n.setFullYear(d.getFullYear());
        t = Math.max(+n, t + MINUTE) || Infinity;
      } else if (!s.hour[d.getHours()]) t += (60 - d.getMinutes()) * MINUTE;
      else if (!s.minute[d.getMinutes()]) t += MINUTE;
      else return at(t);
    }
    return null;
  }
  // each matching day's times by the wall clock: a repeated hour's first occurrence, a missing hour's first time alone, shifted
  const d = new Date(start.getFullYear(), start.getMonth(), start.getDate());
  if (start.getFullYear() < 100) d.setFullYear(start.getFullYear());
  for (; +d <= last; s.month[d.getMonth() + 1] ? d.setDate(d.getDate() + 1) : d.setMonth(d.getMonth() + 1, 1)) {
    if (!dayMatches(s, d)) continue;
    let shifted = false;
    for (let h = 0; h < 24; h++) {
      if (!s.hour[h]) continue;
      for (let m = 0; m < 60; m++) {
        if (!s.minute[m]) continue;
        const t = new Date(+d);
        t.setHours(h, m, 0, 0);
        if (t.getHours() !== h || t.getMinutes() !== m) {
          if (shifted) continue;
          shifted = true;
        }
        if (+t > from) return at(+t);
      }
    }
  }
  return null;
}

// checkZone(options): options.tz, undefined or a zone the layer has
function checkZone(options: any): void {
  const tz = options === undefined || options === null ? undefined : options.tz;
  if (tz === undefined) return;
  if (typeof tz !== "string") throw new TypeError("options.tz must be a string");
  if (!/^(?:UTC|GMT|Etc\/(?:UTC|GMT|UCT|Universal|Zulu)|UCT|Universal|Zulu)$/i.test(tz)) {
    throw new TypeError(`unknown time zone '${tz}' (Arbace's Bun layer has UTC alone: ECMA-402 is parked)`);
  }
}

function parse(expression?: any, relativeDate?: any, options?: any): Date | null {
  if (typeof expression !== "string") throw new TypeError("Bun.cron.parse() expects a string cron expression as the first argument");
  const s = schedule(expression);
  let from = Date.now();
  if (relativeDate !== undefined && relativeDate !== null) {
    if (typeof relativeDate !== "number" && !(relativeDate instanceof Date)) throw new TypeError("Bun.cron.parse() expects a Date or a number of milliseconds as the second argument");
    from = +relativeDate;
  }
  checkZone(options);
  if (!(Math.abs(from) <= MAX)) throw new TypeError("Invalid date value");
  const t = next(s, from);
  return t === null ? null : new Date(t);
}

const make = Symbol("make");

// CronJob: one timer at a time, armed for the next match when the job is made and again once the handler's result settles
class CronJob {
  #expr: string;
  #schedule: Schedule;
  #handler: Function;
  #timer: any = undefined;
  #stopped = false;
  #kept = true;

  constructor(key: any, expr: string, s: Schedule, handler: Function, first: number) {
    if (key !== make) throw new TypeError("CronJob cannot be constructed directly");
    this.#expr = expr;
    this.#schedule = s;
    this.#handler = handler;
    this.#wait(first);
  }

  // a delay beyond setTimeout's goes in parts; the clock is asked again at each part's end
  #wait(due: number): void {
    const left = Math.max(due - Date.now(), 0);
    this.#set(() => (Date.now() < due ? this.#wait(due) : this.#fire()), Math.min(left, LONGEST));
  }

  #set(f: () => void, ms: number): void {
    this.#timer = setTimeout(f, ms);
    if (!this.#kept) this.#timer.unref();
  }

  #again(): void {
    if (this.#stopped) return;
    clearTimeout(this.#timer);
    const due = next(this.#schedule, Date.now());
    if (due !== null) this.#wait(due);
  }

  #fire(): void {
    let result: any;
    try {
      result = this.#handler.call(this);
    } catch (e) {
      this.#again();
      throw e;
    }
    if (result instanceof Promise) {
      // a job whose handler still runs keeps the process as one that waits does
      if (!this.#stopped) this.#set(() => {}, LONGEST);
      result.then(() => this.#again(), e => { this.#again(); throw e; });
    } else this.#again();
  }

  get cron(): string {
    return this.#expr;
  }

  stop(): this {
    this.#stopped = true;
    clearTimeout(this.#timer);
    this.#timer = undefined;
    return this;
  }

  ref(): this {
    this.#kept = true;
    this.#timer?.ref();
    return this;
  }

  unref(): this {
    this.#kept = false;
    this.#timer?.unref();
    return this;
  }

  [Symbol.dispose](): void {
    this.stop();
  }
}

function checkTitle(title: any): void {
  if (typeof title !== "string") throw new TypeError("Bun.cron() expects a string title");
  if (!/^[A-Za-z0-9_-]+$/.test(title)) throw new TypeError("Cron job title must contain only alphanumeric characters, hyphens, and underscores");
}

export function cron(first?: any, second?: any, third?: any): any {
  if (typeof second === "function") {
    if (typeof first !== "string") throw new TypeError("Bun.cron() expects a string cron expression as the first argument");
    const s = schedule(first);
    checkZone(third);
    const now = Date.now();
    const due = Math.abs(now) <= MAX ? next(s, now) : null;
    if (due === null) throw new TypeError(`Cron expression '${first}' has no future occurrences`);
    return new CronJob(make, first, s, second, due);
  }
  if (typeof first !== "string") throw new TypeError("Bun.cron() expects a string path as the first argument");
  if (typeof second !== "string") throw new TypeError("Bun.cron() expects a string cron expression as the second argument");
  checkTitle(third);
  schedule(second);
  if (first.includes("%")) throw new TypeError("Cron job path must not contain percent signs");
  throw absent("Bun.cron(path, schedule, title)", "the sandbox has no cron daemon");
}

Object.defineProperties(cron, {
  parse: { value: parse, writable: true, enumerable: true, configurable: true },
  remove: {
    value: function remove(title?: any): any {
      checkTitle(title);
      throw absent("Bun.cron.remove", "the sandbox has no cron daemon");
    }, writable: true, enumerable: true, configurable: true,
  },
});

export default { cron };
