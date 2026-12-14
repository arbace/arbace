// HTML's structured clone, for the classes that need one (tee's cloneForBranch2, BroadcastChannel's messages): the
// serializable values (primitives, Boolean, Number, BigInt and String objects, Date, RegExp, ArrayBuffer and the views,
// Map, Set, Error, arrays and plain objects, Blob and File), cycles kept; anything else a DataCloneError. (The global
// structuredClone is the process's, JS10.3's.)
function structuredCloneInternal(v: any, memory: Map<any, any> = new Map()): any {
  if (!isObject(v)) {
    if (typeof v === "symbol") throw domException(String(v) + " could not be cloned.", "DataCloneError");
    return v;
  }
  if (memory.has(v)) return memory.get(v);
  if (typeof v === "function") throw domException((v.name ? "function " + v.name : "function") + " could not be cloned.", "DataCloneError");
  const tag = Object.prototype.toString.call(v);
  let out: any;
  if (isArrayBuffer(v)) {
    out = $apply($abSlice, v, []);
    memory.set(v, out);
    return out;
  }
  if ($isView(v)) {
    const b = structuredCloneInternal(viewBuffer(v), memory);
    out = isDataView(v) ? new DataView(b, viewByteOffset(v), viewByteLength(v)) : new (v.constructor as any)(b, viewByteOffset(v), $apply($taLength, v, []));
    memory.set(v, out);
    return out;
  }
  switch (tag) {
    case "[object Boolean]": out = Object(Boolean.prototype.valueOf.call(v)); break;
    case "[object Number]": out = Object(Number.prototype.valueOf.call(v)); break;
    case "[object BigInt]": out = Object(BigInt.prototype.valueOf.call(v)); break;
    case "[object String]": out = Object(String.prototype.valueOf.call(v)); break;
    case "[object Date]": out = new Date(Date.prototype.getTime.call(v)); break;
    case "[object RegExp]": out = new RegExp(v.source, v.flags); break;
    case "[object Error]": {
      const name = v.name;
      const C = ({ EvalError, RangeError, ReferenceError, SyntaxError, TypeError, URIError } as any)[name] || Error;
      out = new C(v.message);
      memory.set(v, out);
      if ("cause" in v) out.cause = structuredCloneInternal(v.cause, memory);
      if (typeof v.stack === "string") $defineProperty(out, "stack", { value: v.stack, writable: true, configurable: true });
      return out;
    }
    case "[object Map]":
      out = new Map();
      memory.set(v, out);
      for (const [k, x] of Map.prototype.entries.call(v)) out.set(structuredCloneInternal(k, memory), structuredCloneInternal(x, memory));
      return out;
    case "[object Set]":
      out = new Set();
      memory.set(v, out);
      for (const x of Set.prototype.values.call(v)) out.add(structuredCloneInternal(x, memory));
      return out;
    case "[object Array]":
      out = new Array(v.length);
      memory.set(v, out);
      for (const k of Object.keys(v)) out[k] = structuredCloneInternal(v[k], memory);
      return out;
    case "[object Object]":
      if (typeof Blob === "function" && v instanceof (Blob as any)) {
        out = cloneBlob(v);
        break;
      }
      if (Object.getPrototypeOf(v) !== Object.prototype && Object.getPrototypeOf(v) !== null && !isPlainish(v)) {
        throw domException(tag + " could not be cloned.", "DataCloneError");
      }
      out = {};
      memory.set(v, out);
      for (const k of Object.keys(v)) out[k] = structuredCloneInternal(v[k], memory);
      return out;
    default:
      if (typeof Blob === "function" && v instanceof (Blob as any)) {
        out = cloneBlob(v);
        break;
      }
      throw domException(tag + " could not be cloned.", "DataCloneError");
  }
  memory.set(v, out);
  return out;
}

// isPlainish: an object of a user's class is serialized as a plain object (its own enumerable properties), as HTML does
function isPlainish(v: any): boolean {
  return !exportedInstance(v);
}

function exportedInstance(v: any): boolean {
  for (const k of Object.keys(exportsObject)) {
    const C = exportsObject[k];
    if (typeof C === "function" && C.prototype && v instanceof C) return true;
  }
  return false;
}
