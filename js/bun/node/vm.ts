// node:vm (doc/js/SPEC.md §17.2's JS10.13) as Node's documentation states it (vm.md): createContext and isContext,
// runInContext, runInNewContext and runInThisContext, the Script class (its three runs, createCachedData, cachedDataRejected),
// compileFunction, measureMemory refused, constants. A context is a realm of its own (arbace:native/vm: fresh intrinsics,
// so a context's Array is not the caller's); the contextified object's own properties are copied onto the realm's global
// before each run and the globals the run defines or changes back onto the object after it (Node keeps them one object: an
// approximation, recorded). The timeout, breakOnSigint and microtaskMode options are accepted and not enforced. Arbace's
// own, from the documentation.
import vmn from "arbace:native/vm";
import { argType, nodeError, validateString } from "arbace:layer/internal/errors";

const kRealm = Symbol("arbace.vm.realm");
const realms = new WeakMap<object, { global: any; base: Set<PropertyKey> }>();

export const constants = Object.freeze({
  USE_MAIN_CONTEXT_DEFAULT_LOADER: Symbol("vm_dynamic_import_main_context_default"),
  DONT_CONTEXTIFY: Symbol("vm_context_no_contextify"),
});

function validateContext(ctx: any): any {
  if (ctx === null || (typeof ctx !== "object" && typeof ctx !== "function")) throw argType("contextifiedObject", "of type object", ctx);
  const r = realms.get(ctx);
  if (!r) throw argType("contextifiedObject", "an vm.Context", ctx);
  return r;
}

export function createContext(ctx: any = {}, _options?: any): any {
  if (ctx === constants.DONT_CONTEXTIFY) ctx = {};
  if (ctx === null || (typeof ctx !== "object" && typeof ctx !== "function")) throw argType("contextObject", "of type object", ctx);
  if (realms.has(ctx)) return ctx;
  const global = vmn.newContext();
  realms.set(ctx, { global, base: new Set(Reflect.ownKeys(global)) });
  return ctx;
}

export function isContext(ctx: any): boolean {
  if (ctx === null || (typeof ctx !== "object" && typeof ctx !== "function")) throw argType("object", "of type object", ctx);
  return realms.has(ctx);
}

function copyIn(ctx: any, r: any): void {
  for (const k of Reflect.ownKeys(ctx)) {
    const d = Object.getOwnPropertyDescriptor(ctx, k)!;
    try {
      Object.defineProperty(r.global, k, Object.assign({}, d, { configurable: true }));
    } catch {}
  }
}

function copyOut(ctx: any, r: any): void {
  for (const k of Reflect.ownKeys(r.global)) {
    if (r.base.has(k) && !Object.prototype.hasOwnProperty.call(ctx, k)) continue;
    const d = Object.getOwnPropertyDescriptor(r.global, k)!;
    const cur = Object.getOwnPropertyDescriptor(ctx, k);
    if (cur && "value" in cur && "value" in d && Object.is(cur.value, d.value)) continue;
    try {
      if (cur && !cur.configurable) {
        if (cur.writable && "value" in d) ctx[k] = d.value;
        continue;
      }
      Object.defineProperty(ctx, k, { value: d.value, writable: true, enumerable: true, configurable: true, ...(d.get || d.set ? { get: d.get, set: d.set, value: undefined, writable: undefined } : {}) });
    } catch {}
  }
}

function filenameOf(options: any): string {
  if (typeof options === "string") return options;
  if (options && typeof options === "object" && options.filename !== undefined) {
    validateString(options.filename, "options.filename");
    return options.filename;
  }
  return "evalmachine.<anonymous>";
}

function runIn(ctx: any, code: string, filename: string): any {
  if (ctx === undefined) return vmn.run(undefined, code, filename);
  const r = validateContext(ctx);
  copyIn(ctx, r);
  try {
    return vmn.run(r.global, code, filename);
  } finally {
    copyOut(ctx, r);
  }
}

export class Script {
  #code: string;
  #filename: string;
  cachedDataRejected: boolean | undefined;
  sourceMapURL: string | undefined;
  constructor(code: any, options?: any) {
    code = String(code);
    if (options !== undefined && options !== null && typeof options !== "object" && typeof options !== "string") {
      throw argType("options", "of type object", options);
    }
    this.#filename = filenameOf(options);
    this.#code = code;
    // a syntax error is the constructor's, as Node's compile is
    vmn.check(code, this.#filename);
    if (options && typeof options === "object" && options.cachedData !== undefined) this.cachedDataRejected = false;
    const m = /\/\/[#@] sourceMappingURL=(\S+)\s*$/.exec(code);
    this.sourceMapURL = m ? m[1] : undefined;
  }
  runInThisContext(_options?: any): any {
    return vmn.run(undefined, this.#code, this.#filename);
  }
  runInContext(ctx: any, _options?: any): any {
    return runIn(ctx, this.#code, this.#filename);
  }
  runInNewContext(ctx?: any, _options?: any): any {
    return runIn(createContext(ctx ?? {}), this.#code, this.#filename);
  }
  createCachedData(): any {
    const B = (globalThis as any).Buffer;
    return B ? B.alloc(0) : new Uint8Array(0);
  }
}

export function runInContext(code: any, ctx: any, options?: any): any {
  validateString(code, "code");
  return runIn(ctx, code, filenameOf(options));
}

export function runInNewContext(code: any, ctx?: any, options?: any): any {
  validateString(code, "code");
  return runIn(createContext(ctx ?? {}), code, filenameOf(options));
}

export function runInThisContext(code: any, options?: any): any {
  validateString(code, "code");
  return vmn.run(undefined, code, filenameOf(options));
}

export function compileFunction(code: any, params: any = [], options: any = {}): any {
  validateString(code, "code");
  if (!Array.isArray(params)) throw argType("params", "an instance of Array", params);
  for (const p of params) validateString(p, "params");
  const ctx = options?.parsingContext;
  const src = "(function (" + params.join(", ") + ") {\n" + code + "\n})";
  const fn = ctx !== undefined ? runIn(ctx, src, filenameOf(options)) : vmn.run(undefined, src, filenameOf(options));
  return fn;
}

export function measureMemory(): any {
  return Promise.reject(nodeError(Error, "ERR_METHOD_NOT_IMPLEMENTED", "The vm.measureMemory method is not implemented (Arbace's Bun layer)"));
}

class Module {
  constructor() {
    throw nodeError(Error, "ERR_METHOD_NOT_IMPLEMENTED", "vm.Module is not implemented (Arbace's Bun layer: no --experimental-vm-modules)");
  }
}
export const SourceTextModule = Module;
export const SyntheticModule = Module;

void kRealm;

const exportsObj: any = {
  Script, createContext, isContext, runInContext, runInNewContext, runInThisContext, compileFunction, measureMemory,
  constants, SourceTextModule, SyntheticModule,
};
export default exportsObj;
