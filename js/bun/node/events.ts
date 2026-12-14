// the emitter below (init, add, onceWrapper, removeListener, removeAllListeners, the capture of rejections, on's iterator) follows
// Node's lib/events.js, and addAbortListener lib/internal/events/abort_listener.js (nodejs/node), whose notice follows (LICENSE.md, "Node.js").
/*
 * Copyright Joyent, Inc. and other Node contributors.
 *
 * Permission is hereby granted, free of charge, to any person obtaining a
 * copy of this software and associated documentation files (the
 * "Software"), to deal in the Software without restriction, including
 * without limitation the rights to use, copy, modify, merge, publish,
 * distribute, sublicense, and/or sell copies of the Software, and to permit
 * persons to whom the Software is furnished to do so, subject to the
 * following conditions:
 *
 * The above copyright notice and this permission notice shall be included
 * in all copies or substantial portions of the Software.
 *
 * THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS
 * OR IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF
 * MERCHANTABILITY, FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN
 * NO EVENT SHALL THE AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM,
 * DAMAGES OR OTHER LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR
 * OTHERWISE, ARISING FROM, OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE
 * USE OR OTHER DEALINGS IN THE SOFTWARE.
 */
// node:events (doc/js/SPEC.md §17.2's JS10.4) as Node's documentation states it (events.md): EventEmitter (a function a
// subclass may call, as util.inherits' users do; its listeners in _events, each name's one function or array), its
// 'newListener' and 'removeListener' events, 'error' without a listener thrown, errorMonitor, captureRejections, the
// listener limit; and the statics once, on, listenerCount, getEventListeners, getMaxListeners, setMaxListeners,
// addAbortListener. The MaxListenersExceededWarning is noted on the emitter, not printed (process.emitWarning is JS10.3's).
import { argType, nodeError, validateFunction, validateNumber, AbortError, describe } from "arbace:layer/internal/errors";
import { inspect } from "arbace:layer/internal/inspect";
import web from "arbace:native/web";

const kResistStopPropagation = Symbol.for("nodejs.kResistStopPropagation");

const kCapture = Symbol("kCapture");
export const captureRejectionSymbol = Symbol.for("nodejs.rejection");
export const errorMonitor = Symbol("events.errorMonitor");
let defaultMax = 10;
let captureDefault = false;

function checkListener(l: any): void {
  if (typeof l !== "function") throw argType("listener", "of type function", l);
}

export function EventEmitter(this: any, opts?: any): any {
  if (this === undefined || this === null || this === globalThis) {
    return new (EventEmitter as any)(opts);
  }
  (EventEmitter as any).init.call(this, opts);
}

const proto: any = EventEmitter.prototype;
proto._events = undefined;
proto._eventsCount = 0;
proto._maxListeners = undefined;

(EventEmitter as any).init = function (this: any, opts?: any) {
  if (this._events === undefined || this._events === Object.getPrototypeOf(this)._events) {
    this._events = Object.create(null);
    this._eventsCount = 0;
  }
  this._maxListeners = this._maxListeners || undefined;
  if (opts?.captureRejections !== undefined) {
    if (typeof opts.captureRejections !== "boolean") throw argType("options.captureRejections", "of type boolean", opts.captureRejections);
    this[kCapture] = opts.captureRejections;
  } else this[kCapture] = captureDefault;
};

proto.setMaxListeners = function (n: number) {
  if (typeof n !== "number" || n < 0 || Number.isNaN(n)) {
    throw nodeError(RangeError, "ERR_OUT_OF_RANGE", 'The value of "n" is out of range. It must be a non-negative number. Received ' + inspect(n));
  }
  this._maxListeners = n;
  return this;
};

proto.getMaxListeners = function () {
  void this._events; // a receiver's _events getter is read (and may throw) as Bun's native prototype reads it
  return this._maxListeners === undefined ? defaultMax : this._maxListeners;
};

function events(t: any): any {
  if (t._events === undefined) {
    t._events = Object.create(null);
    t._eventsCount = 0;
  }
  return t._events;
}

function add(t: any, name: any, l: any, prepend: boolean): any {
  checkListener(l);
  let evs = events(t);
  if (evs.newListener !== undefined) {
    t.emit("newListener", name, l.listener ? l.listener : l);
    evs = t._events;
  }
  const cur = evs[name];
  if (cur === undefined) {
    evs[name] = l;
    t._eventsCount++;
  } else {
    const arr = typeof cur === "function" ? (evs[name] = prepend ? [l, cur] : [cur, l]) : cur;
    if (typeof cur !== "function") prepend ? arr.unshift(l) : arr.push(l);
    const m = t.getMaxListeners();
    if (m > 0 && arr.length > m && !arr.warned) {
      arr.warned = true;
      const w: any = new Error("Possible EventEmitter memory leak detected. " + arr.length + " " + String(name) + " listeners added to " + inspect(t, { depth: -1 }) + ". MaxListeners is " + m + ". Use emitter.setMaxListeners() to increase limit");
      w.name = "MaxListenersExceededWarning";
      w.emitter = t;
      w.type = name;
      w.count = arr.length;
    }
  }
  return t;
}

proto.addListener = function (name: any, l: any) {
  return add(this, name, l, false);
};
proto.on = proto.addListener;
proto.prependListener = function (name: any, l: any) {
  return add(this, name, l, true);
};

function onceWrap(t: any, name: any, l: any): any {
  return onceWrapper({ fired: false, t, name, l });
}
// a function of its own, so that the wrapper's scope holds the state alone (not onceWrap's parameters, which would keep the emitter)
function onceWrapper(state: any): any {
  function wrapped(this: any, ...args: any[]) {
    if (!state.fired) {
      const { t, l } = state;
      t.removeListener(state.name, wrapped);
      state.fired = true;
      // a fired wrapper drops its refs: holding it (rawListeners()' array) does not keep the emitter alive
      state.t = state.l = null;
      return Reflect.apply(l, t, args);
    }
  }
  (wrapped as any).listener = state.l;
  return wrapped;
}

proto.once = function (name: any, l: any) {
  checkListener(l);
  return (typeof this.on === "function" ? this.on : proto.on).call(this, name, onceWrap(this, name, l));
};
proto.prependOnceListener = function (name: any, l: any) {
  checkListener(l);
  return this.prependListener(name, onceWrap(this, name, l));
};

proto.removeListener = function (name: any, l: any) {
  checkListener(l);
  const evs = this._events;
  if (evs === undefined) return this;
  const list = evs[name];
  if (list === undefined) return this;
  if (list === l || list.listener === l) {
    this._eventsCount--;
    if (this._eventsCount === 0) this._events = Object.create(null);
    else delete evs[name];
    if (evs.removeListener !== undefined) this.emit("removeListener", name, list.listener || l);
  } else if (typeof list !== "function") {
    let at = -1;
    for (let i = list.length - 1; i >= 0; i--) {
      if (list[i] === l || list[i].listener === l) {
        at = i;
        break;
      }
    }
    if (at < 0) return this;
    const removed = list[at];
    if (at === 0) list.shift();
    else list.splice(at, 1);
    if (list.length === 1) evs[name] = list[0];
    if (evs.removeListener !== undefined) this.emit("removeListener", name, removed.listener || l);
  }
  return this;
};
proto.off = proto.removeListener;

proto.removeAllListeners = function (name?: any) {
  const evs = this._events;
  if (evs === undefined) return this;
  if (evs.removeListener === undefined) {
    if (arguments.length === 0) {
      this._events = Object.create(null);
      this._eventsCount = 0;
    } else if (evs[name] !== undefined) {
      if (--this._eventsCount === 0) this._events = Object.create(null);
      else delete evs[name];
    }
    return this;
  }
  if (arguments.length === 0) {
    for (const k of Reflect.ownKeys(evs)) {
      if (k === "removeListener") continue;
      this.removeAllListeners(k);
    }
    this.removeAllListeners("removeListener");
    this._events = Object.create(null);
    this._eventsCount = 0;
    return this;
  }
  const ls = evs[name];
  if (typeof ls === "function") this.removeListener(name, ls);
  else if (ls !== undefined) for (let i = ls.length - 1; i >= 0; i--) this.removeListener(name, ls[i]);
  return this;
};

proto.emit = function (name: any, ...args: any[]) {
  let doError = name === "error";
  const evs = this._events;
  if (evs !== undefined) {
    if (doError && evs[errorMonitor] !== undefined) this.emit(errorMonitor, ...args);
    doError = doError && evs.error === undefined;
  } else if (!doError) return false;
  if (doError) {
    const er = args[0];
    if (er instanceof Error) throw er;
    let s: string;
    try {
      s = inspect(er);
    } catch {
      s = String(er);
    }
    const e: any = nodeError(Error, "ERR_UNHANDLED_ERROR", "Unhandled error. (" + s + ")");
    e.context = er;
    throw e;
  }
  const h = evs[name];
  if (h === undefined) return false;
  if (typeof h === "function") {
    const r = Reflect.apply(h, this, args);
    if (r !== undefined && r !== null && this[kCapture]) capture(this, r, name, args);
  } else {
    for (const l of h.slice()) {
      const r = Reflect.apply(l, this, args);
      if (r !== undefined && r !== null && this[kCapture]) capture(this, r, name, args);
    }
  }
  return true;
};

function capture(t: any, r: any, name: any, args: any[]): void {
  if (typeof r.then !== "function") return;
  r.then(undefined, (err: any) => {
    Promise.resolve().then(() => {
      if (typeof t[captureRejectionSymbol] === "function") t[captureRejectionSymbol](err, name, ...args);
      else {
        const prev = t[kCapture];
        try {
          t[kCapture] = false;
          t.emit("error", err);
        } finally {
          t[kCapture] = prev;
        }
      }
    });
  });
}

function listenersOf(t: any, name: any, unwrap: boolean): any[] {
  const evs = t._events;
  if (evs === undefined) return [];
  const l = evs[name];
  if (l === undefined) return [];
  const arr = typeof l === "function" ? [l] : l.slice();
  return unwrap ? arr.map((f: any) => f.listener || f) : arr;
}

proto.listeners = function (name: any) {
  return listenersOf(this, name, true);
};
proto.rawListeners = function (name: any) {
  return listenersOf(this, name, false);
};
proto.listenerCount = function (name: any, listener?: any) {
  const evs = this._events;
  if (evs === undefined) return 0;
  const l = evs[name];
  if (l === undefined) return 0;
  const arr = typeof l === "function" ? [l] : l;
  if (listener != null) return arr.filter((f: any) => f === listener || f.listener === listener).length;
  return arr.length;
};
proto.eventNames = function () {
  const evs = this._events;
  return evs !== undefined && this._eventsCount > 0 ? Reflect.ownKeys(evs) : [];
};

const EE: any = EventEmitter;
Object.defineProperty(EE, "defaultMaxListeners", {
  enumerable: true,
  get: () => defaultMax,
  set: (n: number) => {
    if (typeof n !== "number" || n < 0 || Number.isNaN(n)) {
      throw nodeError(RangeError, "ERR_OUT_OF_RANGE", 'The value of "defaultMaxListeners" is out of range. It must be a non-negative number. Received ' + inspect(n));
    }
    defaultMax = n;
  },
});
Object.defineProperty(EE, "captureRejections", {
  enumerable: true,
  get: () => captureDefault,
  set: (v: boolean) => {
    if (typeof v !== "boolean") throw argType("EventEmitter.captureRejections", "of type boolean", v);
    captureDefault = v;
  },
});

function isEventTarget(t: any): boolean {
  return t && typeof t.addEventListener === "function" && typeof t.removeEventListener === "function" && typeof t.on !== "function";
}

export function listenerCount(emitter: any, name: any): number {
  if (isEventTarget(emitter)) return web.get("$eventListeners")(emitter, name).length;
  if (typeof emitter?.listenerCount === "function") return emitter.listenerCount(name);
  throw argType("emitter", "an instance of EventEmitter or EventTarget", emitter);
}

export function getEventListeners(t: any, name: any): any[] {
  if (typeof t?.listeners === "function") return t.listeners(name);
  if (isEventTarget(t)) return web.get("$eventListeners")(t, name);
  throw argType("emitter", "an instance of EventEmitter or EventTarget", t);
}

export function getMaxListeners(t: any): number {
  if (typeof t.getMaxListeners === "function") return t.getMaxListeners();
  return t._maxListeners ?? defaultMax;
}

export function setMaxListeners(n = defaultMax, ...targets: any[]): void {
  validateNumber(n, "n", 0);
  if (targets.length === 0) defaultMax = n;
  else for (const t of targets) {
    if (typeof t.setMaxListeners === "function") t.setMaxListeners(n);
    else t._maxListeners = n;
  }
}

function abortReason(signal: any): any {
  return new AbortError(undefined, { cause: signal?.reason });
}

// an async function, as Node's and Bun's: a bad argument rejects the promise, never throws (JS10.14)
export async function once(emitter: any, name: any, options: any = {}): Promise<any[]> {
  if (options === null || typeof options !== "object") throw argType("options", "of type object", options);
  const signal = options.signal;
  if (signal !== undefined && (signal === null || typeof signal !== "object" || !("aborted" in signal))) {
    throw argType("options.signal", "an instance of AbortSignal", signal);
  }
  if (signal?.aborted) return Promise.reject(abortReason(signal));
  return new Promise((resolve, reject) => {
    const onAbort = () => {
      cleanup();
      reject(abortReason(signal));
    };
    const onError = (err: any) => {
      cleanup();
      reject(err);
    };
    const onEvent = (...args: any[]) => {
      cleanup();
      resolve(args);
    };
    const cleanup = () => {
      if (isEventTarget(emitter)) emitter.removeEventListener(name, onEvent);
      else {
        emitter.removeListener(name, onEvent);
        if (name !== "error") emitter.removeListener("error", onError);
      }
      signal?.removeEventListener?.("abort", onAbort);
    };
    if (isEventTarget(emitter)) emitter.addEventListener(name, (ev: any) => onEvent(ev), { once: true });
    else {
      emitter.once(name, onEvent);
      if (name !== "error") emitter.once("error", onError);
    }
    signal?.addEventListener?.("abort", onAbort, { once: true, [kResistStopPropagation]: true });
  });
}

export function on(emitter: any, name: any, options: any = {}): AsyncIterableIterator<any[]> {
  const signal = options?.signal;
  const firstOnly = options?.[Symbol.for("nodejs.kFirstEventParam")] === true;
  if (signal?.aborted) throw abortReason(signal);
  const queue: any[][] = [];
  const waiting: any[] = [];
  let error: any = null;
  let finished = false;
  const highWaterMark = options?.highWaterMark ?? Number.MAX_SAFE_INTEGER;
  const lowWaterMark = options?.lowWaterMark ?? 1;
  let paused = false;
  const onEvent = (...args: any[]) => {
    // Symbol.for("nodejs.kFirstEventParam") in the options: each value the event's first argument alone (JS10.14)
    const v = firstOnly ? args[0] : args;
    const w = waiting.shift();
    if (w) w.resolve({ value: v, done: false });
    else {
      queue.push(v);
      if (!paused && queue.length > highWaterMark && typeof emitter.pause === "function") {
        paused = true;
        emitter.pause();
      }
    }
  };
  const onError = (err: any) => {
    finished = true;
    const w = waiting.shift();
    if (w) w.reject(err);
    else error = err;
    it.return();
  };
  const onClose = () => {
    finished = true;
    while (waiting.length) waiting.shift().resolve({ value: undefined, done: true });
    cleanup();
  };
  const onAbort = () => onError(abortReason(signal));
  const closers: any[] = options?.close ?? [];
  const cleanup = () => {
    if (isEventTarget(emitter)) emitter.removeEventListener(name, onEvent);
    else {
      emitter.removeListener(name, onEvent);
      if (name !== "error") emitter.removeListener("error", onError);
      for (const c of closers) emitter.removeListener(c, onClose);
    }
    signal?.removeEventListener?.("abort", onAbort);
  };
  if (isEventTarget(emitter)) emitter.addEventListener(name, onEvent);
  else {
    emitter.on(name, onEvent);
    if (name !== "error") emitter.on("error", onError);
    for (const c of closers) emitter.on(c, onClose);
  }
  signal?.addEventListener?.("abort", onAbort, { once: true });
  const it: any = {
    next(): Promise<any> {
      if (queue.length) {
        const v = queue.shift();
        if (paused && queue.length < lowWaterMark) {
          paused = false;
          if (!finished && typeof emitter.resume === "function") emitter.resume();
        }
        return Promise.resolve({ value: v, done: false });
      }
      if (error) {
        const e = error;
        error = null;
        return Promise.reject(e);
      }
      if (finished) return Promise.resolve({ value: undefined, done: true });
      return new Promise((resolve, reject) => waiting.push({ resolve, reject }));
    },
    return(): Promise<any> {
      cleanup();
      finished = true;
      while (waiting.length) waiting.shift().resolve({ value: undefined, done: true });
      return Promise.resolve({ value: undefined, done: true });
    },
    throw(err: any): Promise<any> {
      if (!err || !(err instanceof Error)) throw argType("EventEmitter.AsyncIterator", "of type Error", err);
      onError(err);
      return Promise.resolve({ value: undefined, done: true });
    },
    [Symbol.asyncIterator]() {
      return this;
    },
  };
  return it;
}

export function addAbortListener(signal: any, listener: any): any {
  if (signal === undefined) throw argType("signal", "an instance of AbortSignal", signal);
  validateFunction(listener, "listener");
  if (signal.aborted) Promise.resolve().then(() => listener());
  else signal.addEventListener("abort", listener, { once: true, [kResistStopPropagation]: true });
  return { [Symbol.dispose ?? Symbol.for("Symbol.dispose")]() { signal.removeEventListener("abort", listener); } };
}

export const usingDomains = false;
void describe;

Object.assign(EE, {
  EventEmitter, once, on, listenerCount, getEventListeners, getMaxListeners, setMaxListeners, addAbortListener,
  errorMonitor, captureRejectionSymbol, usingDomains,
});
EE.EventEmitterAsyncResource = class EventEmitterAsyncResource extends (EE as any) {};

// process is an EventEmitter: its prototype object (the host's, constructor `process`) inherits EventEmitter.prototype, as Bun's
// does, so that Object.getPrototypeOf(process) holds the emitter's methods for a plain receiver to borrow
{
  const proc: any = (globalThis as any).process;
  const pp = proc ? Object.getPrototypeOf(proc) : null;
  if (pp !== null && pp !== Object.prototype && Object.getPrototypeOf(pp) === Object.prototype) Object.setPrototypeOf(pp, proto);
  else if (pp === Object.prototype) {
    // the host gives process Object.prototype: a prototype object of its own, constructor `process`, in its place
    const ctor = function process() {};
    const own = Object.create(proto);
    Object.defineProperty(own, "constructor", { value: ctor, writable: true, configurable: true });
    Object.defineProperty(ctor, "prototype", { value: own });
    Object.setPrototypeOf(proc, own);
  }
}

export default EE;
