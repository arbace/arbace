// node:timers/promises (doc/js/SPEC.md §17.2's JS10.4) as Node's documentation states it (timers.md, "Timers Promises
// API"): setTimeout and setImmediate resolving to their value, setInterval an async iterator, an AbortSignal's abort
// rejecting with an AbortError; scheduler.wait and scheduler.yield. Arbace's own, from the documentation.
import { AbortError, argType } from "arbace:layer/internal/errors";
const g: any = globalThis;
// an abort is heard whatever another of the signal's listeners stops (Node's kResistStopPropagation, events.ts)
const observed: any = { once: true, [Symbol.for("nodejs.kResistStopPropagation")]: true };

function checkOptions(options: any): any {
  if (options === undefined) return {};
  if (options === null || typeof options !== "object") throw argType("options", "of type object", options);
  const s = options.signal;
  if (s !== undefined && (s === null || typeof s !== "object" || !("aborted" in s))) {
    throw argType("options.signal", "an instance of AbortSignal", s);
  }
  return options;
}

function abortError(signal: any): any {
  return new AbortError(undefined, { cause: signal?.reason });
}

function later(arm: (done: () => void) => any, disarm: (id: any) => void, value: any, options: any): Promise<any> {
  const { signal } = checkOptions(options);
  if (signal?.aborted) return Promise.reject(abortError(signal));
  return new Promise((resolve, reject) => {
    const onAbort = () => {
      disarm(id);
      reject(abortError(signal));
    };
    const id = arm(() => {
      signal?.removeEventListener?.("abort", onAbort);
      resolve(value);
    });
    signal?.addEventListener?.("abort", onAbort, observed);
  });
}

export function setTimeout(delay?: number, value?: any, options?: any): Promise<any> {
  return later((done) => g.setTimeout(done, delay), g.clearTimeout, value, options);
}

export function setImmediate(value?: any, options?: any): Promise<any> {
  return later((done) => g.setImmediate(done), g.clearImmediate, value, options);
}

export function setInterval(delay?: number, value?: any, options?: any): AsyncIterableIterator<any> {
  const { signal } = checkOptions(options);
  let ticks = 0;
  let wake: any = null;
  let done = false;
  let failed: any = null;
  const id = g.setInterval(() => {
    ticks++;
    if (wake) {
      const w = wake;
      wake = null;
      w();
    }
  }, delay);
  const stop = () => {
    done = true;
    g.clearInterval(id);
  };
  const onAbort = () => {
    stop();
    failed = abortError(signal);
    if (wake) {
      const w = wake;
      wake = null;
      w();
    }
  };
  if (signal?.aborted) onAbort();
  else signal?.addEventListener?.("abort", onAbort, observed);
  const it: any = {
    async next() {
      if (ticks === 0 && !done && !failed) await new Promise<void>((r) => (wake = r));
      if (failed) {
        const e = failed;
        failed = null;
        throw e;
      }
      if (ticks > 0) {
        ticks--;
        return { value, done: false };
      }
      return { value: undefined, done: true };
    },
    async return() {
      stop();
      signal?.removeEventListener?.("abort", onAbort);
      return { value: undefined, done: true };
    },
    [Symbol.asyncIterator]() {
      return this;
    },
  };
  return it;
}

export const scheduler = {
  wait(delay: number, options?: any): Promise<void> {
    return setTimeout(delay, undefined, options);
  },
  yield(): Promise<void> {
    return setImmediate();
  },
};

export default { setTimeout, setImmediate, setInterval, scheduler };
