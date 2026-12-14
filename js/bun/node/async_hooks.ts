// node:async_hooks (doc/js/SPEC.md §17.2's JS10.13) as Node's documentation states it (async_context.md, async_hooks.md):
// AsyncLocalStorage (run, exit, getStore, enterWith, disable, bind, snapshot), AsyncResource (runInAsyncScope, bind,
// emitDestroy, asyncId, triggerAsyncId), createHook (its hooks never called: an approximation), executionAsyncId,
// triggerAsyncId, executionAsyncResource. The context: a frame of stores, carried by the callbacks the layer can see when the
// module is first loaded: setTimeout, setInterval, setImmediate, queueMicrotask, process.nextTick and the promise reactions
// then, catch and finally register; an await's continuation is the engine's own job and does not carry the store (an
// approximation, recorded: the engine has no host hook for its jobs' context). Arbace's own, from the documentation.
import { validateFunction } from "arbace:layer/internal/errors";

type Frame = Map<any, any>;
let current: Frame = new Map();
let nextId = 1;

function within<T>(frame: Frame, fn: () => T): T {
  const prev = current;
  current = frame;
  try {
    return fn();
  } finally {
    current = prev;
  }
}

function wrap(fn: any): any {
  if (typeof fn !== "function") return fn;
  const frame = current;
  if (frame.size === 0) return fn;
  return function (this: any, ...args: any[]) {
    return within(frame, () => fn.apply(this, args));
  };
}

const G: any = globalThis;
if (!G.__arbaceAsyncHooks) {
  G.__arbaceAsyncHooks = true;
  // node:stream's finished() binds its callback by this (it does not load this module: without it there is no context)
  Object.defineProperty(G, Symbol.for("arbace.bindAsyncContext"), { value: wrap, configurable: true });
  for (const name of ["setTimeout", "setInterval", "setImmediate", "queueMicrotask"]) {
    const orig = G[name];
    if (typeof orig !== "function") continue;
    const w = function (this: any, fn: any, ...rest: any[]) {
      return orig.call(this, wrap(fn), ...rest);
    };
    Object.defineProperty(w, "name", { value: name });
    for (const k of Object.keys(orig)) (w as any)[k] = orig[k];
    G[name] = w;
  }
  const P = G.process;
  if (P && typeof P.nextTick === "function") {
    const nt = P.nextTick;
    P.nextTick = function (fn: any, ...args: any[]) {
      return nt.call(this, wrap(fn), ...args);
    };
  }
  const then = Promise.prototype.then;
  Object.defineProperty(Promise.prototype, "then", {
    value: function (this: any, a: any, b: any) {
      return then.call(this, wrap(a), wrap(b));
    },
    writable: true,
    configurable: true,
  });
}

export class AsyncLocalStorage {
  #enabled = true;
  static bind(fn: any): any {
    validateFunction(fn, "fn");
    const frame = current;
    return function (this: any, ...args: any[]) {
      return within(frame, () => fn.apply(this, args));
    };
  }
  static snapshot(): any {
    const frame = current;
    return (fn: any, ...args: any[]) => within(frame, () => fn(...args));
  }
  getStore(): any {
    return this.#enabled ? current.get(this) : undefined;
  }
  run(store: any, fn: any, ...args: any[]): any {
    this.#enabled = true;
    const frame = new Map(current);
    frame.set(this, store);
    return within(frame, () => fn(...args));
  }
  exit(fn: any, ...args: any[]): any {
    const frame = new Map(current);
    frame.delete(this);
    return within(frame, () => fn(...args));
  }
  enterWith(store: any): void {
    this.#enabled = true;
    const frame = new Map(current);
    frame.set(this, store);
    current = frame;
  }
  disable(): void {
    this.#enabled = false;
    if (current.has(this)) {
      const frame = new Map(current);
      frame.delete(this);
      current = frame;
    }
  }
  get name(): string {
    return "";
  }
}

export class AsyncResource {
  #frame: Frame;
  #id: number;
  #trigger: number;
  type: string;
  constructor(type: string, opts?: any) {
    if (typeof type !== "string") throw new TypeError('The "type" argument must be of type string');
    this.type = type;
    this.#frame = current;
    this.#id = nextId++;
    this.#trigger = typeof opts === "number" ? opts : opts?.triggerAsyncId ?? 0;
  }
  runInAsyncScope(fn: any, thisArg?: any, ...args: any[]): any {
    return within(this.#frame, () => fn.apply(thisArg, args));
  }
  bind(fn: any, thisArg?: any): any {
    validateFunction(fn, "fn");
    const self = this;
    const b = function (this: any, ...args: any[]) {
      return self.runInAsyncScope(fn, thisArg === undefined ? this : thisArg, ...args);
    };
    Object.defineProperty(b, "length", { value: fn.length });
    (b as any).asyncResource = this;
    return b;
  }
  static bind(fn: any, type?: string, thisArg?: any): any {
    return new AsyncResource(type || fn.name || "bound-anonymous-fn").bind(fn, thisArg);
  }
  emitDestroy(): this {
    return this;
  }
  asyncId(): number {
    return this.#id;
  }
  triggerAsyncId(): number {
    return this.#trigger;
  }
}

export function createHook(_callbacks: any): any {
  const hook = { enable: () => hook, disable: () => hook };
  return hook;
}
export function executionAsyncId(): number {
  return 1;
}
export function triggerAsyncId(): number {
  return 0;
}
export function executionAsyncResource(): any {
  return {};
}
export const asyncWrapProviders = Object.freeze({ NONE: 0 });

const exportsObj: any = {
  AsyncLocalStorage, AsyncResource, createHook, executionAsyncId, triggerAsyncId, executionAsyncResource, asyncWrapProviders,
};
export default exportsObj;
