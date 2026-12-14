// the stream operators of node:stream's Readable (stream.md's "Readable streams' operators": map, filter, flatMap, take, drop,
// forEach, some, every, find, reduce, toArray; JS11.4 STREAM): those that give a stream check their arguments at the call and
// return a Readable over a generator of their results; those that give a promise reject with the failed check. A mapper's
// results come out in the order of their items, at most `concurrency` of them running and `highWaterMark` waiting. It follows
// Node's lib/internal/streams/operators.js (Copyright Joyent, Inc. and other Node
// contributors, MIT: LICENSE.md, "Node.js").
import { AbortError, argType, nodeError, outOfRange, validateFunction, validateInteger, validateObject } from "arbace:layer/internal/errors";

export function validateAbortSignal(signal: any, name: string): void {
  if (signal === undefined || signal === null) return;
  if (typeof signal !== "object" || !("aborted" in signal)) throw argType(name, "an instance of AbortSignal", signal);
}

function checkOptions(options: any): any {
  if (options === undefined || options === null) return {};
  validateObject(options, "options");
  validateAbortSignal(options.signal, "options.signal");
  return options;
}

// a result no one is to see: filter's refused item, forEach's
const skipped = Symbol("skipped");

// mapped: FN's results over STREAM's items, in their order; the settings are checked by settings below
function settings(fn: any, options: any): { signal: any; concurrency: number; room: number } {
  validateFunction(fn, "fn");
  const o = checkOptions(options);
  const concurrency = o.concurrency === undefined || o.concurrency === null ? 1 : Math.floor(o.concurrency);
  validateInteger(concurrency, "options.concurrency", 1);
  const waiting = o.highWaterMark === undefined || o.highWaterMark === null ? concurrency - 1 : Math.floor(o.highWaterMark);
  validateInteger(waiting, "options.highWaterMark", 0);
  return { signal: o.signal ?? undefined, concurrency, room: waiting + concurrency };
}

async function* mapped(stream: any, fn: any, { signal, concurrency, room }: any): AsyncGenerator<any> {
  const G: any = globalThis;
  const given = { signal: G.AbortSignal.any(signal ? [signal] : []) };
  const results: Promise<any>[] = []; // each handled where it is made, so a late failure is no unhandled rejection
  let running = 0, over = false, ended = false;
  let taker: any, feeder: any;
  const wakeTaker = () => {
    const w = taker;
    taker = undefined;
    w?.();
  };
  const wakeFeeder = () => {
    if (!over && (running >= concurrency || results.length >= room)) return;
    const w = feeder;
    feeder = undefined;
    w?.();
  };
  const put = (p: Promise<any>) => {
    running++;
    p.then(() => {
      running--;
      wakeFeeder();
    }, () => {
      running--;
      over = true;
      wakeFeeder();
    });
    results.push(p);
    wakeTaker();
  };
  const feed = async () => {
    try {
      for await (const item of stream) {
        if (over) return;
        if (given.signal.aborted) throw new AbortError();
        let p: Promise<any>;
        try {
          const v = fn(item, given);
          if (v === skipped) continue;
          p = Promise.resolve(v);
        } catch (e) {
          p = Promise.reject(e);
        }
        put(p);
        if (!over && (running >= concurrency || results.length >= room)) await new Promise((r) => (feeder = r));
      }
    } catch (e) {
      put(Promise.reject(e));
    } finally {
      ended = true;
      wakeTaker();
    }
  };
  void feed();
  try {
    for (;;) {
      while (results.length > 0) {
        const v = await results[0];
        if (given.signal.aborted) throw new AbortError();
        if (v !== skipped) yield v;
        results.shift();
        wakeFeeder();
      }
      if (ended) return;
      await new Promise((r) => (taker = r));
    }
  } finally {
    over = true;
    wakeFeeder();
  }
}

function filtering(fn: any): any {
  return async (item: any, options: any) => ((await fn(item, options)) ? item : skipped);
}

// the number of take and drop, as the iterator helpers' proposal converts it
function count(n: any): number {
  n = Number(n);
  if (Number.isNaN(n)) return 0;
  if (n < 0) throw outOfRange("number", ">= 0", n);
  return n;
}

const giveStream: Record<string, (...args: any[]) => any> = {
  map(this: any, fn: any, options?: any) {
    return mapped(this, fn, settings(fn, options));
  },
  filter(this: any, fn: any, options?: any) {
    const s = settings(fn, options);
    return mapped(this, filtering(fn), s);
  },
  flatMap(this: any, fn: any, options?: any) {
    const s = settings(fn, options), self = this;
    return (async function* () {
      for await (const items of mapped(self, fn, s)) yield* items;
    })();
  },
  drop(this: any, number: any, options?: any) {
    const { signal } = checkOptions(options);
    let n = count(number);
    const self = this;
    return (async function* () {
      if (signal?.aborted) throw new AbortError();
      for await (const item of self) {
        if (signal?.aborted) throw new AbortError();
        if (n > 0) n--;
        else yield item;
      }
    })();
  },
  take(this: any, number: any, options?: any) {
    const { signal } = checkOptions(options);
    let n = count(number);
    const self = this;
    return (async function* () {
      if (signal?.aborted) throw new AbortError();
      for await (const item of self) {
        if (signal?.aborted) throw new AbortError();
        if (n-- > 0) yield item;
        // the item after the last one is not asked for
        if (n <= 0) return;
      }
    })();
  },
};

const givePromise: Record<string, (...args: any[]) => Promise<any>> = {
  async forEach(this: any, fn: any, options?: any) {
    const s = settings(fn, options);
    const run = async (item: any, o: any) => {
      await fn(item, o);
      return skipped;
    };
    for await (const _ of mapped(this, run, s)) void _;
  },
  async some(this: any, fn: any, options?: any) {
    const s = settings(fn, options);
    for await (const _ of mapped(this, filtering(fn), s)) return true;
    return false;
  },
  async every(this: any, fn: any, options?: any) {
    const s = settings(fn, options);
    const refuted = async (item: any, o: any) => ((await fn(item, o)) ? skipped : item);
    for await (const _ of mapped(this, refuted, s)) return false;
    return true;
  },
  async find(this: any, fn: any, options?: any) {
    const s = settings(fn, options);
    for await (const item of mapped(this, filtering(fn), s)) return item;
    return undefined;
  },
  async toArray(this: any, options?: any) {
    const { signal } = checkOptions(options);
    const out: any[] = [];
    for await (const item of this) {
      if (signal?.aborted) throw new AbortError(undefined, { cause: signal.reason });
      out.push(item);
    }
    return out;
  },
  async reduce(this: any, reducer: any, initialValue?: any, options?: any) {
    validateFunction(reducer, "reducer");
    const { signal } = checkOptions(options);
    let value = initialValue, has = arguments.length > 1;
    if (signal?.aborted) {
      const e = new AbortError(undefined, { cause: signal.reason });
      this.once("error", () => {}); // the promise carries it
      const closed = this.destroyed ? undefined : new Promise((r) => this.once("close", r));
      this.destroy(e);
      await closed;
      throw e;
    }
    const ac = new AbortController();
    signal?.addEventListener("abort", () => ac.abort(), { once: true });
    try {
      for await (const item of this) {
        if (signal?.aborted) throw new AbortError();
        if (has) value = await reducer(value, item, { signal: ac.signal });
        else {
          value = item;
          has = true;
        }
      }
      if (!has) throw nodeError(TypeError, "ERR_MISSING_ARGS", "Reduce of an empty stream requires an initial value");
    } finally {
      ac.abort();
    }
    return value;
  },
};

// the documented lengths (an optional argument is no parameter of take and drop)
const lengths: Record<string, number> = { map: 2, filter: 2, flatMap: 2, take: 1, drop: 1, forEach: 2, some: 1, every: 1, find: 2, toArray: 1, reduce: 3 };

export function installOperators(Readable: any): void {
  const define = (name: string, value: any) => {
    Object.defineProperty(value, "name", { value: name });
    Object.defineProperty(value, "length", { value: lengths[name] });
    Object.defineProperty(Readable.prototype, name, { value, enumerable: false, configurable: true, writable: true });
  };
  const noConstructor = (made: any) => {
    if (made) throw nodeError(TypeError, "ERR_ILLEGAL_CONSTRUCTOR", "Illegal constructor");
  };
  for (const name of Object.keys(giveStream)) {
    const op = giveStream[name];
    define(name, function (this: any, ...args: any[]) {
      noConstructor(new.target);
      return Readable.from(op.apply(this, args));
    });
  }
  for (const name of Object.keys(givePromise)) {
    const op = givePromise[name];
    define(name, function (this: any, ...args: any[]) {
      noConstructor(new.target);
      return Promise.resolve().then(() => op.apply(this, args));
    });
  }
}
