// @ts-nocheck
// bun:test, Arbace's own (doc/js/SPEC.md §17.2's JS10.2, §17.4): the test runner of Bun's API as the Bun host
// (go/arbace/js/bun) serves it, embedded into the Bun driver at its build. Written from Bun's documentation at bun-v1.4.5
// (docs/test/writing-tests.mdx, lifecycle.mdx, mocks.mdx, snapshots.mdx, runtime-behavior.mdx), the API's declarations
// (packages/bun-types/test.d.ts: names and signatures only) and Jest's documented behaviour where Bun's docs defer to it
// (pretty-format's snapshot layout, the equality of toEqual and toStrictEqual, the asymmetric matchers, the each names). The
// file is Arbace's own but for the line and character diff and toEqual's failure printer (the section "text diff"), which is
// ported from Bun (MIT) with diff-match-patch's cleanup passes (Apache License 2.0), as that section's comment says; no other
// code of Bun, Jest, Vitest or any other runner.
//
// The host gives one object, import.meta.values[0]: report(line) writes a line of the report, readFile(path) a guest file's
// text (undefined when it cannot be read), register(api) takes the runner's entry points (beginFile, runFile, uncaught,
// stall), mockModule(spec, from, factory) overrides a module (mock.module: its value), mockWaits() takes the pending factories'
// waits, setExport(ns, name, v) sets a module namespace's export binding, promiseState(p) a promise's state
// ("pending", "fulfilled", "rejected") and promiseResult(p) its value or reason, settle(p) runs the microtasks until p settles
// (waitFor(p) the event loop too: toThrow's wait, JSS96), runTicks() the ticks and jobs there are, setSystemTime(ms) moves Date's clock (undefined: back to the run's clock),
// errorPrint(e) an error as an uncaught one prints, isWasmObject(v) and weakSize(v) what equality cannot see from here.
// The fake timers' clock is the host's (go/arbace/js/bun/fake.go): fakeStart, fakeStop, fakeActive, fakeAdvance, fakeNext,
// fakePending, fakeAll, fakeClear, fakeCount; ownTimeout and ownClear are a timer of the runner's own, never on that clock.
//
// The report: a line a test, `PATH > describe > name<TAB>pass|fail|skip|todo<TAB>REASON`, a repeated name numbered in its
// file's order (` #2`), and a line a file for its load (`PATH > (load)`); tabs, newlines and backslashes in a name or a reason
// written \t, \n and \\. A test passes when its body and hooks complete without an error and its assertion count holds.

const host = import.meta.values[0];

// ---------------------------------------------------------------------------------------------------------------- values

const objToString = Object.prototype.toString;
const tagOf = v => objToString.call(v).slice(8, -1);
const isObj = v => v !== null && (typeof v === "object" || typeof v === "function");
const isPromiseLike = v => isObj(v) && typeof v.then === "function";
const hasOwn = (o, k) => Object.prototype.hasOwnProperty.call(o, k);
const ASYM = Symbol.for("arbace.bun.test.asymmetric");
const isAsym = v => isObj(v) && v[ASYM] === true;

function isError(v) {
  return v instanceof Error || (isObj(v) && tagOf(v) === "Error");
}

function ctorName(v) {
  try {
    const p = Object.getPrototypeOf(v);
    if (p === null) return "Object";
    const c = p.constructor;
    if (typeof c === "function" && typeof c.name === "string" && c.name !== "") return c.name;
  } catch {}
  return "Object";
}

function isPlainObject(v) {
  if (!isObj(v) || typeof v === "function") return false;
  const p = Object.getPrototypeOf(v);
  return p === null || p === Object.prototype;
}

const TYPED = new Set([
  "Int8Array", "Uint8Array", "Uint8ClampedArray", "Int16Array", "Uint16Array", "Int32Array", "Uint32Array",
  "Float16Array", "Float32Array", "Float64Array", "BigInt64Array", "BigUint64Array",
]);
const isTyped = v => isObj(v) && ArrayBuffer.isView(v) && !(v instanceof DataView);

// ------------------------------------------------------------------------------------------- pretty-format (snapshots)

// pf is a value as Jest's pretty-format prints it with the snapshot options (indent 2, no basic prototypes, keys sorted,
// strings quoted and not escaped); min: on one line, as the matchers' messages print a value.
// isFormData: v is a FormData by its brand (FormData.prototype.has as the layer loaded it accepts it), its prototype whatever
const fdHas = typeof FormData === "function" ? FormData.prototype.has : null;
function isFormData(v) {
  if (fdHas === null) return false;
  try {
    fdHas.call(v, "");
    return true;
  } catch {
    return false;
  }
}

// pfMultiline: a nested string as Bun's pretty-format writes it (pretty_format.rs, quote_strings): one holding a line end on
// lines of its own, a line end before its opening quote and after its closing one (a CR LF as LF, a lone CR as LF), at the
// left margin (bun_test.test.ts's and dots.test.ts's inline snapshots: "stderr": then the output from column 0, a "," below)
function pfMultiline(v) {
  if (!/[\r\n]/.test(v)) return '"' + v + '"';
  return '\n"' + v.replace(/\r\n?/g, "\n") + '"\n';
}

function pf(v, min = false) {
  return pfv(v, "", [], min);
}

function pfKey(k) {
  return typeof k === "symbol" ? String(k) : JSON.stringify(k);
}

function pfNum(n) {
  return Object.is(n, -0) ? "-0" : String(n);
}

function pfList(open, close, items, indent, min) {
  if (items.length === 0) return open + close;
  if (min) return open + items.join(", ") + close;
  const inner = indent + "  ";
  for (let i = 0; i < items.length; i++) items[i] = inner + items[i] + ",\n";
  return open + "\n" + items.join("") + indent + close;
}

function pfv(v, indent, stack, min) {
  switch (typeof v) {
    case "undefined": return "undefined";
    case "boolean": return String(v);
    case "number": return pfNum(v);
    case "bigint": return v + "n";
    case "string": return indent !== "" && !min ? pfMultiline(v) : '"' + v + '"';
    case "symbol": return String(v);
  }
  if (v === null) return "null";
  if (isAsym(v)) return v.toAsymmetricMatcher(x => pfv(x, indent, stack, min), min);
  // a snapshot's function as Bun writes it ([Function: name], [Function] without a name: snapshot.test.ts's .snap); a
  // message's as Jest prints it
  if (typeof v === "function") return min ? "[Function " + (v.name || "anonymous") + "]" : v.name ? "[Function: " + v.name + "]" : "[Function]";
  if (stack.includes(v)) return "[Circular]";
  const inner = indent + "  ";
  const sub = x => pfv(x, inner, stack, min);
  const tag = tagOf(v);
  if (isError(v)) return "[" + Error.prototype.toString.call(v) + "]";
  if (tag === "RegExp") return String(v);
  if (tag === "Date") return isNaN(v.getTime()) ? "Date { NaN }" : v.toISOString();
  if (tag === "Symbol" || tag === "BigInt") {
    return "[" + tag + ": " + pfv(v.valueOf(), indent, stack, min) + "]";
  }
  if (tag === "WeakMap" || tag === "WeakSet" || tag === "WeakRef") return tag + " {}";
  if (tag === "Promise") return "Promise {}";
  // a snapshot's object with a toJSON method holds toJSON's value (pretty-format's callToJSON: a Buffer as {data, type})
  if (!min && typeof v.toJSON === "function") {
    stack.push(v);
    try {
      return pfv(v.toJSON(), indent, stack, min);
    } finally {
      stack.pop();
    }
  }
  stack.push(v);
  try {
    const pre = (name, basic) => (basic ? "" : name + " ");
    if (Array.isArray(v)) {
      const items = [];
      for (let i = 0; i < v.length; i++) items.push(typeof v[i] === "number" ? pfNum(v[i]) : sub(v[i]));
      const name = ctorName(v);
      return pre(name, name === "Array") + pfList("[", "]", items, indent, min);
    }
    if (isTyped(v)) {
      const items = [];
      for (let i = 0; i < v.length; i++) items.push(typeof v[i] === "number" ? pfNum(v[i]) : sub(v[i]));
      return tag + " " + pfList("[", "]", items, indent, min);
    }
    if (tag === "ArrayBuffer" || tag === "SharedArrayBuffer") {
      return tag + " " + pfList("[", "]", Array.from(new Uint8Array(v), sub), indent, min);
    }
    if (tag === "DataView") {
      return "DataView " + pfList("[", "]", Array.from(new Uint8Array(v.buffer, v.byteOffset, v.byteLength), sub), indent, min);
    }
    if (tag === "Map") {
      const items = [];
      for (const [k, x] of v) items.push(sub(k) + " => " + sub(x));
      return "Map " + pfList("{", "}", items, indent, min);
    }
    if (tag === "Set") {
      const items = [];
      for (const x of v) items.push(sub(x));
      return "Set " + pfList("{", "}", items, indent, min);
    }
    if (tag === "Arguments") {
      const items = [];
      for (let i = 0; i < v.length; i++) items.push(sub(v[i]));
      return "Arguments " + pfList("[", "]", items, indent, min);
    }
    // a FormData whose toJSON is no function (shadowed, or its prototype gone): an object of its own properties, as Bun's
    // pretty-format prints the DOM object (expect-formdata-tojson-crash.test.ts); with one, its entries
    if (isFormData(v)) {
      const tj = v.toJSON;
      if (typeof tj === "function") return "FormData (entries) " + pfv(tj.call(v), indent, stack, min);
      const items = Object.getOwnPropertyNames(v).sort().map(k => pfKey(k) + ": " + sub(v[k]));
      return "FormData " + pfList("{", "}", items, indent, min);
    }
    const keys = Object.keys(v).sort();
    const syms = Object.getOwnPropertySymbols(v).filter(s => Object.getOwnPropertyDescriptor(v, s).enumerable);
    const items = [];
    for (const k of keys) items.push(pfKey(k) + ": " + sub(v[k]));
    for (const s of syms) items.push(pfKey(s) + ": " + sub(v[s]));
    const name = ctorName(v);
    return pre(name, name === "Object" && (isPlainObject(v) || Object.getPrototypeOf(v) === null)) +
      pfList("{", "}", items, indent, min);
  } finally {
    stack.pop();
  }
}

// ------------------------------------------------------------------------------------------- inspect (names, %o, %p)

// inspect is a value as Bun's console prints it on one line (the each names' %o and %p, as the docs show them).
function inspect(v, depth = 0, top = true, seen = []) {
  switch (typeof v) {
    case "string": return top ? v : "'" + v.replace(/\\/g, "\\\\").replace(/'/g, "\\'").replace(/\n/g, "\\n") + "'";
    case "number": return pfNum(v);
    case "bigint": return v + "n";
    case "undefined": return "undefined";
    case "boolean": return String(v);
    case "symbol": return String(v);
    case "function": return v.name ? "[Function: " + v.name + "]" : "[Function]";
  }
  if (v === null) return "null";
  if (seen.includes(v)) return "[Circular]";
  if (isError(v)) return Error.prototype.toString.call(v);
  const tag = tagOf(v);
  if (tag === "RegExp") return String(v);
  if (tag === "Date") return isNaN(v.getTime()) ? "Invalid Date" : v.toISOString();
  if (depth > 2) return Array.isArray(v) ? "[Array]" : "[Object]";
  seen = seen.concat([v]);
  if (Array.isArray(v)) {
    if (v.length === 0) return "[]";
    return "[ " + Array.from(v, x => inspect(x, depth + 1, false, seen)).join(", ") + " ]";
  }
  if (tag === "Map") {
    return "Map(" + v.size + ") { " + Array.from(v, ([k, x]) => inspect(k, depth + 1, false, seen) + " => " +
      inspect(x, depth + 1, false, seen)).join(", ") + " }";
  }
  if (tag === "Set") return "Set(" + v.size + ") { " + Array.from(v, x => inspect(x, depth + 1, false, seen)).join(", ") + " }";
  const keys = Object.keys(v);
  const name = ctorName(v);
  const pre = name === "Object" ? "" : name + " ";
  if (keys.length === 0) return pre + "{}";
  return pre + "{ " + keys.map(k => (/^[A-Za-z_$][\w$]*$/.test(k) ? k : "'" + k + "'") + ": " +
    inspect(v[k], depth + 1, false, seen)).join(", ") + " }";
}

// --------------------------------------------------------------------------------------------------------- equality

// equals is Bun's deepEquals as toEqual (strict false) and toStrictEqual (strict true) use it, after Jest's documented
// rules: the asymmetric matchers on either side, Object.is for primitives, dates by time, regular expressions by source and
// flags, errors by name and message, arrays by their indices (toEqual: a hole equals undefined), maps and sets by their
// entries in any order, typed arrays and buffers by their elements, other objects by their own enumerable keys (toEqual: a
// key whose value is undefined equals a missing one; toStrictEqual: the prototypes too). A URL is compared by its href, a
// URLSearchParams and a Headers by their entries too, a boxed string by its class and text, a detached ArrayBuffer equals none but
// itself, a pair already being compared only itself (the same circularity on both sides).
const BRANDED = new Set(["Array", "Boolean", "Number", "String", "Symbol", "BigInt", "Date", "RegExp", "Error", "Map", "Set", "ArrayBuffer",
  "SharedArrayBuffer", "DataView", "Function", "URL", "URLSearchParams", "Headers"]);
function equals(a, b, strict = false, testers = customTesters, aStack = [], bStack = []) {
  // two primitives, the values most comparisons end in: no matcher, no tag
  if (testers.length === 0 && !isObj(a) && !isObj(b)) return Object.is(a, b);
  if (isAsym(a) && !isAsym(b)) return a.asymmetricMatch(b);
  if (isAsym(b) && !isAsym(a)) return b.asymmetricMatch(a);
  for (let i = 0; i < testers.length; i++) {
    const r = testers[i].call(testerContext, a, b, testers);
    if (r !== undefined) return !!r;
  }
  if (Object.is(a, b)) return true;
  if (!isObj(a) || !isObj(b)) return false;
  if (typeof a === "function" || typeof b === "function") return false;
  // toEqual compares an object of no kind of its own (a module namespace object, a class with a toStringTag) as an ordinary
  // object, by its own enumerable keys, as Bun does (an empty module equals {}); toStrictEqual keeps the tag and the prototype apart
  let ta = tagOf(a), tb = tagOf(b);
  if (!strict && !BRANDED.has(ta) && !isTyped(a)) ta = "Object";
  if (!strict && !BRANDED.has(tb) && !isTyped(b)) tb = "Object";
  if (ta !== tb) return false;
  if (strict && Object.getPrototypeOf(a) !== Object.getPrototypeOf(b) && !bufferAndBytes(a, b)) return false;
  switch (ta) {
    case "Number": case "Boolean": case "BigInt": case "Symbol":
      if (!Object.is(a.valueOf(), b.valueOf())) return false;
      break;
    case "String":
      if (ctorName(a) !== ctorName(b) || String(a) !== String(b)) return false;
      if (!strict) return true;
      break;
    case "Date":
      return Object.is(a.getTime(), b.getTime());
    case "RegExp":
      return a.source === b.source && a.flags === b.flags;
  }
  if ((ta === "Error" || a instanceof Error) && (tb === "Error" || b instanceof Error)) {
    if (a.name !== b.name || a.message !== b.message) return false;
    if (strict && ("cause" in a) !== ("cause" in b)) return false;
    if (!equals(a.cause, b.cause, strict, testers, aStack, bStack)) return false;
  }
  let i = aStack.length;
  while (i--) {
    if (aStack[i] === a) return bStack[i] === b;
    if (bStack[i] === b) return false;
  }
  aStack.push(a);
  bStack.push(b);
  try {
    return equalsObjects(a, b, ta, strict, testers, aStack, bStack);
  } finally {
    aStack.pop();
    bStack.pop();
  }
}

// bufferAndBytes: a Buffer and a Uint8Array, whose prototypes alone differ (in Bun both are JSUint8Array, and toStrictEqual
// takes them as one type: zstd.test.ts's Buffer against a Uint8Array); any other two typed arrays still differ by type
// bytesEqual: whether two ArrayBuffers, SharedArrayBuffers, DataViews or typed arrays of one kind hold the same bytes, compared by
// the host (host.bytesEqual) over the ranges the intrinsic getters give (taken when bun:test loads: a test that redefines
// byteOffset on a prototype does not move them); undefined when the host cannot (a detached buffer), for the element loop
const getterOf = (o, k) => Object.getOwnPropertyDescriptor(o, k).get;
const taOffset = getterOf(Object.getPrototypeOf(Uint8Array.prototype), "byteOffset");
const taBytes = getterOf(Object.getPrototypeOf(Uint8Array.prototype), "byteLength");
const dvOffset = getterOf(DataView.prototype, "byteOffset");
const dvBytes = getterOf(DataView.prototype, "byteLength");
const abBytes = getterOf(ArrayBuffer.prototype, "byteLength");
const sabBytes = typeof SharedArrayBuffer === "function" ? getterOf(SharedArrayBuffer.prototype, "byteLength") : null;
const isFloatTag = tag => tag === "Float16Array" || tag === "Float32Array" || tag === "Float64Array";
function byteRange(v, tag) {
  if (tag === "ArrayBuffer") return [v, 0, abBytes.call(v)];
  if (tag === "SharedArrayBuffer") return [v, 0, sabBytes.call(v)];
  if (tag === "DataView") return [v, dvOffset.call(v), dvBytes.call(v)];
  return [v, taOffset.call(v), taBytes.call(v)];
}
function bytesEqual(a, b, tag) {
  let x, y;
  try {
    x = byteRange(a, tag);
    y = byteRange(b, tag);
  } catch {
    return undefined;
  }
  if (x[2] !== y[2]) return false;
  return host.bytesEqual(x[0], x[1], x[2], y[0], y[1], y[2]);
}

function bufferAndBytes(a, b) {
  const B = globalThis.Buffer;
  if (typeof B !== "function" || !(a instanceof Uint8Array) || !(b instanceof Uint8Array)) return false;
  const ok = p => p === Uint8Array.prototype || p === B.prototype;
  return ok(Object.getPrototypeOf(a)) && ok(Object.getPrototypeOf(b));
}

function equalsObjects(a, b, tag, strict, testers, aStack, bStack) {
  const eq = (x, y) => equals(x, y, strict, testers, aStack, bStack);
  if (Array.isArray(a)) {
    if (!Array.isArray(b) || (strict && a.length !== b.length)) return false;
    const plain = testers.length === 0, n = Math.max(a.length, b.length);
    for (let i = 0; i < n; i++) {
      if (strict && (i in a) !== (i in b)) return false;
      const x = a[i], y = b[i];
      if (plain && typeof x === "string" && typeof y === "string") {
        if (x !== y) return false;
      } else if (!eq(x, y)) {
        // an element that is an accessor counts as a hole, not by what its getter gives
        const gx = isAccessor(a, i), gy = isAccessor(b, i);
        if (!gx && !gy) return false;
        if (!eq(gx ? undefined : x, gy ? undefined : y) || (strict && gx !== gy)) return false;
      }
    }
    // the own enumerable symbol keys (toEqual: the first array's, each in the second), never the string ones
    const sa = enumerableSymbols(a);
    if (strict && sa.length !== enumerableSymbols(b).length) return false;
    for (const k of sa) {
      const v = a[k];
      if (!(k in b) && (strict || v !== undefined)) return false;
      if (!eq(v, b[k])) return false;
    }
    return true;
  }
  if (isTyped(a)) {
    if (a.length !== b.length) return false;
    // toEqual compares floats by ==, where a NaN equals none (but two views of the same memory are equal); toStrictEqual and the
    // other arrays by their bytes, at once in the host (+0 and -0 or two NaN payloads apart)
    const float = !strict && isFloatTag(tag);
    if (float && a.buffer === b.buffer && a.byteOffset === b.byteOffset) return true;
    const same = float ? undefined : bytesEqual(a, b, tag);
    if (same !== undefined) return same;
    for (let i = 0; i < a.length; i++) if (float ? a[i] !== b[i] : !Object.is(a[i], b[i])) return false;
    return true;
  }
  if (tag === "URL" && a.href !== b.href) return false;
  if (tag === "URLSearchParams" || tag === "Headers") {
    const ea = [...a], eb = [...b];
    if (ea.length !== eb.length) return false;
    for (const [k, v] of ea) if (b.get(k) !== v) return false;
  }
  if (tag === "ArrayBuffer" || tag === "SharedArrayBuffer" || tag === "DataView") {
    if (a.detached || b.detached) return false;
    const same = bytesEqual(a, b, tag);
    if (same !== undefined) return same;
    const x = tag === "DataView" ? new Uint8Array(a.buffer, a.byteOffset, a.byteLength) : new Uint8Array(a);
    const y = tag === "DataView" ? new Uint8Array(b.buffer, b.byteOffset, b.byteLength) : new Uint8Array(b);
    if (x.length !== y.length) return false;
    for (let i = 0; i < x.length; i++) if (x[i] !== y[i]) return false;
    return true;
  }
  if (tag === "Map") {
    if (a.size !== b.size) return false;
    // the entry at the same place is tried first: two maps filled alike take one pass, not one search an entry
    const beside = b.entries();
    for (const [k, v] of a) {
      const at = beside.next().value;
      if (b.has(k)) {
        if (!eq(v, b.get(k))) return false;
        continue;
      }
      if (at && eq(k, at[0]) && eq(v, at[1])) continue;
      let found = false;
      for (const [k2, v2] of b) {
        if (eq(k, k2) && eq(v, v2)) {
          found = true;
          break;
        }
      }
      if (!found) return false;
    }
    return true;
  }
  if (tag === "Set") {
    if (a.size !== b.size) return false;
    const beside = b.values();
    for (const v of a) {
      const at = beside.next();
      if (b.has(v)) continue;
      if (!at.done && eq(v, at.value)) continue;
      let found = false;
      for (const w of b) {
        if (eq(v, w)) {
          found = true;
          break;
        }
      }
      if (!found) return false;
    }
    return true;
  }
  // each property read once (Bun's deepEquals: a getter runs once a comparison, toHaveReturnedWith.test.ts)
  const ea = ownEntries(a, strict), eb = ownEntries(b, strict);
  if (ea.length !== eb.length) return false;
  // the same keys in the same order, as two objects made alike have: value by value
  const plain = testers.length === 0;
  let alike = true;
  for (let i = 0; alike && i < ea.length; i += 2) alike = ea[i] === eb[i];
  if (alike) {
    for (let i = 1; i < ea.length; i += 2) {
      const x = ea[i], y = eb[i];
      if (plain && typeof x === "string" && typeof y === "string" ? x !== y : !eq(x, y)) return false;
    }
    return true;
  }
  const bm = new Map();
  for (let i = 0; i < eb.length; i += 2) bm.set(eb[i], eb[i + 1]);
  for (let i = 0; i < ea.length; i += 2) {
    const k = ea[i], v = ea[i + 1];
    if (bm.has(k)) {
      if (!eq(v, bm.get(k))) return false;
      continue;
    }
    if (!hasOwn(b, k) && !(strict ? false : b[k] === undefined && v === undefined)) return false;
    if (!eq(v, b[k])) return false;
  }
  return true;
}

function isAccessor(o, i) {
  const d = getOwnPropertyDescriptor(o, i);
  return d !== undefined && !("value" in d);
}

function enumerableSymbols(o) {
  return Object.getOwnPropertySymbols(o).filter(k => getOwnPropertyDescriptor(o, k).enumerable);
}

// ownEntries: ownKeys' keys, each followed by its value, read once (toEqual: the keys whose value is undefined left out)
function ownEntries(o, strict) {
  const ks = Object.keys(o), syms = Object.getOwnPropertySymbols(o);
  for (let i = 0; i < syms.length; i++) {
    if (Object.getOwnPropertyDescriptor(o, syms[i]).enumerable) ks.push(syms[i]);
  }
  const out = [];
  for (let i = 0; i < ks.length; i++) {
    const v = o[ks[i]];
    if (strict || v !== undefined) out.push(ks[i], v);
  }
  return out;
}

// ownKeys: the own enumerable string and symbol keys (toEqual: those whose value is undefined left out)
function ownKeys(o, strict) {
  const ks = Object.keys(o);
  for (const s of Object.getOwnPropertySymbols(o)) {
    if (Object.getOwnPropertyDescriptor(o, s).enumerable) ks.push(s);
  }
  return strict ? ks : ks.filter(k => o[k] !== undefined);
}

// subsetEquals: toMatchObject's rule: every own enumerable key of the expected object is in the received one, equal
// recursively by the same rule; arrays element by element; other values as toEqual
function subsetEquals(obj, sub, seen = new WeakMap()) {
  if (isAsym(sub)) return sub.asymmetricMatch(obj);
  if (!isObj(sub) || !isObj(obj)) return equals(obj, sub);
  if (Array.isArray(sub)) {
    if (!Array.isArray(obj) || obj.length !== sub.length || ownKeys(obj, true).length !== ownKeys(sub, true).length) return false;
  }
  const tag = tagOf(sub);
  if (tag === "Date" || tag === "RegExp" || tag === "Map" || tag === "Set" || isTyped(sub) || isError(sub)) {
    return equals(obj, sub);
  }
  if (seen.get(sub) === obj) return true;
  seen.set(sub, obj);
  return ownKeys(sub, true).every(k => k in Object(obj) && subsetEquals(obj[k], sub[k], seen));
}

const customTesters = [];
const testerContext = { equals: (a, b, t) => equals(a, b, false, t || customTesters) };

// ------------------------------------------------------------------------------------------------ asymmetric matchers

// Waiting is thrown by a matcher inside an equality whose promise waits for a timer or I/O (expect.resolvesTo, rejectsTo, an async
// custom matcher): the matcher that compares is run again once it settles, its result a promise meanwhile (runMatcher)
class Waiting {
  constructor(promise) {
    this.promise = promise;
  }
}

// An Asymmetric tests a value (test), what the value's promise resolves or rejects to when promise says so (a promise of the other
// outcome, or no promise, does not pass), its verdict turned by inverse (expect.not)
class Asymmetric {
  constructor(sample, inverse = false, promise = "") {
    this.sample = sample;
    this.inverse = inverse;
    this.promise = promise;
    this[ASYM] = true;
  }
  asymmetricMatch(v) {
    let pass = true;
    if (this.promise) {
      const p = v;
      pass = p instanceof PromiseOf;
      if (pass) {
        runnerThen.call(p, noop, noop);
        const st = host.settle(p);
        if (st === "pending") throw new Waiting(p);
        pass = st === (this.promise === "resolves" ? "fulfilled" : "rejected");
        v = host.promiseResult(p);
      }
    }
    pass = pass && !!this.test(v);
    return this.inverse ? !pass : pass;
  }
  $$typeof() {
    return Symbol.for("jest.asymmetricMatcher");
  }
}

class AnyM extends Asymmetric {
  constructor(c, inverse, promise) {
    if (typeof c !== "function") {
      throw new TypeError("expect.any() expects to be passed a constructor function. Please pass one or use anything() to match any object.");
    }
    super(c, inverse, promise);
  }
  test(v) {
    const c = this.sample;
    if (c === String) return typeof v === "string" || v instanceof String;
    if (c === Number) return typeof v === "number" || v instanceof Number;
    if (c === Boolean) return typeof v === "boolean" || v instanceof Boolean;
    if (c === BigInt) return typeof v === "bigint" || v instanceof BigInt;
    if (c === Symbol) return typeof v === "symbol" || v instanceof Symbol;
    if (c === Function) return typeof v === "function" || v instanceof Function;
    if (c === Array) return Array.isArray(v);
    if (c === Object) return typeof v === "object";
    return v instanceof c;
  }
  toAsymmetricMatcher() {
    return "Any<" + (this.sample.name || "anonymous") + ">";
  }
}

class AnythingM extends Asymmetric {
  test(v) {
    return v !== null && v !== undefined;
  }
  toAsymmetricMatcher() {
    return "Anything";
  }
}

class ArrayContainingM extends Asymmetric {
  constructor(sample, inverse, promise) {
    if (!Array.isArray(sample)) throw new TypeError("You must provide an array to ArrayContaining, not '" + typeof sample + "'.");
    super(sample, inverse, promise);
  }
  test(v) {
    return Array.isArray(v) && this.sample.every(x => v.some(y => equals(y, x)));
  }
  toAsymmetricMatcher(p) {
    return "Array" + (this.inverse ? "Not" : "") + "Containing " + p(this.sample);
  }
}

class ObjectContainingM extends Asymmetric {
  constructor(sample, inverse, promise) {
    if (!isObj(sample)) throw new TypeError("You must provide an object to ObjectContaining, not '" + typeof sample + "'.");
    super(sample, inverse, promise);
  }
  test(v) {
    return isObj(v) && ownKeys(this.sample, true).every(k => k in v && equals(v[k], this.sample[k]));
  }
  toAsymmetricMatcher(p) {
    return "Object" + (this.inverse ? "Not" : "") + "Containing " + p(this.sample);
  }
}

class StringContainingM extends Asymmetric {
  constructor(sample, inverse, promise) {
    if (typeof sample !== "string" && !(sample instanceof String)) throw new TypeError("Expected is not a string");
    super(String(sample), inverse, promise);
  }
  test(v) {
    return typeof v === "string" && v.includes(this.sample);
  }
  toAsymmetricMatcher() {
    return "String" + (this.inverse ? "Not" : "") + "Containing " + JSON.stringify(this.sample);
  }
}

class StringMatchingM extends Asymmetric {
  constructor(sample, inverse, promise) {
    if (typeof sample !== "string" && !(sample instanceof String) && !(sample instanceof RegExp)) {
      throw new TypeError("Expected is not a String or a RegExp");
    }
    super(sample instanceof RegExp ? sample : new RegExp(String(sample)), inverse, promise);
  }
  test(v) {
    const r = typeof v === "string" && this.sample.test(v);
    this.sample.lastIndex = 0;
    return r;
  }
  toAsymmetricMatcher() {
    return "String" + (this.inverse ? "Not" : "") + "Matching " + String(this.sample);
  }
}

class CloseToM extends Asymmetric {
  constructor(sample, digits = 2, inverse, promise) {
    if (typeof sample !== "number") throw new TypeError("Expected is not a Number");
    if (typeof digits !== "number") throw new TypeError("Precision is not a Number");
    super(sample, inverse, promise);
    this.digits = digits;
  }
  // a value that is not a number is neither close nor, under expect.not, not close
  asymmetricMatch(v) {
    return (this.promise || typeof v === "number") && super.asymmetricMatch(v);
  }
  test(v) {
    if (typeof v !== "number") return this.inverse;
    return v === this.sample || Math.abs(this.sample - v) < Math.pow(10, -this.digits) / 2;
  }
  toAsymmetricMatcher() {
    return "Number" + (this.inverse ? "Not" : "") + "CloseTo " + pfNum(this.sample) + " (" + this.digits + " digit" +
      (this.digits === 1 ? "" : "s") + ")";
  }
}

// a custom matcher of expect.extend used asymmetrically (expect.myMatcher(...))
class CustomM extends Asymmetric {
  constructor(name, fn, args, inverse, promise) {
    super(args, inverse, promise);
    this.name = name;
    this.fn = fn;
  }
  test(v) {
    const name = typeof this.fn.name === "string" ? this.fn.name : this.name;
    const res = customResult(name, this.fn.call(matcherContext(this.inverse, this.promise), v, ...this.sample));
    if (res.pending) throw new Waiting(res.pending);
    return customVerdict(name, res.value).pass;
  }
  toAsymmetricMatcher(p) {
    return this.name + "<" + this.sample.map(x => p(x)).join(", ") + ">";
  }
}

// -------------------------------------------------------------------------------------------------------- messages

class AssertionError extends Error {
  constructor(message) {
    super(message);
    this.name = "AssertionError";
    this.matcherResult = true;
  }
}

// COLORS: Bun's matcher messages are coloured when its standard error colours (Output.enable_ansi_colors_stderr: FORCE_COLOR set
// to something but "", "0" and "false", NO_COLOR not; read once, as Bun reads them at its start): the signature's `expect(` and
// parentheses dim, the received red, the expected parameter green, a "Matcher error" label bold (snapshot.test.ts's "error
// snapshots"). The reporter's lines are the plain text (reasonOf's plain)
const COLORS = (() => {
  // Output.enable_ansi_colors_stderr: FORCE_COLOR forces them unless "0" (or false), beating NO_COLOR; else standard error is no
  // terminal here (output.rs's set_init)
  const env = globalThis.process && globalThis.process.env;
  if (!env) return false;
  const f = env.FORCE_COLOR;
  return f !== undefined && f !== "0" && f !== "false";
})();

const ANSI = /\x1b\[[0-9;]*m/g;
function plain(s) {
  return typeof s === "string" && s.includes("\x1b[") ? s.replace(ANSI, "") : s;
}

function hdr(name, isNot, promise = "", expected = "expected", received = "received") {
  if (COLORS) {
    return "\x1b[2mexpect(\x1b[0m" + (received === "received" ? "\x1b[31mreceived\x1b[0m" : received) + "\x1b[2m).\x1b[0m" +
      (promise ? promise + "\x1b[2m.\x1b[0m" : "") + (isNot ? "not\x1b[2m.\x1b[0m" : "") + name +
      (expected ? "\x1b[2m(\x1b[0m\x1b[32m" + expected + "\x1b[0m\x1b[2m)\x1b[0m" : "\x1b[2m(\x1b[0m\x1b[2m)\x1b[0m");
  }
  return "expect(" + received + ")" + (promise ? "." + promise : "") + (isNot ? ".not" : "") + "." + name + "(" +
    expected + ")";
}

function msg(h, ...lines) {
  if (COLORS) lines = lines.map(l => (l.startsWith("Matcher error:") ? "\x1b[1mMatcher error\x1b[0m:" + l.slice(14) : l));
  return h + "\n\n" + lines.join("\n") + "\n";
}

// ------------------------------------------------------------------------------------------------------- text diff

// The line and character diff and the printer of `toEqual`'s failure message, ported from Bun (bun-v1.4.5, a7733435): the
// Myers' O(ND) middle-snake search of src/text_diff/lib.rs with its cleanup passes, which are
// diff-match-patch's (Copyright 2018 The diff-match-patch Authors, Apache License 2.0), and src/runtime/test_runner/diff/
// printDiff.rs (the hunk headers, the chunking, the colours and the character highlighting). Bun is MIT-licensed (oven-sh/bun,
// LICENSE.md: "Bun itself is MIT-licensed"; the permission notice of the MIT License applies to this port). The unique-line anchor split
// and fast-diff's half-match, which only bound the work of enormous inputs, are left out; a box past the work bound is cut
// greedily as Bun's is. Offsets of the line level are UTF-16 indices of the strings, those of the character level bytes of
// UTF-8 (the lengths Bun's cleanup and its truncation reason about).

const NONE = -1073741824; // i32::MIN / 2

interface Hunk { aLo: number; aHi: number; bLo: number; bHi: number }

// the interpreter runs a loop of a million steps in seconds, so strings are compared by the native slice equality, bisected
function commonPrefix(a, b, ai, ae, bi, be) {
  const n = Math.min(ae - ai, be - bi);
  if (typeof a === "string") {
    if (n <= 0) return 0;
    if (a.substr(ai, n) === b.substr(bi, n)) return n;
    let lo = 0, hi = n; // a.substr(ai, lo) === b.substr(bi, lo), not at hi
    while (hi - lo > 1) {
      const mid = (lo + hi) >> 1;
      if (a.substr(ai, mid) === b.substr(bi, mid)) lo = mid;
      else hi = mid;
    }
    return lo;
  }
  let i = 0;
  if (n > 16384) {
    // a long run of bytes: chunks compared as strings, natively
    while (i + 8192 <= n && String.fromCharCode.apply(null, a.subarray(ai + i, ai + i + 8192)) === String.fromCharCode.apply(null, b.subarray(bi + i, bi + i + 8192))) i += 8192;
  }
  while (i < n && a[ai + i] === b[bi + i]) i++;
  return i;
}

function commonSuffix(a, b, ai, ae, bi, be) {
  const n = Math.min(ae - ai, be - bi);
  if (typeof a === "string") {
    if (n <= 0) return 0;
    if (a.substr(ae - n, n) === b.substr(be - n, n)) return n;
    let lo = 0, hi = n;
    while (hi - lo > 1) {
      const mid = (lo + hi) >> 1;
      if (a.substr(ae - mid, mid) === b.substr(be - mid, mid)) lo = mid;
      else hi = mid;
    }
    return lo;
  }
  let i = 0;
  if (n > 16384) {
    while (i + 8192 <= n && String.fromCharCode.apply(null, a.subarray(ae - i - 8192, ae - i)) === String.fromCharCode.apply(null, b.subarray(be - i - 8192, be - i))) i += 8192;
  }
  while (i < n && a[ae - 1 - i] === b[be - 1 - i]) i++;
  return i;
}

const LINES_POLICY = { probe: 512, exhaustiveMax: 4096, exhaustivePerElem: 2048, exhaustiveQuota: 60000000, work: 24000000 };
const CHARS_POLICY = { probe: 256, exhaustiveMax: 2048, exhaustivePerElem: 1024, exhaustiveQuota: 40000000, work: 4000000 };
const MIN_PROBE = 64;

function isqrt(n) {
  return Math.floor(Math.sqrt(n));
}

function diagRange(d, n, m) {
  let lo = -d;
  if (lo < -m) lo = -m + ((d - m) & 1);
  let hi = d;
  if (hi > n) hi = n - ((d - n) & 1);
  return [lo, hi];
}

// Myers: marks every element of a[0..) and b[0..) that is not on a longest common subsequence as changed
class Myers {
  a; b; policy; workLeft; vf = new Int32Array(0); vb = new Int32Array(0);
  constructor(a, b, policy, work) {
    this.a = a;
    this.b = b;
    this.policy = policy;
    this.workLeft = work;
  }

  run(aLo, aHi, bLo, bHi, changedA, changedB) {
    const a = this.a, b = this.b;
    const stack = [[aLo, aHi, bLo, bHi, this.policy.probe, true]];
    while (stack.length) {
      let [alo, ahi, blo, bhi, probe, exhaustive] = stack.pop();
      const p = commonPrefix(a, b, alo, ahi, blo, bhi);
      alo += p;
      blo += p;
      const s = commonSuffix(a, b, alo, ahi, blo, bhi);
      ahi -= s;
      bhi -= s;
      if (alo === ahi) {
        changedB.fill(1, blo, bhi);
        continue;
      }
      if (blo === bhi) {
        changedA.fill(1, alo, ahi);
        continue;
      }
      if (ahi - alo === 1) {
        const x = a[alo];
        changedB.fill(1, blo, bhi);
        let j = -1;
        for (let t = blo; t < bhi; t++) if (b[t] === x) { j = t; break; }
        if (j >= 0) changedB[j] = 0;
        else changedA[alo] = 1;
        continue;
      }
      if (bhi - blo === 1) {
        const y = b[blo];
        changedA.fill(1, alo, ahi);
        let i = -1;
        for (let t = alo; t < ahi; t++) if (a[t] === y) { i = t; break; }
        if (i >= 0) changedA[i] = 0;
        else changedB[blo] = 1;
        continue;
      }
      if (this.workLeft <= 0) {
        changedA.fill(1, alo, ahi);
        changedB.fill(1, blo, bhi);
        continue;
      }
      let r = this.tryExact(alo, ahi, blo, bhi, probe, probe, exhaustive, stack);
      if (r === null) continue;
      let [f, rv] = r;
      if (exhaustive) {
        const n = ahi - alo + (bhi - blo);
        const pol = this.policy;
        const depth = Math.min(Math.min(pol.exhaustiveMax, isqrt(n * pol.exhaustivePerElem)), Math.floor(pol.exhaustiveQuota / Math.max(n, 1)), isqrt(Math.floor(Math.max(this.workLeft, 0) / 2)));
        if (depth > probe) {
          r = this.tryExact(alo, ahi, blo, bhi, depth, probe, true, stack);
          if (r === null) continue;
          [f, rv] = r;
        }
      }
      const inside = pt => !(pt[0] === alo && pt[1] === blo) && !(pt[0] === ahi && pt[1] === bhi);
      const cuts = [[alo, blo]];
      if (inside(f)) cuts.push(f);
      if (inside(rv) && (cuts.length === 1 || (f[0] <= rv[0] && f[1] <= rv[1] && !(f[0] === rv[0] && f[1] === rv[1])))) cuts.push(rv);
      if (cuts.length === 1) {
        changedA.fill(1, alo, ahi);
        changedB.fill(1, blo, bhi);
        continue;
      }
      cuts.push([ahi, bhi]);
      const pr = Math.max(Math.floor(probe / 2), MIN_PROBE);
      for (let c = 0; c + 1 < cuts.length; c++) stack.push([cuts[c][0], cuts[c + 1][0], cuts[c][1], cuts[c + 1][1], pr, false]);
    }
  }

  tryExact(alo, ahi, blo, bhi, depth, probe, exhaustive, stack) {
    const r = this.middle(alo, ahi, blo, bhi, depth);
    if (r.exact) {
      const [x, y] = r.at;
      if (!(x === alo && y === blo) && !(x === ahi && y === bhi)) {
        stack.push([alo, x, blo, y, probe, exhaustive]);
        stack.push([x, ahi, y, bhi, probe, exhaustive]);
        return null;
      }
      return [[alo, blo], [alo, blo]];
    }
    return [r.f, r.r];
  }

  // a bidirectional search for a point on an optimal edit path of the box, giving up after depth steps from each end
  middle(alo, ahi, blo, bhi, depth) {
    const A = this.a, B = this.b;
    const n = ahi - alo, m = bhi - blo;
    const delta = n - m;
    const dmax = Math.floor((n + m + 1) / 2);
    const bmax = Math.min(dmax, depth);
    const off = bmax + 1;
    const size = 2 * bmax + 3;
    if (this.vf.length < size) {
      this.vf = new Int32Array(size);
      this.vb = new Int32Array(size);
    }
    const vf = this.vf, vb = this.vb;
    vf.fill(NONE, 0, size);
    vb.fill(NONE, 0, size);
    vf[off + 1] = 0;
    vb[off + 1] = 0;
    const front = (delta & 1) !== 0;
    // one walk of a phase: rev = on the mirrored sequences; returns the meeting [x, k] of this phase's x and diagonal, or null
    const walk = (v, other, d, rev, check, cd) => {
      let [k, kmax] = diagRange(d, n, m);
      const clo = delta - cd, chi = delta + cd;
      let lim = n < m + k ? n : m + k;
      let i = k + off;
      let lo = v[i - 1];
      while (k <= kmax) {
        const hi = v[i + 1];
        let x = lo + 1 > hi ? lo + 1 : hi;
        if (x > lim) {
          x = lo + 1 < hi ? lo + 1 : hi;
          if (x < 0 || x > lim) x = v[i];
        }
        if (x >= 0) {
          const y = x - k;
          if (x < n && y < m) {
            if (rev) {
              if (A[ahi - 1 - x] === B[bhi - 1 - y]) {
                let t = 1;
                while (x + t < n && y + t < m && A[ahi - 1 - x - t] === B[bhi - 1 - y - t]) t++;
                x += t;
              }
            } else if (A[alo + x] === B[blo + y]) {
              let t = 1;
              while (x + t < n && y + t < m && A[alo + x + t] === B[blo + y + t]) t++;
              x += t;
            }
          }
          v[i] = x;
          if (check && k >= clo && k <= chi) {
            const x2 = other[delta - k + off];
            if (x2 >= 0 && x + x2 >= n) return [x, k];
          }
        }
        lo = hi;
        k += 2;
        i += 2;
        lim = lim + 2 < n ? lim + 2 : n;
      }
      return null;
    };
    let d = 0;
    while (d <= bmax) {
      const fr = walk(vf, vb, d, false, front, d - 1);
      if (fr !== null) {
        this.workLeft -= (d + 1) * (d + 1);
        return { exact: true, at: [alo + fr[0], blo + (fr[0] - fr[1])] };
      }
      const rr = walk(vb, vf, d, true, !front, d);
      if (rr !== null) {
        const k = delta - rr[1];
        const x = vf[k + off];
        this.workLeft -= (d + 1) * (d + 2);
        return { exact: true, at: [alo + x, blo + (x - k)] };
      }
      d++;
    }
    this.workLeft -= (bmax + 1) * (bmax + 2);
    const best = v => {
      let bs = -1, bx = 0, by = 0;
      for (let k = -bmax; k <= bmax; k++) {
        const x = v[k + off];
        if (x >= 0 && x - k <= m && 2 * x - k > bs) {
          bs = 2 * x - k;
          bx = x;
          by = x - k;
        }
      }
      return [bx, by];
    };
    const [fx, fy] = best(vf);
    const [rx, ry] = best(vb);
    return { exact: false, f: [alo + fx, blo + fy], r: [alo + (n - rx), blo + (m - ry)] };
  }
}

function hunksFromChanged(a, b, changedA, changedB, out) {
  const n = changedA.length, m = changedB.length;
  let i = 0, j = 0;
  while (i < n || j < m) {
    if (i < n && j < m && !changedA[i] && !changedB[j]) {
      i++;
      j++;
      continue;
    }
    const aLo = i, bLo = j;
    while (i < n && changedA[i]) i++;
    while (j < m && changedB[j]) j++;
    pushTrimmed(a, b, { aLo, aHi: i, bLo, bHi: j }, out);
  }
}

function pushTrimmed(a, b, h, out) {
  const p = commonPrefix(a, b, h.aLo, h.aHi, h.bLo, h.bHi);
  h.aLo += p;
  h.bLo += p;
  const s = commonSuffix(a, b, h.aLo, h.aHi, h.bLo, h.bHi);
  h.aHi -= s;
  h.bHi -= s;
  if (h.aLo < h.aHi || h.bLo < h.bHi) out.push(h);
}

// whether seq[i..i+len) and seq[j..j+len) are the same
function sameRange(seq, i, j, len) {
  if (typeof seq === "string") return seq.substr(i, len) === seq.substr(j, len);
  for (let t = 0; t < len; t++) if (seq[i + t] !== seq[j + t]) return false;
  return true;
}

// diff-match-patch's diff_cleanupMerge, second half: a pure insertion or deletion that ends with the equality before it (or
// starts with the one after it) is slid over it; wholeLines: only slides that keep the hunk on line boundaries
function slideSingleEdits(hunks, a, b, wholeLines) {
  let changed = false;
  for (let i = 0; i < hunks.length; i++) {
    const h = hunks[i];
    const del = h.aHi - h.aLo, ins = h.bHi - h.bLo;
    if (del > 0 && ins > 0) continue;
    const prevA = i === 0 ? 0 : hunks[i - 1].aHi;
    const nextA = i + 1 === hunks.length ? a.length : hunks[i + 1].aLo;
    const before = h.aLo - prevA, after = nextA - h.aHi;
    if (before === 0 || after === 0) continue;
    const seq = del > 0 ? a : b;
    const lo = del > 0 ? h.aLo : h.bLo, hi = del > 0 ? h.aHi : h.bHi;
    const len = hi - lo;
    const str = typeof seq === "string";
    const boundary = at => !wholeLines || at === lo || at === hi || (str ? seq.charCodeAt(at - 1) : seq[at - 1]) === 10;
    let by;
    if (len >= before && sameRange(seq, lo - before, hi - before, before) && boundary(hi - before)) by = -before;
    else if (len >= after && sameRange(seq, hi, lo, after) && boundary(lo + after)) by = after;
    else continue;
    hunks[i] = { aLo: h.aLo + by, aHi: h.aHi + by, bLo: h.bLo + by, bHi: h.bHi + by };
    changed = true;
  }
  return changed;
}

function cleanupMerge(hunks, a, b) {
  for (;;) {
    let w = 0;
    for (let r = 0; r < hunks.length; r++) {
      const h = { ...hunks[r] };
      if (h.aLo < h.aHi && h.bLo < h.bHi) {
        const p = commonPrefix(a, b, h.aLo, h.aHi, h.bLo, h.bHi);
        h.aLo += p;
        h.bLo += p;
        const s = commonSuffix(a, b, h.aLo, h.aHi, h.bLo, h.bHi);
        h.aHi -= s;
        h.bHi -= s;
        if (h.aLo === h.aHi && h.bLo === h.bHi) continue;
      }
      if (w > 0 && hunks[w - 1].aHi === h.aLo && hunks[w - 1].bHi === h.bLo) {
        hunks[w - 1].aHi = h.aHi;
        hunks[w - 1].bHi = h.bHi;
      } else {
        hunks[w++] = h;
      }
    }
    hunks.length = w;
    if (!slideSingleEdits(hunks, a, b, false)) return;
  }
}

function slideLineHunks(hunks, a, b) {
  while (slideSingleEdits(hunks, a, b, true)) {
    let w = 1;
    for (let r = 1; r < hunks.length; r++) {
      const h = hunks[r];
      if (hunks[w - 1].aHi === h.aLo && hunks[w - 1].bHi === h.bLo) {
        hunks[w - 1].aHi = h.aHi;
        hunks[w - 1].bHi = h.bHi;
      } else {
        hunks[w++] = h;
      }
    }
    hunks.length = w;
  }
}

// Line-level diff of two texts (UTF-16 strings): hunks as indices of a and b on line boundaries
function textDiffLines(as, bs) {
  const a = as, b = bs;
  const p = commonPrefix(a, b, 0, a.length, 0, b.length);
  if (p === a.length && p === b.length) return [];
  const head = p > 0 && a.charCodeAt(p - 1) === 10 ? p : p === 0 ? 0 : as.lastIndexOf("\n", p - 1) + 1;
  const s = commonSuffix(a, b, head, a.length, head, b.length);
  let aEnd = a.length - s, bEnd = b.length - s;
  const aAtStart = aEnd === head || a.charCodeAt(aEnd - 1) === 10;
  const bAtStart = bEnd === head || b.charCodeAt(bEnd - 1) === 10;
  if (!(aAtStart && bAtStart)) {
    const i = as.indexOf("\n", aEnd);
    if (i >= 0) {
      const d = i - aEnd + 1;
      aEnd += d;
      bEnd += d;
    } else {
      aEnd = a.length;
      bEnd = b.length;
    }
  }
  const ma = as.slice(head, aEnd), mb = bs.slice(head, bEnd);
  if (ma.length === 0 || mb.length === 0) {
    const hunks = [{ aLo: head, aHi: aEnd, bLo: head, bHi: bEnd }];
    slideLineHunks(hunks, a, b);
    return hunks;
  }
  const single = m => {
    const i = m.indexOf("\n");
    return i < 0 || i + 1 === m.length;
  };
  if (single(ma) || single(mb)) {
    const hunks = single(ma) ? oneVsLines(ma, mb, head, false) : oneVsLines(mb, ma, head, true);
    slideLineHunks(hunks, a, b);
    return hunks;
  }
  const ids = new Map();
  const tokenize = (text, base) => {
    const parts = text.split("\n");
    const last = parts.pop(); // "" when the text ends with a newline, else its last line
    const nl = last.length > 0 ? 1 : 0;
    const ntok = parts.length + nl;
    const tok = new Int32Array(ntok), offs = new Int32Array(ntok + 1);
    let pos = base;
    offs[0] = pos;
    for (let i = 0; i < parts.length; i++) {
      const line = parts[i];
      let id = ids.get(line);
      if (id === undefined) ids.set(line, (id = ids.size));
      tok[i] = id;
      pos += line.length + 1;
      offs[i + 1] = pos;
    }
    if (nl) {
      const key = "\n" + last; // a line that has no newline, apart from those that have
      let id = ids.get(key);
      if (id === undefined) ids.set(key, (id = ids.size));
      tok[ntok - 1] = id;
      offs[ntok] = pos + last.length;
    }
    return [tok, offs];
  };
  const [ta, offsA] = tokenize(ma, head);
  const [tb, offsB] = tokenize(mb, head);
  const na = ta.length, nb = tb.length;
  const uniq = ids.size;
  const occA = new Uint8Array(uniq), occB = new Uint8Array(uniq);
  for (let i = 0; i < na; i++) occA[ta[i]] = 1;
  for (let j = 0; j < nb; j++) occB[tb[j]] = 1;
  const changedA = new Uint8Array(na), changedB = new Uint8Array(nb);
  // a line that never occurs on the other side cannot be on a common subsequence: marked changed, left out of the search
  let dropA = 0, dropB = 0;
  for (let i = 0; i < na; i++) if (!occB[ta[i]]) { changedA[i] = 1; dropA++; }
  for (let j = 0; j < nb; j++) if (!occA[tb[j]]) { changedB[j] = 1; dropB++; }
  const A = dropA === 0 ? ta : new Int32Array(na - dropA), B = dropB === 0 ? tb : new Int32Array(nb - dropB);
  const mapA = dropA === 0 ? null : new Int32Array(A.length), mapB = dropB === 0 ? null : new Int32Array(B.length);
  if (dropA > 0) for (let i = 0, k = 0; i < na; i++) if (!changedA[i]) { A[k] = ta[i]; mapA[k++] = i; }
  if (dropB > 0) for (let j = 0, k = 0; j < nb; j++) if (!changedB[j]) { B[k] = tb[j]; mapB[k++] = j; }
  if (A.length && B.length) {
    const rca = new Uint8Array(A.length), rcb = new Uint8Array(B.length);
    const myers = new Myers(A, B, LINES_POLICY, LINES_POLICY.work + (A.length + B.length) * 32);
    myers.run(0, A.length, 0, B.length, rca, rcb);
    for (let i = 0; i < rca.length; i++) if (rca[i]) changedA[mapA === null ? i : mapA[i]] = 1;
    for (let j = 0; j < rcb.length; j++) if (rcb[j]) changedB[mapB === null ? j : mapB[j]] = 1;
  } else {
    changedA.fill(1);
    changedB.fill(1);
  }
  const hunks = [];
  hunksFromChanged(ta, tb, changedA, changedB, hunks);
  for (const h of hunks) {
    h.aLo = offsA[h.aLo];
    h.aHi = offsA[h.aHi];
    h.bLo = offsB[h.bLo];
    h.bHi = offsB[h.bHi];
  }
  slideLineHunks(hunks, a, b);
  return hunks;
}

function oneVsLines(one, many, base, swapped) {
  const mk = (oLo, oHi, mLo, mHi) =>
    swapped ? { aLo: base + mLo, aHi: base + mHi, bLo: base + oLo, bHi: base + oHi } : { aLo: base + oLo, aHi: base + oHi, bLo: base + mLo, bHi: base + mHi };
  let start = 0;
  while (start < many.length) {
    let end = many.indexOf("\n", start);
    end = end < 0 ? many.length : end + 1;
    if (many.slice(start, end) === one) {
      const hunks = [];
      if (start > 0) hunks.push(mk(0, 0, 0, start));
      if (end < many.length) hunks.push(mk(one.length, one.length, end, many.length));
      return hunks;
    }
    start = end;
  }
  return [mk(0, one.length, 0, many.length)];
}

// ---- character level (bytes of UTF-8)

function indexOfBytes(hay, needle) {
  const n = needle.length;
  if (n === 0) return 0;
  const last = hay.length - n;
  const first = needle[0];
  for (let i = 0; i <= last; i++) {
    if (hay[i] !== first) continue;
    let j = 1;
    while (j < n && hay[i + j] === needle[j]) j++;
    if (j === n) return i;
  }
  return -1;
}

const isCont = (s, i) => i < s.length && (s[i] & 0xc0) === 0x80;

function semanticScore(one, two) {
  if (one.length === 0 || two.length === 0) return 6;
  const c1 = one[one.length - 1], c2 = two[0];
  const alnum = c => (c >= 48 && c <= 57) || (c >= 65 && c <= 90) || (c >= 97 && c <= 122);
  const ws = c => c === 32 || c === 9 || c === 10 || c === 12 || c === 13;
  const ctl = c => c < 32 || c === 127;
  const na1 = !alnum(c1), na2 = !alnum(c2);
  const ws1 = na1 && ws(c1), ws2 = na2 && ws(c2);
  const lb1 = ws1 && ctl(c1), lb2 = ws2 && ctl(c2);
  const endsWith = (s, ...cs) => s.length >= cs.length && cs.every((c, i) => s[s.length - cs.length + i] === c);
  const startsWith = (s, ...cs) => s.length >= cs.length && cs.every((c, i) => s[i] === c);
  const blank1 = lb1 && (endsWith(one, 10, 10) || endsWith(one, 10, 13, 10));
  const blank2 = lb2 && (startsWith(two, 10, 10) || startsWith(two, 13, 10, 10) || startsWith(two, 10, 13, 10) || startsWith(two, 13, 10, 13, 10));
  if (blank1 || blank2) return 5;
  if (lb1 || lb2) return 4;
  if (na1 && !ws1 && ws2) return 3;
  if (ws1 || ws2) return 2;
  if (na1 || na2) return 1;
  return 0;
}

// the length of the longest suffix of x that is a prefix of y
function commonOverlap(x, y) {
  const n = Math.min(x.length, y.length, 65536);
  if (n === 0) return 0;
  x = x.subarray(x.length - n);
  y = y.subarray(0, n);
  let same = true;
  for (let i = 0; i < n; i++) if (x[i] !== y[i]) { same = false; break; }
  if (same) return n;
  if (n <= 16) {
    for (let k = n - 1; k >= 1; k--) {
      let ok = true;
      for (let t = 0; t < k; t++) if (x[n - k + t] !== y[t]) { ok = false; break; }
      if (ok) return k;
    }
    return 0;
  }
  const fail = new Uint32Array(n);
  let k = 0;
  for (let i = 1; i < n; i++) {
    while (k > 0 && y[i] !== y[k]) k = fail[k - 1];
    if (y[i] === y[k]) k++;
    fail[i] = k;
  }
  k = 0;
  for (let i = 0; i < n; i++) {
    const c = x[i];
    while (k > 0 && c !== y[k]) k = fail[k - 1];
    if (c === y[k]) k++;
    if (k === n) k = fail[k - 1];
  }
  return k;
}

function pushNonEmpty(hunks, h) {
  if (h.aLo < h.aHi || h.bLo < h.bHi) hunks.push(h);
}

function cleanupSemanticLossless(hunks, a, b) {
  let w = 0;
  for (let r = 0; r < hunks.length; r++) {
    let h = hunks[r];
    const prevA = w === 0 ? 0 : hunks[w - 1].aHi;
    const nextA = r + 1 === hunks.length ? a.length : hunks[r + 1].aLo;
    const before = h.aLo - prevA;
    const after = nextA - h.aHi;
    const del = h.aHi - h.aLo, ins = h.bHi - h.bLo;
    if (before === 0 || after === 0 || (del > 0 && ins > 0)) {
      hunks[w++] = h;
      continue;
    }
    const seq = del > 0 ? a : b;
    let lo = del > 0 ? h.aLo : h.bLo, hi = del > 0 ? h.aHi : h.bHi;
    const origLo = lo;
    const eq1Start = lo - before;
    const eq2End = hi + after;
    let shift = commonSuffix(seq, seq, eq1Start, lo, lo, hi);
    while (shift > 0 && isCont(seq, lo - shift)) shift--;
    lo -= shift;
    hi -= shift;
    const score = () => semanticScore(seq.subarray(eq1Start, lo), seq.subarray(lo, hi)) + semanticScore(seq.subarray(lo, hi), seq.subarray(hi, eq2End));
    let best = lo, bestScore = score();
    while (hi < eq2End && seq[lo] === seq[hi]) {
      lo++;
      hi++;
      if (isCont(seq, lo)) continue;
      const sc = score();
      if (sc >= bestScore) {
        best = lo;
        bestScore = sc;
      }
    }
    const delta = best - origLo;
    h = { aLo: h.aLo + delta, aHi: h.aHi + delta, bLo: h.bLo + delta, bHi: h.bHi + delta };
    if (r + 1 < hunks.length && h.aHi === hunks[r + 1].aLo && h.bHi === hunks[r + 1].bLo) {
      hunks[r + 1] = { ...hunks[r + 1], aLo: h.aLo, bLo: h.bLo };
    } else if (w > 0 && hunks[w - 1].aHi === h.aLo && hunks[w - 1].bHi === h.bLo) {
      hunks[w - 1].aHi = h.aHi;
      hunks[w - 1].bHi = h.bHi;
    } else {
      hunks[w++] = h;
    }
  }
  hunks.length = w;
}

function cleanupSemantic(hunks, a, b) {
  let changed = false;
  let w = 0;
  for (let r = 0; r < hunks.length; r++) {
    let cur = hunks[r];
    while (w > 0) {
      const l = hunks[w - 1];
      const gap = cur.aLo - l.aHi;
      if (gap <= Math.max(l.aHi - l.aLo, l.bHi - l.bLo) && gap <= Math.max(cur.aHi - cur.aLo, cur.bHi - cur.bLo)) {
        cur = { aLo: l.aLo, aHi: cur.aHi, bLo: l.bLo, bHi: cur.bHi };
        w--;
        changed = true;
      } else break;
    }
    hunks[w++] = cur;
  }
  hunks.length = w;
  if (changed) cleanupMerge(hunks, a, b);
  cleanupSemanticLossless(hunks, a, b);
  const out = [];
  for (const h of hunks) {
    const del = a.subarray(h.aLo, h.aHi), ins = b.subarray(h.bLo, h.bHi);
    if (del.length === 0 || ins.length === 0) {
      out.push(h);
      continue;
    }
    const fwd = commonOverlap(del, ins), rev = commonOverlap(ins, del);
    if (fwd >= rev) {
      if (fwd > 0 && (fwd * 2 >= del.length || fwd * 2 >= ins.length)) {
        pushNonEmpty(out, { aLo: h.aLo, aHi: h.aHi - fwd, bLo: h.bLo, bHi: h.bLo });
        pushNonEmpty(out, { aLo: h.aHi, aHi: h.aHi, bLo: h.bLo + fwd, bHi: h.bHi });
        continue;
      }
    } else if (rev * 2 >= del.length || rev * 2 >= ins.length) {
      pushNonEmpty(out, { aLo: h.aLo, aHi: h.aLo, bLo: h.bLo, bHi: h.bHi - rev });
      pushNonEmpty(out, { aLo: h.aLo + rev, aHi: h.aHi, bLo: h.bHi, bHi: h.bHi });
      continue;
    }
    out.push(h);
  }
  hunks.length = 0;
  hunks.push(...out);
}

// widens each hunk so that no edge falls inside a UTF-8 sequence; hunks whose separating equality is consumed merge
function alignToCharacters(hunks, a) {
  let w = 0, r = 0;
  while (r < hunks.length) {
    const h = { ...hunks[r] };
    r++;
    const floor = w === 0 ? 0 : hunks[w - 1].aHi;
    while (h.aLo > floor && isCont(a, h.aLo)) {
      h.aLo--;
      h.bLo--;
    }
    for (;;) {
      const ceil = r < hunks.length ? hunks[r].aLo : a.length;
      while (h.aHi < ceil && isCont(a, h.aHi)) {
        h.aHi++;
        h.bHi++;
      }
      if (r < hunks.length && h.aHi === hunks[r].aLo) {
        h.aHi = hunks[r].aHi;
        h.bHi = hunks[r].bHi;
        r++;
        continue;
      }
      break;
    }
    hunks[w++] = h;
  }
  hunks.length = w;
}

// the character-level diff of two byte arrays with diff-match-patch's semantic cleanup, for highlighting
function diffChars(a, b) {
  const hunks = [];
  const p = commonPrefix(a, b, 0, a.length, 0, b.length);
  if (!(p === a.length && p === b.length)) {
    const s = commonSuffix(a, b, p, a.length, p, b.length);
    const ma = a.subarray(p, a.length - s), mb = b.subarray(p, b.length - s);
    const whole = { aLo: 0, aHi: ma.length, bLo: 0, bHi: mb.length };
    let found;
    if (ma.length === 0 || mb.length === 0) hunks.push(whole);
    else if ((found = ma.length >= mb.length ? [true, indexOfBytes(ma, mb)] : [false, indexOfBytes(mb, ma)])[1] >= 0) {
      const [longIsA, at] = found;
      const [ga, gb] = longIsA ? [at, 0] : [0, at];
      const common = Math.min(ma.length, mb.length);
      pushNonEmpty(hunks, { aLo: 0, aHi: ga, bLo: 0, bHi: gb });
      pushNonEmpty(hunks, { aLo: ga + common, aHi: ma.length, bLo: gb + common, bHi: mb.length });
    } else if (ma.length === 1 || mb.length === 1) hunks.push(whole);
    else {
      const changedA = new Uint8Array(ma.length), changedB = new Uint8Array(mb.length);
      new Myers(ma, mb, CHARS_POLICY, CHARS_POLICY.work + (ma.length + mb.length) * 2).run(0, ma.length, 0, mb.length, changedA, changedB);
      hunksFromChanged(ma, mb, changedA, changedB, hunks);
    }
    for (const h of hunks) {
      h.aLo += p;
      h.aHi += p;
      h.bLo += p;
      h.bHi += p;
    }
  }
  cleanupMerge(hunks, a, b);
  alignToCharacters(hunks, a);
  cleanupSemantic(hunks, a, b);
  alignToCharacters(hunks, a);
  return hunks;
}

// ---- the printer (printDiff.rs)

const TD_RESET = "\x1b[0m", TD_DIM = "\x1b[2m", TD_INVERT = "\x1b[7m", TD_RED = "\x1b[31m", TD_GREEN = "\x1b[32m", TD_YELLOW = "\x1b[33m", TD_BRIGHT_WHITE = "\x1b[97m";
const ST_INSERTED = { prefix: "+ ", prefixColor: TD_RED, textColor: TD_RED };
const ST_REMOVED = { prefix: "- ", prefixColor: TD_GREEN, textColor: TD_GREEN };
const ST_INSERTED_WS = { ...ST_INSERTED, textColor: TD_RED + TD_INVERT };
const ST_REMOVED_WS = { ...ST_REMOVED, textColor: TD_GREEN + TD_INVERT };
const ST_EQUAL = { prefix: "  ", prefixColor: "", textColor: TD_DIM };
const ST_SINGLE_INSERTED = { ...ST_INSERTED, prefix: "Received: ", prefixColor: "" };
const ST_SINGLE_REMOVED = { ...ST_REMOVED, prefix: "Expected: ", prefixColor: "" };

const tdEncoder = new TextEncoder();
const tdDecoder = new TextDecoder();

function utf8Length(s) {
  if (s.length > 512) return tdEncoder.encode(s).length;
  let n = 0;
  for (let i = 0; i < s.length; i++) {
    const c = s.charCodeAt(i);
    if (c < 0x80) n++;
    else if (c < 0x800) n += 2;
    else if (c >= 0xd800 && c < 0xdc00 && i + 1 < s.length && (s.charCodeAt(i + 1) & 0xfc00) === 0xdc00) {
      n += 4;
      i++;
    } else n += 3;
  }
  return n;
}

function maxLineLength(text) {
  let max = 0, start = 0;
  for (;;) {
    let end = text.indexOf("\n", start);
    if (end < 0) end = text.length;
    const len = end - start;
    max = Math.max(max, len * 3 <= 8192 ? len : utf8Length(text.slice(start, end)));
    if (end === text.length) return max;
    start = end + 1;
  }
}

const countLines = s => s.split("\n").length;

class DiffPrinter {
  out = [];
  colors;
  limit = Math.max(2048, 100 * 2);
  ctx = 5;
  constructor(colors) {
    this.colors = colors;
  }
  color(c) {
    if (this.colors) this.out.push(c);
  }
  s(t) {
    this.out.push(t);
  }
  endRow() {
    this.out.push("\n");
  }
  prefix(style) {
    this.color(style.prefixColor);
    this.out.push(style.prefix);
    this.color(TD_RESET);
  }
  rows(text, style) {
    this.prefix(style);
    this.segment(text, style);
    this.endRow();
  }
  segment(text, style) {
    this.color(style.textColor);
    let start = 0;
    for (;;) {
      let end = text.indexOf("\n", start);
      if (end < 0) end = text.length;
      const line = text.slice(start, end);
      if (line.length * 3 <= this.limit || utf8Length(line) <= this.limit) this.out.push(line);
      else this.truncatedLine(line, style);
      if (end === text.length) break;
      this.color(TD_RESET);
      this.out.push("\n");
      this.prefix(style);
      this.color(style.textColor);
      start = end + 1;
    }
    this.color(TD_RESET);
  }
  truncatedLine(line, style) {
    const bytes = tdEncoder.encode(line);
    let head = 100, tail = bytes.length - 100;
    while (head > 0 && isCont(bytes, head)) head--;
    while (isCont(bytes, tail)) tail++;
    this.out.push(tdDecoder.decode(bytes.subarray(0, head)));
    this.color(TD_RESET);
    this.color(TD_BRIGHT_WHITE);
    this.out.push("... (" + (tail - head) + " bytes truncated) ...");
    this.color(TD_RESET);
    this.color(style.textColor);
    this.out.push(tdDecoder.decode(bytes.subarray(tail)));
  }
  modifiedWithoutHighlight(removed, inserted, rs, is, singleLine) {
    this.prefix(rs);
    this.segment(removed, ST_REMOVED);
    this.out.push("\n");
    this.prefix(is);
    this.segment(inserted, ST_INSERTED);
    if (!singleLine) this.endRow();
  }
  modified(removed, inserted, singleLine) {
    const [rs, is] = singleLine ? [ST_SINGLE_REMOVED, ST_SINGLE_INSERTED] : [ST_REMOVED, ST_INSERTED];
    const rb = tdEncoder.encode(removed), ib = tdEncoder.encode(inserted);
    const larger = Math.max(rb.length, ib.length), smaller = Math.min(rb.length, ib.length);
    if (larger > 30 && smaller * 3 < larger) return this.modifiedWithoutHighlight(removed, inserted, rs, is, singleLine);
    if (!this.colors && maxLineLength(removed) <= this.limit && maxLineLength(inserted) <= this.limit) {
      return this.modifiedWithoutHighlight(removed, inserted, rs, is, singleLine);
    }
    const hunks = diffChars(rb, ib);
    let delHl = 0, insHl = 0;
    for (const h of hunks) {
      delHl += h.aHi - h.aLo;
      insHl += h.bHi - h.bLo;
    }
    const singlePair = removed.indexOf("\n") < 0 && inserted.indexOf("\n") < 0;
    if (
      (delHl > 10 && delHl > Math.floor(rb.length / 3) * 2) ||
      (insHl > 10 && insHl > Math.floor(ib.length / 3) * 2) ||
      (singlePair && hunks.length > 32 && hunks.length * 16 > Math.min(rb.length, ib.length))
    ) {
      return this.modifiedWithoutHighlight(removed, inserted, rs, is, singleLine);
    }
    if (hunks.some(h => isCont(rb, h.aLo) || isCont(rb, h.aHi) || isCont(ib, h.bLo) || isCont(ib, h.bHi))) {
      return this.modifiedWithoutHighlight(removed, inserted, rs, is, singleLine);
    }
    const dec = (bytes, lo, hi) => tdDecoder.decode(bytes.subarray(lo, hi));
    this.prefix(rs);
    let prev = 0;
    for (const h of hunks) {
      this.nonEmptySegment(dec(rb, prev, h.aLo), ST_REMOVED);
      this.highlighted(rb, h.aLo, h.aHi, ST_REMOVED, ST_REMOVED_WS);
      prev = h.aHi;
    }
    this.nonEmptySegment(dec(rb, prev, rb.length), ST_REMOVED);
    this.out.push("\n");
    this.prefix(is);
    prev = 0;
    for (const h of hunks) {
      this.nonEmptySegment(dec(ib, prev, h.bLo), ST_INSERTED);
      this.highlighted(ib, h.bLo, h.bHi, ST_INSERTED, ST_INSERTED_WS);
      prev = h.bHi;
    }
    this.nonEmptySegment(dec(ib, prev, ib.length), ST_INSERTED);
    if (!singleLine) this.endRow();
  }
  nonEmptySegment(text, style) {
    if (text.length > 0) this.segment(text, style);
  }
  highlighted(bytes, lo, hi, style, wsStyle) {
    if (lo === hi) return;
    let ws = true;
    for (let i = lo; i < hi; i++) if (!(bytes[i] <= 0x20 || bytes[i] === 0x7f)) { ws = false; break; }
    this.segment(tdDecoder.decode(bytes.subarray(lo, hi)), ws ? wsStyle : style);
  }
  hunkHeader(ol, oc, cl, cc) {
    this.color(TD_YELLOW);
    this.out.push("@@ -" + ol + "," + oc + " +" + cl + "," + cc + " @@");
    this.color(TD_RESET);
    this.endRow();
  }
  diff(expected, received, hunks) {
    const end = expected.length;
    const seg = (text, last) => {
      const shown = last ? text : text.endsWith("\n") ? text.slice(0, -1) : text;
      return [shown, countLines(shown)];
    };
    let segments = [];
    let prevA = 0;
    hunks.forEach((h, i) => {
      if (h.aLo > prevA) {
        const [text, lines] = seg(expected.slice(prevA, h.aLo), false);
        segments.push({ k: "equal", text, lines });
      }
      const last = i + 1 === hunks.length && h.aHi === end;
      const [removed, removedLines] = seg(expected.slice(h.aLo, h.aHi), last);
      const [inserted, insertedLines] = seg(received.slice(h.bLo, h.bHi), last);
      const del = h.aHi - h.aLo > 0, ins = h.bHi - h.bLo > 0;
      if (del && ins) segments.push({ k: "modified", removed, inserted, removedLines, insertedLines });
      else if (del) segments.push({ k: "removed", text: removed, lines: removedLines });
      else segments.push({ k: "inserted", text: inserted, lines: insertedLines });
      prevA = h.aHi;
    });
    if (prevA < end) {
      const [text, lines] = seg(expected.slice(prevA), true);
      segments.push({ k: "equal", text, lines });
    }
    if (utf8Length(expected) > 2048 || utf8Length(received) > 2048) {
      const ctx = this.ctx;
      const out = [];
      const n = segments.length;
      segments.forEach((sg, i) => {
        if (sg.k !== "equal") {
          out.push(sg);
          return;
        }
        const keepHead = i > 0 ? ctx : 0, keepTail = i + 1 < n ? ctx : 0;
        if (sg.lines <= keepHead + keepTail) {
          out.push(sg);
          return;
        }
        const text = sg.text;
        if (keepHead > 0) {
          let at = 0;
          for (let t = 0; t < keepHead; t++) at = text.indexOf("\n", at) + 1;
          out.push({ k: "equal", text: text.slice(0, at - 1), lines: keepHead });
        }
        out.push({ k: "skipped", lines: sg.lines - keepHead - keepTail });
        if (keepTail > 0) {
          let at = text.length;
          for (let t = 0; t < keepTail; t++) at = text.lastIndexOf("\n", at - 1);
          out.push({ k: "equal", text: text.slice(at + 1), lines: keepTail });
        }
      });
      segments = out;
    }
    this.segments(segments);
  }
  segments(segments) {
    let rn = 1, inn = 1, rd = 0, id = 0;
    let wasSkipped = segments.some(s => s.k === "skipped");
    segments.forEach((sg, i) => {
      if (sg.k === "skipped") {
        wasSkipped = true;
        rn += sg.lines;
        inn += sg.lines;
        return;
      }
      if (wasSkipped) {
        wasSkipped = false;
        let original = 0, changed = 0;
        for (let t = i; t < segments.length; t++) {
          const s = segments[t];
          if (s.k === "skipped") break;
          if (s.k === "equal") {
            original += s.lines;
            changed += s.lines;
          } else if (s.k === "removed") original += s.lines;
          else if (s.k === "inserted") changed += s.lines;
          else {
            original += s.removedLines;
            changed += s.insertedLines;
          }
        }
        this.hunkHeader(rn, original, inn, changed);
      }
      if (sg.k === "equal") {
        this.rows(sg.text, ST_EQUAL);
        rn += sg.lines;
        inn += sg.lines;
      } else if (sg.k === "removed") {
        this.rows(sg.text, ST_REMOVED);
        rn += sg.lines;
        rd += sg.lines;
      } else if (sg.k === "inserted") {
        this.rows(sg.text, ST_INSERTED);
        inn += sg.lines;
        id += sg.lines;
      } else {
        this.modified(sg.removed, sg.inserted, false);
        rn += sg.removedLines;
        inn += sg.insertedLines;
        rd += sg.removedLines;
        id += sg.insertedLines;
      }
    });
    this.endRow();
    this.color(ST_REMOVED.prefixColor);
    this.s("- Expected  - " + rd);
    this.color(TD_RESET);
    this.s("\n");
    this.color(ST_INSERTED.prefixColor);
    this.s("+ Received  + " + id);
    this.color(TD_RESET);
  }
}

// printDiffMain without its `not` case (the matchers print that one): the diff of the two formatted values as Bun prints it
function printDiffText(expected, received, colors) {
  const p = new DiffPrinter(colors);
  if (expected.indexOf("\n") < 0 && received.indexOf("\n") < 0) p.modified(expected, received, true);
  else p.diff(expected, received, textDiffLines(expected, received));
  return p.out.join("");
}

// diff is the failure message's diff of two values' pretty-formats, as Bun's and Jest's toEqual print it: lines of the
// expected only with "- ", of the received only with "+ ", common ones with "  ", long runs of common lines cut into hunks of
// `@@ -a,b +c,d @@` (a text over 2 KiB), then the counts; coloured when Bun's standard error is
function diff(expected, received) {
  return printDiffText(pf(expected), pf(received), COLORS);
}

const pr = v => pf(v, true);

// ------------------------------------------------------------------------------------------------------- the state

let file = null; // the file being collected or run
let current = null; // the test running (its record)
let defaultTimeout = 5000;
let assertionCount = 0;

// runOpts are `bun test`'s options as the driver's command line gives them (go/arbace/jsi/bun's cli.go, JS11.4j), read when a
// file begins: todo (--todo: a todo test with a body run, its failure shown, its pass a failure), only (--only: .only across
// every file), bail (--bail[=N]: the run stops after N failures), concurrent (--concurrent), maxConcurrency
// (--max-concurrency, 0 none), rerunEach (--rerun-each N), retry (--retry N), namePattern (-t: a test's describe names and
// name joined by spaces matched, the others neither run nor counted), preload (--preload's guest paths: their hooks the
// run's own) and files (how many test files the run has: the last one's end runs the run's afterAll)
let runOpts = {};
// failures: the run's failures so far (tests, and files that did not load), for --bail; bailed: the run stopped
let failures = 0, bailed = false;
// runHooks0 are the run's own hooks, those a --preload file registers: beforeAll before the first test file, afterAll after
// the last, beforeEach and afterEach around every test, outermost (docs/test/lifecycle.mdx's global setup); filesRun counts
// the test files ended
const runHooks0 = { beforeAll: [], beforeEach: [], afterEach: [], afterAll: [] };
let runStarted = false, filesRun = 0;
// preloadFailed: a preload of the run did not load (JS11.4n), preloadError its error: as in Bun's test command, no test file
// of the run is loaded then, each failing to load with that error (Bun loads the preloads again before each file, and fails it
// with them)
let preloadFailed = false, preloadError;

function matcherContext(isNot, promise) {
  return {
    isNot,
    promise,
    equals: (a, b, t, strict) => equals(a, b, !!strict, t || customTesters),
    utils: matcherUtils,
    expand: false,
    customTesters,
    currentTestName: current ? current.fullName : undefined,
  };
}

// prUser: a value as the matcher utils print it: its custom inspect method (nodejs.util.inspect.custom) called first when it
// has one, so that what it throws reaches the matcher (Bun's formatter runs it: expect-extend-matcher-utils-throw.test.ts)
const inspectCustom = Symbol.for("nodejs.util.inspect.custom");
function prUser(v) {
  if (v !== null && (typeof v === "object" || typeof v === "function")) {
    const f = v[inspectCustom];
    if (typeof f === "function") {
      const r = f.call(v, 2, {}, undefined);
      if (typeof r === "string") return r;
      if (r !== v) return pr(r);
    }
  }
  return pr(v);
}

const matcherUtils = {
  stringify: v => prUser(v),
  printReceived: v => prUser(v),
  printExpected: v => prUser(v),
  matcherHint: (name, received = "received", expected = "expected", opts = {}) =>
    hdr(name.replace(/^\./, ""), !!opts.isNot, opts.promise || "", expected, received),
  diff: (a, b) => diff(a, b),
  equals: (a, b, t, strict) => equals(a, b, !!strict, t || customTesters),
  RECEIVED_COLOR: s => s,
  EXPECTED_COLOR: s => s,
  BOLD_WEIGHT: s => s,
  DIM_COLOR: s => s,
  INVERTED_COLOR: s => s,
};

// -------------------------------------------------------------------------------------------------------- matchers

const matchers = Object.create(null);

function num(v) {
  return typeof v === "number" || typeof v === "bigint";
}

function needNumbers(name, isNot, r, e) {
  if (!num(r)) throw new AssertionError(msg(hdr(name, isNot), "Matcher error: received value must be a number or bigint", "", "Received: " + pr(r)));
  if (e !== undefined && !num(e)) throw new AssertionError(msg(hdr(name, isNot), "Matcher error: expected value must be a number or bigint", "", "Expected: " + pr(e)));
}

// jestValue: the value matchers Jest defines, whose message has no Expected line (the jest-extended ones print theirs)
const jestValue = new Set(["toBeTruthy", "toBeFalsy", "toBeNull", "toBeUndefined", "toBeDefined", "toBeNaN"]);

function simple(name, test, expectedText) {
  matchers[name] = function (received, ...args) {
    const pass = !!test(received, ...args);
    return {
      pass,
      message: () => msg(hdr(name, this.isNot, this.promise, args.length ? "expected" : ""),
        ...(args.length ? ["Expected: " + (this.isNot ? "not " : "") + args.map(pr).join(", ")] :
          expectedText && !jestValue.has(name) ? ["Expected: " + (this.isNot ? "not " : "") + expectedText] : []),
        "Received: " + pr(received)),
    };
  };
}

matchers.toBe = function (received, expected) {
  const pass = Object.is(received, expected);
  return {
    pass,
    message: () => {
      if (this.isNot) return msg(hdr("toBe", true, this.promise), "Expected: not " + pr(expected));
      if (!pass && isObj(received) && isObj(expected) && equals(received, expected, true)) {
        return msg(hdr("toBe", false, this.promise), "If this test should pass, replace \"toBe\" with \"toStrictEqual\"", "", "Expected: " + pr(expected), "Received: serializes to the same string");
      }
      return msg(hdr("toBe", false, this.promise), "Expected: " + pr(expected), "Received: " + pr(received));
    },
  };
};

function eqMatcher(name, strict) {
  matchers[name] = function (received, expected) {
    const pass = equals(received, expected, strict);
    return {
      pass,
      message: () => this.isNot ? msg(hdr(name, true, this.promise), "Expected: not " + pr(expected)) :
        hdr(name, false, this.promise) + "\n\n" + diff(expected, received) + "\n",
    };
  };
}
eqMatcher("toEqual", false);
eqMatcher("toStrictEqual", true);

matchers.toMatchObject = function (received, expected) {
  if (!isObj(received) || !isObj(expected)) {
    throw new AssertionError(msg(hdr("toMatchObject", this.isNot, this.promise), "Matcher error: " + (!isObj(received) ? "received" : "expected") + " value must be a non-null object", "", (!isObj(received) ? "Received: " + pr(received) : "Expected: " + pr(expected))));
  }
  const pass = subsetEquals(received, expected);
  return {
    pass,
    message: () => this.isNot ? msg(hdr("toMatchObject", true, this.promise), "Expected: not " + pr(expected)) :
      hdr("toMatchObject", false, this.promise) + "\n\n" + diff(expected, received) + "\n",
  };
};

simple("toBeTruthy", r => !!r, "truthy");
simple("toBeFalsy", r => !r, "falsy");
simple("toBeTrue", r => r === true, "true");
simple("toBeFalse", r => r === false, "false");
simple("toBeNull", r => r === null, "null");
simple("toBeUndefined", r => r === undefined, "undefined");
simple("toBeDefined", r => r !== undefined, "defined");
simple("toBeNil", r => r === null || r === undefined, "null or undefined");
simple("toBeNaN", r => typeof r === "number" && r !== r, "NaN");
simple("toBeBoolean", r => typeof r === "boolean" || r instanceof Boolean, "type of \"boolean\"");
simple("toBeString", r => typeof r === "string" || r instanceof String, "type of \"string\"");
simple("toBeNumber", r => typeof r === "number" || r instanceof Number, "type of \"number\"");
simple("toBeSymbol", r => typeof r === "symbol" || r instanceof Symbol, "type of \"symbol\"");
simple("toBeFunction", r => typeof r === "function", "type of \"function\"");
simple("toBeObject", r => isObj(r), "type of \"object\"");
simple("toBeArray", r => Array.isArray(r), "type of \"array\"");
simple("toBeDate", r => tagOf(r) === "Date", "type of \"date\"");
simple("toBeValidDate", r => tagOf(r) === "Date" && !isNaN(r.getTime()), "valid date");
simple("toBeInteger", r => typeof r === "number" && Number.isInteger(r), "integer");
simple("toBeFinite", r => typeof r === "number" && Number.isFinite(r), "finite");
simple("toBePositive", r => typeof r === "number" && r > 0 && Number.isFinite(r), "positive");
simple("toBeNegative", r => typeof r === "number" && r < 0 && Number.isFinite(r), "negative");
simple("toBeEven", r => (typeof r === "number" && Number.isInteger(r) && r % 2 === 0) || (typeof r === "bigint" && r % 2n === 0n), "even");
simple("toBeOdd", r => (typeof r === "number" && Number.isInteger(r) && Math.abs(r % 2) === 1) || (typeof r === "bigint" && r % 2n !== 0n), "odd");
simple("toBeEmptyObject", r => isObj(r) && !["Map", "Set", "RegExp", "Date"].includes(tagOf(r)) && Object.keys(r).length === 0, "{}");
simple("toBeEmpty", r => {
  if (typeof r === "string" || r instanceof String) return String(r).length === 0;
  if (Array.isArray(r) || isTyped(r)) return r.length === 0;
  if (typeof Blob === "function" && r instanceof Blob) return r.size === 0;
  if (isObj(r)) {
    if (typeof r.size === "number" && (tagOf(r) === "Map" || tagOf(r) === "Set")) return r.size === 0;
    if (typeof r[Symbol.iterator] === "function") {
      for (const _ of r) return false;
      return true;
    }
    return Object.keys(r).length === 0;
  }
  return false;
}, "empty");
simple("toBeOneOf", (r, list) => {
  if (!isObj(list) || typeof list[Symbol.iterator] !== "function") throw new TypeError("toBeOneOf: expected value must be an iterable");
  for (const x of list) if (equals(r, x)) return true;
  return false;
});
simple("toBeArrayOfSize", (r, n) => Array.isArray(r) && r.length === n);
simple("toSatisfy", (r, f) => {
  if (typeof f !== "function") throw new TypeError("toSatisfy: expected value must be a function");
  return !!f(r);
});
simple("toEqualIgnoringWhitespace", (r, e) => {
  if (typeof r !== "string" || typeof e !== "string") throw new TypeError("toEqualIgnoringWhitespace() requires argument to be a string");
  return r.replace(/\s/g, "") === e.replace(/\s/g, "");
});

matchers.toBeTypeOf = function (received, type) {
  const valid = ["function", "object", "bigint", "boolean", "number", "string", "symbol", "undefined"];
  if (!valid.includes(type)) throw new TypeError("toBeTypeOf() requires a valid type string argument ('function', 'object', 'bigint', 'boolean', 'number', 'string', 'symbol', 'undefined')");
  const t = typeof received;
  const pass = t === type;
  return { pass, message: () => msg(hdr("toBeTypeOf", this.isNot, this.promise), "Expected type: " + (this.isNot ? "not " : "") + pr(type), "Received type: " + pr(t), "Received value: " + pr(received)) };
};

matchers.toBeInstanceOf = function (received, ctor) {
  if (typeof ctor !== "function") throw new AssertionError(msg(hdr("toBeInstanceOf", this.isNot, this.promise), "Matcher error: expected value must be a function", "", "Expected: " + pr(ctor)));
  const pass = received instanceof ctor;
  return {
    pass,
    message: () => msg(hdr("toBeInstanceOf", this.isNot, this.promise), "Expected constructor: " + (this.isNot ? "not " : "") + (ctor.name || "anonymous"),
      (isObj(received) ? "Received constructor: " + ctorName(received) : "Received value: " + pr(received))),
  };
};

function cmp(name, op, sym) {
  matchers[name] = function (received, expected) {
    needNumbers(name, this.isNot, received, expected);
    const pass = op(received, expected);
    return { pass, message: () => msg(hdr(name, this.isNot, this.promise), "Expected: " + (this.isNot ? "not " : "") + sym + " " + pr(expected), "Received: " + pr(received)) };
  };
}
cmp("toBeGreaterThan", (a, b) => a > b, ">");
cmp("toBeGreaterThanOrEqual", (a, b) => a >= b, ">=");
cmp("toBeLessThan", (a, b) => a < b, "<");
cmp("toBeLessThanOrEqual", (a, b) => a <= b, "<=");

matchers.toBeCloseTo = function (received, expected, digits = 2) {
  if (typeof received !== "number" || typeof expected !== "number") {
    throw new AssertionError(msg(hdr("toBeCloseTo", this.isNot, this.promise, "expected, precision"), "Matcher error: " + (typeof received !== "number" ? "received" : "expected") + " value must be a number"));
  }
  let pass, diffv = 0;
  if (received === Infinity && expected === Infinity) pass = true;
  else if (received === -Infinity && expected === -Infinity) pass = true;
  else {
    diffv = Math.abs(expected - received);
    pass = diffv < Math.pow(10, -digits) / 2;
  }
  return {
    pass,
    message: () => msg(hdr("toBeCloseTo", this.isNot, this.promise, "expected, precision"), "Expected: " + (this.isNot ? "not " : "") + pr(expected), "Received: " + pr(received), "",
      "Expected precision:    " + digits, "Expected difference: " + (this.isNot ? ">= " : "< ") + pr(Math.pow(10, -digits) / 2), "Received difference:   " + pr(diffv)),
  };
};

matchers.toBeWithin = function (received, start, end) {
  if (arguments.length < 3) throw new TypeError("toBeWithin() requires 2 arguments");
  if (typeof start !== "number") throw new TypeError("toBeWithin() requires the first argument to be a number");
  if (typeof end !== "number") throw new TypeError("toBeWithin() requires the second argument to be a number");
  // a received value that is not a number is not within (jest-extended's: expect({}).not.toBeWithin(0, 1) passes)
  const pass = typeof received === "number" && received >= start && received < end;
  return { pass, message: () => msg(hdr("toBeWithin", this.isNot, this.promise, "start, end"), "Expected: " + (this.isNot ? "not " : "") + "between " + pr(start) + " and " + pr(end), "Received: " + pr(received)) };
};

// lengthOf: the length toHaveLength compares, as Bun's getLengthIfPropertyExistsInternal reads it: a Map's, Set's size, an
// ArrayBuffer's byteLength, a Blob's size and a Headers' entry count by their kind, else the length property
function lengthOf(r) {
  if (r === null || r === undefined) return undefined;
  if (r instanceof Map || r instanceof Set) return r.size;
  if (r instanceof ArrayBuffer || (typeof SharedArrayBuffer === "function" && r instanceof SharedArrayBuffer)) return r.byteLength;
  if (r instanceof WeakMap) return host.weakSize(r);
  // a Bun.file of no file has no length, not 0
  if (typeof Blob === "function" && r instanceof Blob) return r.size === 0 && typeof r.exists === "function" && !fileExists(r) ? Infinity : r.size;
  if (typeof Headers === "function" && r instanceof Headers) return [...r.keys()].length;
  if (typeof URLSearchParams === "function" && r instanceof URLSearchParams) return r.size;
  if (isFormData(r)) return [...r.keys()].length;
  const n = r.length;
  return typeof n === "number" ? n : undefined;
}

matchers.toHaveLength = function (received, expected) {
  const n = lengthOf(received);
  if (n === undefined) throw new AssertionError(msg(hdr("toHaveLength", this.isNot, this.promise), "Matcher error: received value must have a length property whose value must be a number", "", "Received: " + pr(received)));
  if (typeof expected !== "number" || expected < 0 || !Number.isInteger(expected)) throw new AssertionError(msg(hdr("toHaveLength", this.isNot, this.promise), "Matcher error: expected value must be a non-negative integer", "", "Expected: " + pr(expected)));
  const pass = n === expected;
  return { pass, message: () => msg(hdr("toHaveLength", this.isNot, this.promise), "Expected length: " + (this.isNot ? "not " : "") + expected, "Received length: " + n, "Received value: " + pr(received)) };
};

function iterableContains(received, expected, eq) {
  if (typeof received === "string") {
    if (typeof expected !== "string") return undefined;
    return received.includes(expected);
  }
  if (!isObj(received) || typeof received[Symbol.iterator] !== "function") return undefined;
  for (const x of received) if (eq(x, expected)) return true;
  return false;
}

function fileExists(f) {
  try {
    const fs = globalThis.process.getBuiltinModule("fs");
    (typeof f.name === "string" ? fs.statSync(f.name) : fs.fstatSync(f.name));
    return true;
  } catch {
    return false;
  }
}

matchers.toContain = function (received, expected) {
  // ===, as Array.prototype.indexOf: [NaN] does not contain NaN, [-0] contains 0
  const r = iterableContains(received, expected, (a, b) => a === b);
  if (r === undefined) {
    if (isObj(received) && !(Symbol.iterator in received)) {
      throw new AssertionError(msg(hdr("toContain", this.isNot, this.promise), "Matcher error: received value must not be null nor undefined", "", "Received: " + pr(received)));
    }
    throw new AssertionError(msg(hdr("toContain", this.isNot, this.promise), "Expected value must be a string if received value is a string.", "", "Expected: " + pr(expected), "Received: " + pr(received)));
  }
  return { pass: r, message: () => msg(hdr("toContain", this.isNot, this.promise), "Expected to " + (this.isNot ? "not " : "") + "contain: " + pr(expected), "Received: " + pr(received)) };
};

matchers.toContainEqual = function (received, expected) {
  // a string is the list of its characters here, not a text searched for another
  const chars = typeof received === "string" || received instanceof String;
  const r = chars ? (typeof expected === "string" || expected instanceof String ? [...String(received)].some(c => equals(c, expected)) : false) :
    iterableContains(received, expected, (a, b) => equals(a, b));
  if (r === undefined) throw new AssertionError(msg(hdr("toContainEqual", this.isNot, this.promise), "Matcher error: received value must be an array-like or iterable", "", "Received: " + pr(received)));
  return { pass: r, message: () => msg(hdr("toContainEqual", this.isNot, this.promise), "Expected to " + (this.isNot ? "not " : "") + "contain: " + pr(expected), "Received: " + pr(received)) };
};

function str(name, test) {
  matchers[name] = function (received, expected) {
    if (typeof received !== "string") throw new AssertionError(msg(hdr(name, this.isNot, this.promise), "Matcher error: received value must be a string", "", "Received: " + pr(received)));
    const pass = test(received, expected);
    return { pass, message: () => msg(hdr(name, this.isNot, this.promise), "Expected: " + (this.isNot ? "not " : "") + pr(expected), "Received: " + pr(received)) };
  };
}
str("toStartWith", (r, e) => r.startsWith(e));
str("toEndWith", (r, e) => r.endsWith(e));
str("toInclude", (r, e) => r.includes(e));
matchers.toIncludeRepeated = function (received, expected, times) {
  if (typeof received !== "string") throw new AssertionError(msg(hdr("toIncludeRepeated", this.isNot, this.promise, "expected, times"), "Matcher error: received value must be a string", "", "Received: " + pr(received)));
  if (typeof expected !== "string" || expected.length === 0) throw new TypeError("toIncludeRepeated() requires the first argument to be a non-empty string");
  if (!Number.isInteger(times) || times < 0 || Object.is(times, -0)) throw new TypeError("toIncludeRepeated() requires the second argument to be a non-negative integer");
  let n = 0, i = 0;
  if (expected.length > 0) {
    while ((i = received.indexOf(expected, i)) !== -1) {
      n++;
      i += expected.length;
    }
  }
  const pass = n === times;
  return { pass, message: () => msg(hdr("toIncludeRepeated", this.isNot, this.promise, "expected, times"), "Expected: " + (this.isNot ? "not " : "") + pr(expected) + " " + times + " times", "Received: " + pr(received)) };
};

matchers.toMatch = function (received, expected) {
  if (typeof received !== "string") throw new AssertionError(msg(hdr("toMatch", this.isNot, this.promise), "Matcher error: received value must be a string", "", "Received: " + pr(received)));
  if (typeof expected !== "string" && !(expected instanceof RegExp)) throw new AssertionError(msg(hdr("toMatch", this.isNot, this.promise), "Matcher error: expected value must be a string or regular expression", "", "Expected: " + pr(expected)));
  let pass;
  if (typeof expected === "string") pass = received.includes(expected);
  else {
    expected.lastIndex = 0;
    pass = expected.test(received);
    expected.lastIndex = 0;
  }
  return { pass, message: () => msg(hdr("toMatch", this.isNot, this.promise), (typeof expected === "string" ? "Expected substring: " : "Expected pattern: ") + (this.isNot ? "not " : "") + pr(expected), "Received string: " + pr(received)) };
};

// propPath: the keys a path names, null for a path that names none. An array's items are the keys; a string is not checked to be
// well formed (Jest's rule): its brackets only separate names, and a dot at its start or end, or after a dot, names the key ""
function propPath(p) {
  if (Array.isArray(p)) return p.every(k => typeof k === "string" || typeof k === "number") ? p.map(String) : null;
  if (typeof p !== "string") return [String(p)];
  if (p === "") return [""];
  const out = p[0] === "." ? [""] : [];
  let named = false;
  for (const part of p.match(/[^.[\]]+|[.[\]]+/g)) {
    if (!/^[.[\]]/.test(part)) {
      out.push(part);
      named = true;
    } else {
      for (let i = 1; i < part.length; i++) if (part[i - 1] === "." && part[i] === ".") out.push("");
    }
  }
  if (p.endsWith(".")) out.push("");
  else if (!named) return null;
  return out;
}

matchers.toHaveProperty = function (received, path, ...rest) {
  if (received === null || received === undefined) throw new AssertionError(msg(hdr("toHaveProperty", this.isNot, this.promise, "path"), "Matcher error: received value must not be null nor undefined", "", "Received: " + pr(received)));
  const keys = propPath(path);
  let obj = received, found = keys !== null;
  for (const k of keys || []) {
    if (obj === null || obj === undefined || !(k in Object(obj))) {
      found = false;
      break;
    }
    obj = obj[k];
  }
  const withValue = rest.length > 0;
  const pass = found && (!withValue || equals(obj, rest[0]));
  return {
    pass,
    message: () => msg(hdr("toHaveProperty", this.isNot, this.promise, withValue ? "path, value" : "path"), "Expected path: " + pr(path),
      ...(withValue ? ["Expected value: " + (this.isNot ? "not " : "") + pr(rest[0]), (found ? "Received value: " + pr(obj) : "Unable to find property")] :
        [found ? "Received value: " + pr(obj) : "Unable to find property"])),
  };
};

function keysOf(o) {
  return isObj(o) ? Object.keys(o) : [];
}

function valuesOf(o) {
  return isObj(o) ? Object.keys(o).map(k => o[k]) : [];
}

matchers.toContainKey = function (r, k) {
  if (!isObj(r)) throw new TypeError("Expected value must be an object\nReceived: " + pr(r));
  const pass = hasOwn(r, k);
  return { pass, message: () => msg(hdr("toContainKey", this.isNot, this.promise), "Expected to " + (this.isNot ? "not " : "") + "contain: " + pr(k), "Received: " + pr(r)) };
};
matchers.toContainKeys = function (r, ks) {
  const pass = isObj(r) ? ks.every(k => hasOwn(r, k)) : ks.length === 0;
  return { pass, message: () => msg(hdr("toContainKeys", this.isNot, this.promise), "Expected to " + (this.isNot ? "not " : "") + "contain: " + pr(ks), "Received: " + pr(r)) };
};
matchers.toContainAllKeys = function (r, ks) {
  const own = keysOf(r);
  const pass = isObj(r) && own.length === ks.length && ks.every(k => own.includes(k));
  return { pass, message: () => msg(hdr("toContainAllKeys", this.isNot, this.promise), "Expected to " + (this.isNot ? "not " : "") + "contain all keys: " + pr(ks), "Received: " + pr(own)) };
};
matchers.toContainAnyKeys = function (r, ks) {
  const pass = isObj(r) && ks.some(k => hasOwn(r, k));
  return { pass, message: () => msg(hdr("toContainAnyKeys", this.isNot, this.promise), "Expected to " + (this.isNot ? "not " : "") + "contain any of the keys: " + pr(ks), "Received: " + pr(keysOf(r))) };
};
matchers.toContainValue = function (r, v) {
  const pass = valuesOf(r).some(x => equals(x, v));
  return { pass, message: () => msg(hdr("toContainValue", this.isNot, this.promise), "Expected to " + (this.isNot ? "not " : "") + "contain: " + pr(v), "Received: " + pr(r)) };
};
matchers.toContainValues = function (r, vs) {
  const own = valuesOf(r);
  const pass = isObj(r) && vs.every(v => own.some(x => equals(x, v)));
  return { pass, message: () => msg(hdr("toContainValues", this.isNot, this.promise), "Expected to " + (this.isNot ? "not " : "") + "contain: " + pr(vs), "Received: " + pr(r)) };
};
matchers.toContainAllValues = function (r, vs) {
  const own = valuesOf(r);
  const pass = isObj(r) && own.length === vs.length && vs.every(v => own.some(x => equals(x, v)));
  return { pass, message: () => msg(hdr("toContainAllValues", this.isNot, this.promise), "Expected to " + (this.isNot ? "not " : "") + "contain all values: " + pr(vs), "Received: " + pr(r)) };
};
matchers.toContainAnyValues = function (r, vs) {
  const own = valuesOf(r);
  const pass = isObj(r) && vs.some(v => own.some(x => equals(x, v)));
  return { pass, message: () => msg(hdr("toContainAnyValues", this.isNot, this.promise), "Expected to " + (this.isNot ? "not " : "") + "contain any of the following values: " + pr(vs), "Received: " + pr(r)) };
};

// toThrow: received a function (called; a function returning a rejected promise counts as one that threw, as Bun's does
// for an async function that throws before its first await, and one returning a pending promise is waited for where the matcher
// is called, the event loop run, as Bun's expect waits for it; one a test's limit comes before makes the matcher's result a
// promise, the judgment made when it settles), or the thrown value itself under rejects
function thrown(ctx, received, name) {
  if (typeof received !== "function") {
    if (ctx.promise) return { threw: true, value: received };
    throw new AssertionError(msg(hdr(name, ctx.isNot, ctx.promise), "Matcher error: received value must be a function", "", "Received: " + pr(received)));
  }
  let r;
  try {
    r = received();
  } catch (e) {
    if (e instanceof PromiseOf) runnerThen.call(e, noop, noop);
    return { threw: true, value: e };
  }
  if (r instanceof PromiseOf) {
    runnerThen.call(r, noop, noop);
    // a pending promise's own then called once, without arguments, its promise handled (Bun's call_then_if_pending), then the
    // event loop run until it settles, as Bun's toThrow waits (JSS96): pending only when a test's limit came first
    const then = host.promiseState(r) === "pending" ? r.then : undefined;
    if (typeof then === "function") {
      const d = then.call(r);
      if (d instanceof PromiseOf) runnerThen.call(d, noop, noop);
    }
    const st = host.waitFor(r);
    if (st === "pending") return { threw: false, pending: r };
    return st === "rejected" ? { threw: true, value: host.promiseResult(r) } : { threw: false, returned: r };
  }
  // a function that returns an error counts as one that threw it
  return isError(r) ? { threw: true, value: r } : { threw: false, returned: r };
}

// isRefusal: the layer's refusal, by name, of an API it does not provide (parked: the survey's §10.2): it says nothing of how that
// API fails, so it is not the error a bare toThrow(), a toThrow(Error) or a test.failing waits for
function isRefusal(e) {
  return isError(e) && e.code === "ERR_BUILTIN_NOT_PROVIDED";
}
// refusalsMet: those such a matcher or test.failing met: the report's reason says so (REFUSAL_MET), for the check to count its rows
const refusalsMet = new WeakSet();
const REFUSAL_MET = "a refusal, not the error waited for: ";

function messageOf(e) {
  if (isObj(e) && typeof e.message === "string") return e.message;
  return String(e);
}

function throwMatcher(name) {
  matchers[name] = function (received, expected) {
    const t0 = thrown(this, received, name);
    if (t0.pending) return runnerThen.call(t0.pending, () => judge.call(this, { threw: false, returned: t0.pending }, expected), e => judge.call(this, { threw: true, value: e }, expected));
    return judge.call(this, t0, expected);
  };
  function judge(t, expected) {
    // any error would do, but what was thrown is this layer's refusal of an API it does not provide: the test fails with it
    if (t.threw && !this.isNot && isRefusal(t.value) && (expected === undefined || typeof expected === "function")) {
      refusalsMet.add(t.value);
      throw t.value;
    }
    const H = hdr(name, this.isNot, this.promise, expected === undefined ? "" : "expected");
    if (expected === undefined) {
      return {
        pass: t.threw,
        message: () => !this.isNot ? msg(H, "Received function did not throw", "Received value: " + pr(t.returned)) :
          isError(t.value) ? msg(H, "Error name: " + pr(t.value.name), "Error message: " + pr(messageOf(t.value))) :
          msg(H, "Thrown value: " + pr(t.value)),
      };
    }
    let pass;
    let what;
    if (typeof expected === "string") {
      pass = t.threw && messageOf(t.value).includes(expected);
      what = "Expected substring: " + (this.isNot ? "not " : "") + pr(expected);
    } else if (expected instanceof RegExp) {
      pass = t.threw && expected.test(messageOf(t.value));
      what = "Expected pattern: " + (this.isNot ? "not " : "") + pr(expected);
    } else if (typeof expected === "function") {
      pass = t.threw && t.value instanceof expected;
      what = "Expected constructor: " + (this.isNot ? "not " : "") + (expected.name || "anonymous");
    } else if (isAsym(expected)) {
      pass = t.threw && expected.asymmetricMatch(t.value);
      what = "Expected: " + (this.isNot ? "not " : "") + pr(expected);
    } else if (isObj(expected)) {
      pass = t.threw && messageOf(t.value) === messageOf(expected) &&
        (!isError(expected) || !isObj(t.value) || expected.name === "Error" || expected.name === t.value.name);
      what = "Expected message: " + (this.isNot ? "not " : "") + pr(messageOf(expected));
    } else {
      throw new AssertionError(msg(H, "Matcher error: expected value must be a string or regular expression or class or error", "", "Expected: " + pr(expected)));
    }
    return {
      pass,
      message: () => {
        if (!t.threw) return msg(H, what, "", "Received function did not throw", "Received value: " + pr(t.returned));
        const ctor = typeof expected === "function", bare = isObj(t.value) ? !("message" in t.value) : ctor && this.isNot;
        const got = bare ? "Received value: " + pr(t.value) : "Received message: " + pr(messageOf(t.value));
        if (!ctor) return msg(H, what, got);
        return this.isNot ? msg(H, what, "", got) : msg(H, what, "Received constructor: " + ctorName(t.value), "", got);
      },
    };
  }
}
throwMatcher("toThrow");
throwMatcher("toThrowError");

// the mock matchers
function mockOf(ctx, received, name, expected = "") {
  if (!isMock(received)) {
    throw new AssertionError(msg(hdr(name, ctx.isNot, ctx.promise, expected), "Expected value must be a mock function", "Received: " + pr(received)));
  }
  return received.mock;
}

function callsText(calls) {
  return calls.map((c, i) => "  " + (i + 1) + ": " + c.map(pr).join(", ")).join("\n");
}

function invalidArgument(message) {
  const e = new TypeError(message);
  e.code = "ERR_INVALID_ARG_TYPE";
  return e;
}

// countArg: the count a matcher takes, a non-negative integer of 32 bits
function countArg(name, n) {
  if (typeof n !== "number" || n >>> 0 !== n) throw invalidArgument(name + "() requires 1 non-negative integer argument");
}

function calledMatchers(prefix) {
  matchers[prefix] = function (received, arg) {
    const m = mockOf(this, received, prefix, "");
    if (arg !== undefined) throw invalidArgument(prefix + "() must not have an argument");
    const pass = m.calls.length > 0;
    return { pass, message: () => msg(hdr(prefix, this.isNot, this.promise, ""), "Expected number of calls: " + (this.isNot ? "0" : ">= 1"), "Received number of calls: " + m.calls.length) };
  };
}
calledMatchers("toHaveBeenCalled");
calledMatchers("toBeCalled");

function calledTimes(name) {
  matchers[name] = function (received, n) {
    const m = mockOf(this, received, name);
    countArg(name, n);
    const pass = m.calls.length === n;
    return { pass, message: () => msg(hdr(name, this.isNot, this.promise), "Expected number of calls: " + (this.isNot ? "not " : "") + n, "Received number of calls: " + m.calls.length) };
  };
}
calledTimes("toHaveBeenCalledTimes");
calledTimes("toBeCalledTimes");
matchers.toHaveBeenCalledOnce = function (received) {
  const m = mockOf(this, received, "toHaveBeenCalledOnce", "");
  const pass = m.calls.length === 1;
  return { pass, message: () => msg(hdr("toHaveBeenCalledOnce", this.isNot, this.promise, ""), "Expected number of calls: " + (this.isNot ? "not " : "") + "1", "Received number of calls: " + m.calls.length) };
};

function calledWith(name, pick) {
  matchers[name] = function (received, ...args) {
    let n;
    if (pick === "nth") {
      n = args.shift();
      if (typeof n !== "number" || n < 1 || !Number.isInteger(n)) throw new AssertionError(msg(hdr(name, this.isNot, this.promise, "n, ...expected"), "Matcher error: n must be a positive integer", "", "n: " + pr(n)));
    }
    const m = mockOf(this, received, name, "...expected");
    const calls = m.calls;
    // as many arguments, trailing undefined ones counted, each equal as toEqual has it
    const sameArgs = c => c.length === args.length && args.every((x, i) => equals(c[i], x));
    let pass;
    if (pick === "any") pass = calls.some(sameArgs);
    else if (pick === "last") pass = calls.length > 0 && sameArgs(calls[calls.length - 1]);
    else pass = calls.length >= n && sameArgs(calls[n - 1]);
    return {
      pass,
      message: () => msg(hdr(name, this.isNot, this.promise, pick === "nth" ? "n, ...expected" : "...expected"), "Expected: " + (this.isNot ? "not " : "") + args.map(pr).join(", "),
        calls.length ? "Received:\n" + callsText(calls) : "Received: never called", "", "Number of calls: " + calls.length),
    };
  };
}
calledWith("toHaveBeenCalledWith", "any");
calledWith("toBeCalledWith", "any");
calledWith("toHaveBeenLastCalledWith", "last");
calledWith("lastCalledWith", "last");
calledWith("toHaveBeenNthCalledWith", "nth");
calledWith("nthCalledWith", "nth");

// returnsOf: how many of a mock's calls returned; its results are the program's to change, so each must still be one
function returnsOf(m) {
  let n = 0;
  for (let i = 0; i < m.results.length; i++) {
    const r = m.results[i];
    const type = isObj(r) ? r.type : undefined;
    if (type !== "return" && type !== "throw" && type !== "incomplete") throw new Error("Expected value must be a mock function with returns: " + pr(r));
    if (type === "return") n++;
  }
  return n;
}

matchers.toHaveReturned = function (received, arg) {
  const m = mockOf(this, received, "toHaveReturned");
  if (arg !== undefined) throw invalidArgument("toHaveReturned() must not have an argument");
  const n = returnsOf(m);
  const pass = n > 0;
  return {
    pass,
    message: () => msg(hdr("toHaveReturned", this.isNot, this.promise), "Expected number of succesful returns: " + (this.isNot ? "   0" : ">= 1"),
      "Received number of succesful returns:    " + n, "Received number of calls:                " + m.calls.length),
  };
};
matchers.toHaveReturnedTimes = function (received, times) {
  const m = mockOf(this, received, "toHaveReturnedTimes");
  countArg("toHaveReturnedTimes", times);
  const n = returnsOf(m);
  const pass = n === times;
  return { pass, message: () => msg(hdr("toHaveReturnedTimes", this.isNot, this.promise), "Expected number of succesful returns: " + (this.isNot ? "not " : "") + times, "Received number of succesful returns: " + n) };
};

function returnedWith(name, pick) {
  matchers[name] = function (received, ...args) {
    let n;
    if (pick === "nth") {
      n = args.shift();
      if (typeof n !== "number" || n < 1 || !Number.isInteger(n)) throw new AssertionError(msg(hdr(name, this.isNot, this.promise, "n, expected"), "Matcher error: n must be a positive integer", "", "n: " + pr(n)));
    }
    const m = mockOf(this, received, name);
    const rs = m.results;
    const v = args[0];
    let pass;
    if (pick === "any") return returnedWithAny.call(this, name, m, v);
    else if (pick === "last") pass = rs.length > 0 && rs[rs.length - 1].type === "return" && equals(rs[rs.length - 1].value, v);
    else pass = rs.length >= n && rs[n - 1].type === "return" && equals(rs[n - 1].value, v);
    return {
      pass,
      message: () => msg(hdr(name, this.isNot, this.promise, pick === "nth" ? "n, expected" : "expected"), "Expected: " + (this.isNot ? "not " : "") + pr(v),
        "Received:\n" + rs.map((r, i) => "  " + (i + 1) + ": " + (r.type === "return" ? pr(r.value) : "function call threw an error")).join("\n"), "", "Number of returns: " + rs.length),
    };
  };
}
// returnedWithAny: toHaveReturnedWith as Bun's to_have_returned_with: mock.results' length taken once, each result read by
// index as the comparison goes (a comparison that empties mock.results leaves the rest unread), the successful returns kept
// for the message, which prints the values as Bun.inspect does (its console formatter)
function returnedWithAny(name, m, v) {
  const rs = m.results;
  const n = rs.length;
  const values = [];
  let pass = false, errored = false;
  for (let i = 0; i < n; i++) {
    const r = rs[i];
    if (r === null || typeof r !== "object") continue;
    if (r.type === "return") {
      values.push(r.value);
      if (!pass && equals(r.value, v)) pass = true;
    } else if (r.type === "throw") errored = true;
  }
  const ins = x => (typeof Bun === "object" && typeof Bun.inspect === "function" ? Bun.inspect(x) : pr(x));
  const h = hdr(name, this.isNot, this.promise);
  const message = () => {
    if (this.isNot) return h + "\n\nExpected mock function not to have returned: " + ins(v) + "\n";
    if (n === 1 && values.length === 1) {
      if (typeof v === "string" && typeof values[0] === "string") return h + "\n\n" + diff(v, values[0]) + "\n";
      return h + "\n\nExpected: " + ins(v) + "\nReceived: " + ins(values[0]);
    }
    if (errored) {
      const lines = [];
      for (let i = 0; i < Math.min(n, rs.length); i++) {
        const r = rs[i];
        const k = String(i + 1).padStart(2);
        lines.push("           " + k + ": " + (r && r.type === "throw" ? "function call threw an error: " + ins(r.value) : ins(r && r.value)));
      }
      return h + "\n\nSome calls errored:\n\n    Expected: " + ins(v) + "\n    Received:\n" + lines.join("\n") +
        "\n\n    Number of returns: " + values.length + "\n    Number of calls:   " + n + "\n";
    }
    const lines = values.map((x, i) => "           " + String(i + 1).padStart(4) + ": " + ins(x));
    return h + "\n\n    Expected: " + ins(v) + "\n    Received:\n" + lines.join("\n") + "\n\n    Number of returns: " + values.length + "\n";
  };
  return { pass, message };
}
returnedWith("toHaveReturnedWith", "any");
returnedWith("toHaveLastReturnedWith", "last");
returnedWith("toHaveNthReturnedWith", "nth");

matchers.pass = function (_r, message) {
  if (message !== undefined && typeof message !== "string") throw new TypeError("Expected message to be a string for 'pass'.");
  return { pass: true, message: () => message || "passes by .pass() assertion" };
};
matchers.fail = function (_r, message) {
  if (message !== undefined && typeof message !== "string") throw new TypeError("Expected message to be a string for 'fail'.");
  return { pass: false, message: () => message || "fails by .fail() assertion" };
};

// the snapshot matchers: the snapshots read from the file's __snapshots__ file, a new one added to it at the file's end
// (not in CI); inline snapshots compared, never written
matchers.toMatchSnapshot = function (received, a, b) {
  let props, hint;
  if (typeof a === "string") {
    hint = a;
    if (b !== undefined) throw new AssertionError(msg(hdr("toMatchSnapshot", this.isNot, this.promise, "propertyMatchers, hint"), "Matcher error: Expected properties must be an object", "", "Expected properties: " + pr(b)));
  } else {
    props = a;
    hint = b;
  }
  if (this.isNot) throw new AssertionError("Snapshot matchers cannot be used with not");
  const r = snapshotCheck(received, props, hint, "toMatchSnapshot");
  return r;
};
matchers.toMatchInlineSnapshot = function (received, a, b) {
  let props, snap;
  // (properties, snapshot) when a second argument is given (snapshot.test.ts: toMatchInlineSnapshot("1", {}) a matcher error)
  if (typeof a === "string" && b === undefined) snap = a;
  else {
    props = a;
    snap = b;
  }
  if (this.isNot) throw new AssertionError("Snapshot matchers cannot be used with not");
  return inlineCheck(received, props, snap, "toMatchInlineSnapshot");
};
matchers.toThrowErrorMatchingSnapshot = function (received, hint) {
  const t = thrown(this, received, "toThrowErrorMatchingSnapshot");
  if (!t.threw) return { pass: false, message: () => msg(hdr("toThrowErrorMatchingSnapshot", false, this.promise, ""), "Matcher error: Received function did not throw") };
  return snapshotCheck(thrownMessage(t.value), undefined, hint, "toThrowErrorMatchingSnapshot");
};
matchers.toThrowErrorMatchingInlineSnapshot = function (received, snap) {
  const t = thrown(this, received, "toThrowErrorMatchingInlineSnapshot");
  if (!t.threw) return { pass: false, message: () => msg(hdr("toThrowErrorMatchingInlineSnapshot", false, this.promise, ""), "Matcher error: Received function did not throw") };
  return inlineCheck(thrownMessage(t.value), undefined, snap, "toThrowErrorMatchingInlineSnapshot");
};

// thrownMessage is what the error snapshots hold of a thrown value: its message property (undefined for a value that has
// none, a number, a plain object, undefined: snapshot.test.ts's .snap)
function thrownMessage(e) {
  return e === null || e === undefined ? undefined : e.message;
}

// serialize is a value as a snapshot holds it, its property matchers (checked first: toMatchObject's rule) in place
function serialize(received, props, name) {
  if (props !== undefined) {
    if (!isObj(props)) throw new AssertionError(msg(hdr(name, false, "", "properties"), "Matcher error: Expected properties must be an object", "", "Expected properties: " + pr(props)));
    if (!isObj(received)) throw new AssertionError(msg(hdr(name, false, "", "properties"), "Matcher error: received value must be an object when the matcher has properties", "", "Received: " + pr(received)));
    if (!subsetEquals(received, props)) {
      throw new AssertionError(hdr(name, false, "", "properties") + "\n\n" + diff(props, received) + "\n");
    }
    received = mergeProps(received, props);
  }
  return pf(received);
}

function mergeProps(v, props) {
  if (!isPlainObject(props) || !isObj(v)) return props;
  const out = Array.isArray(v) ? v.slice() : Object.assign(Object.create(Object.getPrototypeOf(v)), v);
  for (const k of Object.keys(props)) {
    out[k] = isAsym(props[k]) ? props[k] : mergeProps(v[k], props[k]);
  }
  return out;
}

function snapshotCheck(received, props, hint, name) {
  if (!current) throw new Error(name + "() is not available outside a test");
  const s = serialize(received, props, name).replace(/\r\n?/g, "\n");
  const base = current.snapName + (hint ? ": " + hint : "");
  const n = (file.snapCounts.get(base) || 0) + 1;
  file.snapCounts.set(base, n);
  const key = base + " " + n;
  // a snapshot file whose path is over PATH_MAX (4,096 bytes with its NUL): the test fails (snapshot.test.ts)
  if (new TextEncoder().encode(file.snapPath).length >= 4096) {
    return { pass: false, message: () => "Failed to open snapshot file for test file: " + file.guest };
  }
  const snaps = file.snapshots();
  const want = snaps.get(key);
  const got = s.includes("\n") ? "\n" + s + "\n" : s;
  file.used.set(key, got);
  if (want === undefined) {
    // a new snapshot: written at the file's end, except in CI unless -u (docs/test/snapshots.mdx; ci-restrictions.test.ts)
    if (inCI() && !runOpts.update) {
      return { pass: false, message: () => "Snapshot creation is disabled in CI environments. To override, set the environment variable CI=false.\n\nSnapshot name: " + JSON.stringify(key) + "\nReceived: " + s };
    }
    snaps.set(key, got);
    file.added.set(key, got);
    file.snapStats.added++;
    return { pass: true, message: () => "" };
  }
  const pass = want === got;
  if (pass) file.snapStats.matched++;
  else if (runOpts.update) {
    // -u: the snapshot replaced by the value
    snaps.set(key, got);
    file.snapStats.updated++;
    return { pass: true, message: () => "" };
  }
  return { pass, message: () => hdr(name, false, "", props ? "properties" : "") + "\n\n" + linesDiff(want.replace(/^\n|\n$/g, ""), s) + "\n" };
}

function linesDiff(a, b) {
  return diffLines(a.split("\n"), b.split("\n"));
}

function diffLines(a, b) {
  const n = a.length, m = b.length;
  const dp = Array.from({ length: n + 1 }, () => new Array(m + 1).fill(0));
  for (let i = n - 1; i >= 0; i--) for (let j = m - 1; j >= 0; j--) dp[i][j] = a[i] === b[j] ? dp[i + 1][j + 1] + 1 : Math.max(dp[i + 1][j], dp[i][j + 1]);
  const out = [];
  let i = 0, j = 0, minus = 0, plus = 0;
  while (i < n || j < m) {
    if (i < n && j < m && a[i] === b[j]) {
      out.push("  " + a[i]);
      i++;
      j++;
    } else if (j >= m || (i < n && dp[i + 1][j] >= dp[i][j + 1])) {
      out.push("- " + a[i++]);
      minus++;
    } else {
      out.push("+ " + b[j++]);
      plus++;
    }
  }
  return out.join("\n") + "\n\n- Expected  - " + minus + "\n+ Received  + " + plus;
}

// stripIndent is an inline snapshot's text without the indentation its first line adds (Jest's rule: the first and the last
// line blank, the first content line's indentation removed from every line that has it)
function stripIndent(s) {
  const lines = s.split("\n");
  if (lines.length <= 2 || lines[0].trim() !== "" || lines[lines.length - 1].trim() !== "") return s;
  const ind = lines[1].match(/^[ \t]*/)[0];
  const mid = lines.slice(1, -1);
  for (const l of mid) if (l !== "" && !l.startsWith(ind) && l.trim() !== "") return s;
  return mid.map(l => l.startsWith(ind) ? l.slice(ind.length) : l.trim() === "" ? "" : l).join("\n");
}

function inlineCheck(received, props, snap, name) {
  // an inline snapshot takes its number in the test's count too (snapshot.test.ts's "snapshot numbering")
  if (current && file) file.snapCounts.set(current.snapName, (file.snapCounts.get(current.snapName) || 0) + 1);
  // the file's inline snapshot calls in the order they ran: the kth is taken for the kth call site of its text (inlineSites)
  const k = file ? file.inlineCalls++ : -1;
  const s = serialize(received, props, name).replace(/\r\n?/g, "\n");
  // writing (JS11.4j): only on a `bun test` command line, whose files are the user's (the check's are Bun's tree, read-only)
  const writes = file && runOpts.files !== undefined;
  if (snap === undefined) {
    if (inCI() && !runOpts.update) {
      return { pass: false, message: () => hdr(name, false, "", "") + "\n\nInline snapshot creation is disabled in CI environments. To override, set the environment variable CI=false.\n\nReceived: " + s + "\n" };
    }
    if (!writes) {
      return { pass: false, message: () => hdr(name, false, "", "") + "\n\nThe inline snapshot is missing: Arbace's bun:test writes inline snapshots on a bun test command line alone\n" };
    }
    return inlineWrite(k, s, props, name, "added");
  }
  const want = stripIndent(String(snap));
  const pass = want === s || want === "\n" + s + "\n";
  if (pass && file) file.snapStats.matched++;
  if (!pass && runOpts.update && writes) return inlineWrite(k, s, props, name, "updated");
  return { pass, message: () => hdr(name, false, "", props ? "properties" : "") + "\n\n" + linesDiff(want, s) + "\n" };
}

// inlineWrite records an inline snapshot to write into the test file when it ends (the kth call's value): the call passes;
// a file with no call site in its text fails it (the call is in another file)
function inlineWrite(k, s, props, name, kind) {
  if (!file.inline) file.inline = { sites: inlineSites(host.readFile(file.guest) || ""), edits: [] };
  const sites = file.inline.sites;
  if (sites.length === 0) {
    return { pass: false, message: () => hdr(name, false, "", "") + "\n\nInline snapshot matchers must be called from the test file\n" };
  }
  file.inline.edits.push({ site: Math.min(k, sites.length - 1), value: s, props: props !== undefined, name });
  file.snapStats[kind]++;
  return { pass: true, message: () => "" };
}

const INLINE_NAMES = ["toMatchInlineSnapshot", "toThrowErrorMatchingInlineSnapshot"];

// inlineSites are the inline snapshot matchers' call sites in a test file's text, in its order (the position of the
// matcher's name; ok false when it is not the name itself: an escape in it, or a computed member's string), found by a
// scan of the text that skips comments, strings, templates (their substitutions scanned) and regular expressions. An
// approximation of Bun's, which knows each call's position: Arbace's engine gives a call no position, so the kth call that
// runs is taken for the kth site (a site run more than once, the last site for the calls past it).
function inlineSites(text) {
  const sites = [];
  const n = text.length;
  const idStart = c => /[A-Za-z_$\\]/.test(c) || c > "\x7f";
  const idPart = c => /[\w$\\]/.test(c) || c > "\x7f";
  const skipQuoted = (i, q) => {
    for (i++; i < n && text[i] !== q; i++) if (text[i] === "\\") i++;
    return i + 1;
  };
  // scan from i to the end, or to the } closing a substitution (depth counting), its end returned
  const scan = (i, inSub) => {
    let prev = "", depth = 0;
    while (i < n) {
      const c = text[i];
      if (c === "/" && text[i + 1] === "/") {
        const e = text.indexOf("\n", i);
        i = e < 0 ? n : e;
        continue;
      }
      if (c === "/" && text[i + 1] === "*") {
        const e = text.indexOf("*/", i + 2);
        i = e < 0 ? n : e + 2;
        continue;
      }
      if (/\s/.test(c)) {
        i++;
        continue;
      }
      if (c === '"' || c === "'") {
        const e = skipQuoted(i, c);
        // obj["toMatchInlineSnapshot"]: a site whose name is not the name itself
        if (prev === "[" && INLINE_NAMES.includes(text.slice(i + 1, e - 1))) sites.push({ pos: i, end: e, ok: false });
        i = e;
        prev = "s";
        continue;
      }
      if (c === "`") {
        for (i++; i < n && text[i] !== "`"; i++) {
          if (text[i] === "\\") i++;
          else if (text[i] === "$" && text[i + 1] === "{") i = scan(i + 2, true) - 1;
        }
        i++;
        prev = "s";
        continue;
      }
      if (c === "/" && !["id", "n", ")", "]", "s"].includes(prev)) {
        let cls = false;
        for (i++; i < n && text[i] !== "\n"; i++) {
          if (text[i] === "\\") i++;
          else if (text[i] === "[") cls = true;
          else if (text[i] === "]") cls = false;
          else if (text[i] === "/" && !cls) break;
        }
        for (i++; i < n && /\w/.test(text[i]); i++);
        prev = "s";
        continue;
      }
      if (idStart(c)) {
        const st = i;
        for (i++; i < n && idPart(text[i]); i++) if (text[i] === "\\" && text[i + 1] === "u" && text[i + 2] === "{") i = text.indexOf("}", i);
        const raw = text.slice(st, i);
        const name = raw.includes("\\") ? raw.replace(/\\u\{([0-9a-fA-F]+)\}|\\u([0-9a-fA-F]{4})/g, (_, a, b) => String.fromCodePoint(parseInt(a || b, 16))) : raw;
        if (INLINE_NAMES.includes(name)) sites.push({ pos: st, end: i, ok: raw === name });
        prev = "id";
        continue;
      }
      if (/[0-9]/.test(c)) {
        for (i++; i < n && /[\w.]/.test(text[i]); i++);
        prev = "n";
        continue;
      }
      if (inSub && c === "{") depth++;
      if (inSub && c === "}" && depth-- === 0) return i + 1;
      prev = c;
      i++;
    }
    return i;
  };
  scan(0, false);
  return sites;
}

// inlineArgs are a call's arguments from the ( after pos: each one's range (trimmed), the ( and ) positions, whether a
// trailing comma ends them; null when no ( follows
function inlineArgs(text, pos) {
  let i = pos;
  while (i < text.length && /\s/.test(text[i])) i++;
  if (text[i] !== "(") return null;
  const open = i;
  const args = [];
  let start = i + 1, depth = 0;
  for (i++; i < text.length; i++) {
    const c = text[i];
    if (c === '"' || c === "'") {
      for (i++; i < text.length && text[i] !== c; i++) if (text[i] === "\\") i++;
    } else if (c === "`") {
      let d = 0;
      for (i++; i < text.length; i++) {
        if (text[i] === "\\") i++;
        else if (text[i] === "$" && text[i + 1] === "{") d++;
        else if (text[i] === "}" && d > 0) d--;
        else if (text[i] === "`" && d === 0) break;
      }
    } else if (c === "/" && text[i + 1] === "/") i = text.indexOf("\n", i);
    else if (c === "/" && text[i + 1] === "*") i = text.indexOf("*/", i) + 1;
    else if ("([{".includes(c)) depth++;
    else if (")]}".includes(c) && depth > 0) depth--;
    else if ((c === "," || c === ")") && depth === 0) {
      args.push([start, i]);
      start = i + 1;
      if (c === ")") break;
    }
    if (i < 0) return null;
  }
  const close = i;
  const trimmed = args.map(([a, b]) => {
    while (a < b && /\s/.test(text[a])) a++;
    while (b > a && /\s/.test(text[b - 1])) b--;
    return [a, b];
  });
  let trailing = false;
  if (trimmed.length && trimmed[trimmed.length - 1][0] === trimmed[trimmed.length - 1][1]) {
    trimmed.pop();
    trailing = trimmed.length > 0;
  }
  return { open, close, args: trimmed, trailing };
}

// lineIndent is the whitespace that starts the line holding pos
function lineIndent(text, pos) {
  const ls = text.lastIndexOf("\n", pos - 1) + 1;
  return text.slice(ls).match(/^[ \t]*/)[0];
}

// inlineText is an inline snapshot's literal as Bun writes it: one line in backquotes, else its lines between a backquote
// line and a closing one, indented two more than the call's line (or as the template it replaces is indented)
function inlineText(text, value, at, old) {
  const v = snapEscape(value);
  if (!value.includes("\n")) return "`" + v + "`";
  let inner = lineIndent(text, at) + "  ", close = lineIndent(text, at);
  if (old && old.startsWith("`") && old.includes("\n")) {
    const lines = old.slice(1, -1).split("\n");
    const first = lines.slice(1).find(l => l.trim() !== "");
    if (first !== undefined) inner = first.match(/^[ \t]*/)[0];
    const last = lines[lines.length - 1];
    if (last.trim() === "") close = last;
  }
  return "`\n" + v.split("\n").map(l => (l === "" ? "" : inner + l)).join("\n") + "\n" + close + "`";
}

// writeInline writes the file's inline snapshots into its text: one edit a site (a site's calls all of one value), each
// site's call's arguments read (no spread, at most two, the snapshot a string literal), no edit inside another's call;
// an error reported between tests, the file left as it was
async function writeInline(f) {
  const fail = m => {
    throw new Error("Failed to update inline snapshot: " + m);
  };
  try {
    const text = host.readFile(f.guest) || "";
    const { sites, edits } = f.inline;
    const bySite = new Map();
    for (const e of edits) {
      const prev = bySite.get(e.site);
      if (prev && prev.value !== e.value) fail("Multiple inline snapshots on the same line must all have the same value");
      bySite.set(e.site, e);
    }
    const order = [...bySite.keys()].sort((a, b) => sites[a].pos - sites[b].pos);
    const calls = order.map(si => {
      const site = sites[si];
      const e = bySite.get(si);
      if (!site.ok) fail("Could not find '" + e.name + "' here");
      const call = inlineArgs(text, site.end + (text[site.end] === "]" ? 1 : 0));
      if (!call) fail("Could not find '" + e.name + "' here");
      return { site, e, call };
    });
    for (const a of calls) {
      for (const b of calls) if (a !== b && b.site.pos > a.call.open && b.site.pos < a.call.close) fail("Did not advance.");
    }
    const out = [];
    for (const { e, call } of calls) {
      const { args, close, trailing } = call;
      if (args.some(([a, b]) => text.startsWith("...", a))) fail("Spread is not allowed");
      if (args.length > 2) fail("Snapshot expects at most two arguments");
      const idx = e.props ? 1 : 0;
      if (args.length > idx) {
        const [a, b] = args[idx];
        const lit = text.slice(a, b);
        if (!/^(?:"(?:[^"\\\n]|\\.)*"|'(?:[^'\\\n]|\\.)*'|`(?:[^`\\$]|\\.|\$(?!\{))*`)$/s.test(lit)) fail("Argument must be a string literal");
        out.push({ start: a, end: b, text: inlineText(text, e.value, a, lit) });
      } else if (idx === 0) {
        out.push({ start: close, end: close, text: inlineText(text, e.value, close) });
      } else {
        out.push({ start: close, end: close, text: (trailing ? " " : ", ") + inlineText(text, e.value, close) });
      }
    }
    out.sort((a, b) => a.start - b.start);
    let res = text;
    for (let i = out.length - 1; i >= 0; i--) res = res.slice(0, out[i].start) + out[i].text + res.slice(out[i].end);
    if (res !== text) {
      const fs = await import("node:fs");
      fs.writeFileSync(f.guest, res);
    }
  } catch (e) {
    f.snapStats.added = 0;
    report(["(unhandled error between tests)"], "fail", reasonOf(e), e);
  }
}

// SNAP_HEADER is a snapshot file's first line, as Bun writes it
const SNAP_HEADER = "// Bun Snapshot v1, https://bun.sh/docs/test/snapshots\n";

// snapEscape is a key or a value inside a template literal of the file (a backslash, a backquote and ${ escaped)
function snapEscape(s) {
  return s.replace(/\\/g, "\\\\").replace(/`/g, "\\`").replace(/\$\{/g, "\\${");
}

// writeSnapshots appends the file's new snapshots to its __snapshots__ file (made, with its directory, when missing); a
// failure to write is the file's error
async function writeSnapshots(f) {
  try {
    const fs = await import("node:fs");
    const old = host.readFile(f.snapPath);
    // -u: the file made again from the snapshots the run checked, in their order (the others dropped)
    const update = runOpts.update && f.used.size > 0;
    let text = old === undefined || update ? SNAP_HEADER : old.endsWith("\n") ? old : old + "\n";
    for (const [k, v] of update ? f.used : f.added) text += "\nexports[`" + snapEscape(k) + "`] = `" + snapEscape(v) + "`;\n";
    fs.mkdirSync(f.snapPath.slice(0, f.snapPath.lastIndexOf("/")), { recursive: true });
    fs.writeFileSync(f.snapPath, text);
  } catch (e) {
    report(["(unhandled error between tests)"], "fail", "Failed to write the snapshot file " + f.snapPath + ": " + reasonOf(e));
  }
}

// parseSnapshots is a __snapshots__ file's exports: `exports[\`KEY\`] = \`VALUE\`;`, a backslash escaping the next character
function parseSnapshots(text) {
  const out = new Map();
  let i = 0;
  const tpl = () => {
    let s = "";
    for (; i < text.length; i++) {
      const c = text[i];
      if (c === "\\") {
        s += text[++i];
        continue;
      }
      if (c === "`") {
        i++;
        return s;
      }
      s += c;
    }
    return null;
  };
  for (;;) {
    const at = text.indexOf("exports[`", i);
    if (at < 0) break;
    i = at + 9;
    const key = tpl();
    if (key === null) break;
    const eq = text.indexOf("`", i);
    if (eq < 0) break;
    i = eq + 1;
    const val = tpl();
    if (val === null) break;
    out.set(key, val);
  }
  return out;
}

// --------------------------------------------------------------------------------------------------------- expect

const matcherProtoCache = new Map();

// customMatchers are the names expect.extend gave: a custom matcher's result is checked and its failure worded as Bun's (runCustom)
const customMatchers = new Set();
const noop = () => {};

// customResult is what a custom matcher gave, a promise of it waited for where the matcher is called, as Bun waits: {value}, or
// {pending} when it waits for a timer or I/O, which the caller must await here
function customResult(name, res) {
  if (!(res instanceof PromiseOf)) return { value: res };
  runnerThen.call(res, noop, noop);
  const st = host.settle(res);
  if (st === "pending") return { pending: res };
  const value = host.promiseResult(res);
  if (st === "rejected") {
    // the reason is shown, not carried: the error is the matcher's own
    try {
      console.error(value);
    } catch {}
    throw new Error("Matcher `" + name + "` returned a promise that rejected");
  }
  return { value };
}

// customVerdict checks a custom matcher's result: {pass, message}, the message a string, a function or absent
function customVerdict(name, r) {
  const pass = isObj(r) ? r.pass : undefined;
  const message = pass === undefined ? undefined : r.message;
  if (pass === undefined || (message !== undefined && typeof message !== "string" && typeof message !== "function")) {
    const e = new Error("Unexpected return from matcher function `" + name + "`.\nMatcher functions should return an object in the following format:\n  {message?: string | function, pass: boolean}\n'" + pr(r) + "' was returned");
    e.name = "InvalidMatcherError";
    throw e;
  }
  return { pass: !!pass, message };
}

// customParams are the parameters a custom matcher's source names after the received value, for its failure's signature (the text
// between its first parenthesis and the next closing one, as Bun reads it)
function customParams(fn) {
  const src = Function.prototype.toString.call(fn);
  const open = src.indexOf("("), close = open < 0 ? -1 : src.indexOf(")", open);
  if (close < 0 || src.includes("[native code]")) return "...args";
  return src.slice(open + 1, close).split(",").slice(1).map((p, i) => p.trim() || "arg" + i).join(", ");
}

function runCustom(key, fn, ctx, received, args) {
  assertionCount++;
  const rec = current;
  if (current) current.assertions++;
  const name = typeof fn.name === "string" ? fn.name : key;
  const finish = r => {
    const { pass, message } = customVerdict(name, r);
    if (pass !== ctx.isNot) return;
    const m = message === undefined ? "No message was specified for this matcher." : typeof message === "function" ? String(message()) : message;
    throw new AssertionError(hdr(name, false, "", customParams(fn)) + "\n\n" + m);
  };
  const res = customResult(name, fn.call(ctx, received, ...args));
  if (!res.pending) {
    finish(res.value);
    return undefined;
  }
  const p = runnerThen.call(res.pending, finish, () => {
    throw new Error("Matcher `" + name + "` returned a promise that rejected");
  });
  if (!ctx.promise && rec) {
    (rec.pendingAsserts ??= []).push(p);
    p.catch(noop);
  }
  return p;
}

// labelled is a failure's message under expect(value, label)'s label, which stands in the signature's place
function labelled(m, label) {
  const at = m.indexOf("\n\n");
  return label === "" ? m : label + (at < 0 ? "\n\n" + m : m.slice(at));
}

// judged runs a matcher's function, again once the promise of a matcher inside its equality settles (Waiting): a promise of the
// result then
function judged(fn, ctx, received, args) {
  try {
    return fn.call(ctx, received, ...args);
  } catch (e) {
    if (!(e instanceof Waiting)) throw e;
    const again = () => judged(fn, ctx, received, args);
    return runnerThen.call(e.promise, again, again);
  }
}

function runMatcher(name, fn, ctx, received, args, customMessage) {
  if (customMatchers.has(name)) return runCustom(name, fn, ctx, received, args);
  assertionCount++;
  const rec = current;
  if (current) current.assertions++;
  const res = judged(fn, ctx, received, args);
  const finish = r => {
    if (r.pass === ctx.isNot) {
      let m = typeof r.message === "function" ? r.message() : r.message;
      if (m === undefined) m = "No message was specified for this matcher.";
      m = labelled(m, customMessage);
      // a message that cannot be allocated under the synthetic allocation limit (bun:internal-for-testing's
      // setSyntheticAllocationLimitForTesting, the global's symbol; the string's own bytes and its 16-byte header at least the
      // limit) is Bun's fallback, an Error (error-message-string-length-limit.test.ts)
      const limit = globalThis[Symbol.for("arbace.syntheticAllocationLimit")];
      if (typeof limit === "number" && m.length + 16 >= limit) throw new Error("The error message exceeds the maximum string length");
      throw new AssertionError(m);
    }
  };
  if (isPromiseLike(res)) {
    const p = res.then(finish);
    // Bun's toThrow of a function that returns a promise waits for it (waitForPromise) and judges it at the call, inside its
    // own test: an assertion not awaited is judged by its test's end, before its afterEach hooks (fetch.test.ts's AbortError)
    if (!ctx.promise && rec) {
      (rec.pendingAsserts ??= []).push(p);
      p.catch(() => {});
    }
    return p;
  }
  finish(res);
  return undefined;
}

// Expect is what expect(value) gives: the matchers are its prototype's methods (addMatcher), made once and not for each call
class Expect {
  #received;
  #isNot;
  #promise;
  #message;
  #madeIn; // the test file that ran when expect() was called
  constructor(received, isNot, promise, customMessage, madeIn) {
    this.#received = received;
    this.#isNot = isNot;
    this.#promise = promise;
    this.#message = customMessage;
    this.#madeIn = madeIn;
  }
  // `not` toggles, as many times as it is read (Bun's expect().not.not)
  get not() {
    return new Expect(this.#received, !this.#isNot, this.#promise, this.#message, this.#madeIn);
  }
  get resolves() {
    if (this.#promise === "rejects") throw new Error("Cannot chain .resolves() after .rejects()");
    return new Expect(this.#received, this.#isNot, "resolves", this.#message, this.#madeIn);
  }
  get rejects() {
    if (this.#promise === "resolves") throw new Error("Cannot chain .rejects() after .resolves()");
    return new Expect(this.#received, this.#isNot, "rejects", this.#message, this.#madeIn);
  }
  static run(self, name, fn, args) {
    if (!isObj(self) || !(#received in self)) {
      const e = new TypeError("Expected this to be instanceof Expect");
      e.code = "ERR_INVALID_THIS";
      throw e;
    }
    // an expect() kept from a test file that ended has no test whose snapshot it could be (cross-file-safety)
    if (self.#madeIn !== file && (name === "toMatchSnapshot" || name === "toThrowErrorMatchingSnapshot")) {
      throw new Error("Snapshot matchers cannot be used outside of a test");
    }
    const received = self.#received, promise = self.#promise, customMessage = self.#message;
    const ctx = matcherContext(self.#isNot, promise);
    if (!promise) return runMatcher(name, fn, ctx, received, args, customMessage);
    // a promise the jobs and ticks settle is waited for here, as Bun waits, and the matcher gives undefined; one that waits for a
    // timer or I/O gives a promise of the verdict
    const p = settle(received, promise, name, customMessage);
    if (!(p instanceof PromiseOf)) return runMatcher(name, fn, ctx, p.value, args, customMessage);
    const rec = current;
    const r = runnerThen.call(p, v => runMatcher(name, fn, ctx, v, args, customMessage));
    if (rec) {
      (rec.pendingAsserts ??= []).push(r);
      runnerThen.call(r, noop, noop);
    }
    return r;
  }
}
const runExpect = Expect.run;
delete Expect.run;

function addMatcher(name, fn) {
  matchers[name] = fn;
  Object.defineProperty(Expect.prototype, name, {
    value: { [name](...args) {
      return runExpect(this, name, fn, args);
    } }[name],
    writable: true, enumerable: true, configurable: true,
  });
}
for (const name of Object.keys(matchers)) addMatcher(name, matchers[name]);

// settle is the value resolves or rejects applies a matcher to, {value}: the promise (or a function's returned promise) waited for
// in place, or a promise of the value when it waits for a timer or I/O
function settle(received, promise, name, customMessage) {
  let p = received;
  if (typeof p === "function") p = p();
  const fail = (...lines) => {
    throw new AssertionError(labelled(msg(hdr(name, false, promise), ...lines), customMessage));
  };
  if (!isPromiseLike(p)) {
    assertionCount++;
    if (current) current.assertions++;
    fail("Matcher error: received value must be a promise or a function returning a promise", "", "Received: " + pr(received));
  }
  const resolved = v => (promise === "rejects" ? fail("Received promise resolved instead of rejected", "Resolved to value: " + pr(v)) : v);
  const rejected = e => (promise === "resolves" ? fail("Received promise rejected instead of resolved", "Rejected to value: " + pr(e)) : e);
  if (!(p instanceof PromiseOf)) p = resolvedWith(p);
  runnerThen.call(p, noop, noop);
  const st = host.settle(p);
  if (st === "pending") {
    // the promise's own then, once (a subclass's)
    const q = p.then(resolved, rejected);
    return q instanceof PromiseOf ? q : resolvedWith(q);
  }
  return { value: (st === "rejected" ? rejected : resolved)(host.promiseResult(p)) };
}

// expect(value, label): the label a string, or an object's whose toString is its own; another value is no label
function expect(received, label) {
  const l = typeof label === "string" ? label : isObj(label) && typeof label.toString === "function" && label.toString !== Object.prototype.toString ? String(label) : "";
  return new Expect(received, false, "", l, file);
}

// asymmetric: the asymmetric matchers of expect, expect.not (inverse) and their resolvesTo and rejectsTo (promise), on o; a custom
// matcher of expect.extend is put on each
const asymmetric = [];
function asymmetricOn(o, inverse, promise) {
  asymmetric.push({ o, inverse, promise });
  return Object.assign(o, {
    any: c => new AnyM(c, inverse, promise),
    anything: () => new AnythingM(undefined, inverse, promise),
    arrayContaining: a => new ArrayContainingM(a, inverse, promise),
    objectContaining: x => new ObjectContainingM(x, inverse, promise),
    stringContaining: s => new StringContainingM(s, inverse, promise),
    stringMatching: s => new StringMatchingM(s, inverse, promise),
    closeTo: (n, d) => new CloseToM(n, d, inverse, promise),
  }, promise ? {} : { resolvesTo: asymmetricOn({}, inverse, "resolves"), rejectsTo: asymmetricOn({}, inverse, "rejects") });
}
asymmetricOn(expect, false, "");
expect.not = asymmetricOn({}, true, "");
expect.extend = function (obj) {
  if (!isObj(obj)) throw new TypeError("expect.extend: matchers must be an object");
  // the object's own names and those it inherits (a prototype's, a class's methods)
  const names = new Set();
  for (let o = obj; o && o !== Object.prototype && o !== Function.prototype; o = getPrototypeOf(o)) {
    for (const name of Object.getOwnPropertyNames(o)) if (o === obj || name !== "constructor") names.add(name);
  }
  for (const name of names) {
    const fn = obj[name];
    if (typeof fn !== "function") throw new TypeError("expect.extend: `" + name + "` is not a valid matcher. Must be a function, is \"" + (fn === null ? "null" : typeof fn) + "\"");
    customMatchers.add(name);
    addMatcher(name, fn);
    for (const { o, inverse, promise } of asymmetric) o[name] = (...args) => new CustomM(name, fn, args, inverse, promise);
  }
};
expect.addEqualityTesters = function (ts) {
  if (!Array.isArray(ts)) throw new TypeError("expect.addEqualityTesters: testers must be an array");
  customTesters.push(...ts);
};
expect.assertions = n => {
  if (!current) throw new Error("expect.assertions() must be called inside a test");
  current.expectAssertions = n;
};
expect.hasAssertions = () => {
  if (!current) throw new Error("expect.hasAssertions() must be called inside a test");
  current.hasAssertions = true;
};
// UnreachableError is expect.unreachable's error (Bun's name for it)
class UnreachableError extends Error {
  constructor(m) {
    super(m);
    this.name = "UnreachableError";
  }
}
expect.unreachable = m => {
  if (isError(m)) throw m;
  throw new UnreachableError(m === undefined ? "reached unreachable code" : String(m));
};
expect.getState = () => ({ assertionCalls: assertionCount, currentTestName: current ? current.fullName : undefined, expand: false, testPath: file ? file.guest : undefined });
expect.setState = () => {};

// expectTypeOf: a no-op at run time, as Bun's (every member and call answers itself)
const typeOfProxy = new Proxy(function () {}, {
  get: (_t, k) => (k === Symbol.toPrimitive ? () => "expectTypeOf" : typeOfProxy),
  apply: () => typeOfProxy,
});
function expectTypeOf() {
  return typeOfProxy;
}

// --------------------------------------------------------------------------------------------------------------- mocks

// A mock function is a function whose prototype is mockProto (Bun's Mock.prototype, over Function.prototype): its state is
// kept here by function, so a method taken off it and called on something else is refused (ERR_INVALID_THIS).
// The state: what a call does (impl, after the queued once), its name, its record (mock), and for a spy what puts the
// original back. An implementation is {k: "call" | "value" | "this" | "reject", v}.
const mockStates = new WeakMap();
const allMocks = new Set();
const activeSpies = new Set();
const isMock = f => typeof f === "function" && mockStates.has(f);
let mockOrder = 0;
// taken before a test can patch them
const { defineProperty, getOwnPropertyDescriptor, getPrototypeOf } = Object;
const PromiseOf = Promise, resolvedWith = Promise.resolve.bind(Promise), rejectedWith = Promise.reject.bind(Promise);

// mockRecordProto is a record's prototype (fn.mock's): lastCall is read off the record it is asked of
const mockRecordProto = {};
defineProperty(mockRecordProto, "lastCall", {
  get: function lastCall() {
    const calls = isObj(this) ? this.calls : undefined;
    return Array.isArray(calls) && calls.length > 0 ? calls[calls.length - 1] : undefined;
  },
  enumerable: true, configurable: false,
});
function newRecord() {
  const r = Object.create(mockRecordProto);
  for (const k of ["calls", "contexts", "instances", "results", "invocationCallOrder"]) {
    defineProperty(r, k, { value: [], writable: false, enumerable: true, configurable: false });
  }
  return r;
}

function stateOf(f) {
  const st = typeof f === "function" ? mockStates.get(f) : undefined;
  if (st) return st;
  const e = new TypeError("Expected this to be instanceof Mock");
  e.code = "ERR_INVALID_THIS";
  throw e;
}

function setMockName(f, st, name) {
  st.name = name;
  defineProperty(f, "name", { value: name, writable: false, enumerable: false, configurable: true });
}

// copyNameAndLength gives a mock its implementation's name and length (what a getter of its length throws is the caller's)
function copyNameAndLength(f, st, impl) {
  let name = "";
  if (isMock(impl)) {
    name = String(impl.name);
  } else {
    const d = getOwnPropertyDescriptor(impl, "name");
    if (d && typeof d.value === "string") name = d.value;
    const length = impl.length;
    if (typeof length === "number") defineProperty(f, "length", { value: length, writable: false, enumerable: false, configurable: true });
  }
  setMockName(f, st, name);
}

const callOf = fn => (fn ? { k: "call", v: fn } : { k: "value", v: undefined });

function clearMock(st) {
  st.record = undefined;
}
function resetMock(st) {
  clearMock(st);
  st.impl = undefined;
  st.once = [];
}
function restoreMock(st) {
  resetMock(st);
  const back = st.restore;
  st.restore = undefined;
  if (back) back();
}

// mockProto's members: each method checks its receiver and, but for the readers, answers it
const mockProto = Object.create(Function.prototype);
{
  const method = (name, fn) => defineProperty(mockProto, name, { value: fn, writable: false, enumerable: true, configurable: false });
  const chain = (name, fn) => method(name, { [name](...args) {
    fn(stateOf(this), ...args);
    return this;
  } }[name]);
  const always = (name, make) => chain(name, (st, v) => {
    st.impl = make(v);
  });
  const once = (name, make) => chain(name, (st, v) => {
    st.once.push(make(v));
  });
  defineProperty(mockProto, "mock", {
    get: function mock() {
      const st = stateOf(this);
      return (st.record ??= newRecord());
    },
    enumerable: true, configurable: false,
  });
  method("getMockImplementation", function getMockImplementation() {
    const st = stateOf(this), im = st.once.length ? st.once[0] : st.impl;
    return im && im.k === "call" ? im.v : undefined;
  });
  method("getMockName", function getMockName() {
    return stateOf(this).name;
  });
  chain("mockClear", clearMock);
  chain("mockReset", resetMock);
  chain("mockRestore", restoreMock);
  always("mockImplementation", callOf);
  once("mockImplementationOnce", callOf);
  always("mockReturnValue", v => ({ k: "value", v }));
  once("mockReturnValueOnce", v => ({ k: "value", v }));
  always("mockReturnThis", () => ({ k: "this" }));
  // the value is wrapped in a promise here, once: every call gives that promise
  always("mockResolvedValue", v => ({ k: "value", v: resolvedWith(v) }));
  once("mockResolvedValueOnce", v => ({ k: "value", v: resolvedWith(v) }));
  // a rejected one is made by each call, so a mock never called leaves no unhandled rejection
  always("mockRejectedValue", v => ({ k: "reject", v }));
  once("mockRejectedValueOnce", v => ({ k: "reject", v }));
  // an empty name leaves the mock's as it is
  method("mockName", function mockName(name) {
    const st = stateOf(this);
    if (name) setMockName(this, st, String(name));
    return this;
  });
  // withImplementation(fn, callback): fn is the implementation while the callback runs, and until the promise it returns
  // settles; the implementations queued before wait meanwhile
  method("withImplementation", function withImplementation(fn, callback) {
    const st = stateOf(this);
    if (typeof callback !== "function") throw new TypeError("Expected mock implementation to be callable");
    const { impl, once: queued } = st;
    const back = () => {
      st.impl = impl;
      st.once = queued;
    };
    st.impl = { k: "call", v: fn };
    st.once = [];
    let r;
    try {
      r = callback();
    } catch (e) {
      back();
      throw e;
    }
    if (r instanceof PromiseOf) {
      runnerThen.call(r, back, back);
      return r;
    }
    back();
    return undefined;
  });
  defineProperty(mockProto, "_isMockFunction", { value: true, writable: true, enumerable: true, configurable: true });
  defineProperty(mockProto, Symbol.dispose, { value: mockProto.mockRestore, writable: true, enumerable: false, configurable: true });
  defineProperty(mockProto, Symbol.toStringTag, { value: "Mock", writable: false, enumerable: false, configurable: true });
}

// newMock is a mock function that does nothing yet
function newMock() {
  const st = { impl: undefined, once: [], name: "mockedFunction", record: undefined, restore: undefined };
  const f = function (...args) {
    const m = (st.record ??= newRecord());
    m.calls.push(args);
    m.contexts.push(this);
    if (new.target) m.instances.push(this);
    m.invocationCallOrder.push(++mockOrder);
    const im = st.once.length ? st.once.shift() : st.impl;
    const ret = v => {
      m.results.push({ type: "return", value: v });
      return v;
    };
    switch (im ? im.k : "value") {
      case "value":
        return ret(im ? im.v : undefined);
      case "this":
        return ret(this);
      case "reject":
        return ret(rejectedWith(im.v));
    }
    if (typeof im.v !== "function") throw new TypeError("Expected mock implementation to be callable");
    const at = m.results.push({ type: "incomplete", value: undefined }) - 1;
    let v;
    try {
      v = new.target ? Reflect.construct(im.v, args, new.target) : im.v.apply(this, args);
    } catch (e) {
      m.results[at] = { type: "throw", value: e };
      throw e;
    }
    m.results[at] = { type: "return", value: v };
    return v;
  };
  // its own name and length are its implementation's (Function.prototype's without one)
  delete f.name;
  delete f.length;
  Object.setPrototypeOf(f, mockProto);
  mockStates.set(f, st);
  return { f, st };
}

// mock(fn), jest.fn and vi.fn; a value that is not a function is what the mock returns
function mock(...given) {
  const { f, st } = newMock();
  if (given.length > 0 && typeof given[0] === "function") {
    copyNameAndLength(f, st, given[0]);
    st.impl = { k: "call", v: given[0] };
  } else {
    if (given.length > 0) st.impl = { k: "value", v: given[0] };
    setMockName(f, st, "mockConstructor");
  }
  allMocks.add(f);
  return f;
}

// spyOn(target, key): a function is replaced by a mock that calls it; another value (a missing property's undefined) by an
// accessor whose getter and setter are both the mock, which gives the value. mockRestore writes the original back as a data
// property of the target, with the attributes it was found with.
function spyOn(...given) {
  const [obj, k] = given;
  if (given.length < 2 || !isObj(obj)) throw new Error("spyOn(target, prop) expects a target object and a property key");
  const key = typeof k === "symbol" ? k : typeof k === "object" || typeof k === "function" ? Reflect.ownKeys({ [k]: 0 })[0] : String(k);
  if (host.isWasmObject(obj)) throw new TypeError("spyOn(target, prop) does not support WebAssembly GC objects");
  let d, owner = obj;
  while (owner && !(d = getOwnPropertyDescriptor(owner, key))) owner = getPrototypeOf(owner);
  let original;
  if (d && "value" in d) {
    original = d.value;
  } else if (d) {
    // Bun refuses an accessor; some of its own objects' data properties (Bun's, the process's) are the host's getters here, so a
    // getter of the host's is read and spied on as the value it gives
    if (isMock(d.get) || !d.get || !Function.prototype.toString.call(d.get).includes("[native code]")) {
      throw new Error("spyOn(target, prop) does not support accessor properties yet");
    }
    original = d.get.call(obj);
  }
  if (isMock(original)) return original;
  const { f, st } = newMock();
  const isFn = typeof original === "function";
  const attrs = { enumerable: d ? d.enumerable : true, configurable: d ? d.configurable : true };
  const data = value => ({ value, writable: d && "value" in d ? d.writable : true, ...attrs });
  if (isFn) copyNameAndLength(f, st, original);
  st.impl = isFn ? { k: "call", v: original } : { k: "value", v: original };
  // a module namespace's export: its live binding set, as Bun's spyOn does (the module's importers see the spy)
  if (tagOf(obj) === "Module" && d && host.setExport(obj, key, f)) {
    st.restore = () => host.setExport(obj, key, original);
  } else {
    if (isFn) {
      defineProperty(obj, key, data(f));
    } else {
      if (key === "prototype" && typeof obj === "function") throw new Error("Cannot spy on the `prototype` property because it is not a function");
      defineProperty(obj, key, { get: f, set: f, ...attrs });
    }
    st.restore = () => defineProperty(obj, key, data(original));
  }
  allMocks.add(f);
  activeSpies.add(f);
  return f;
}

// mock.module(spec, factory): undefined, or a promise when the factory's promise is still pending and the module is loaded
// (docs/test/mocks.mdx); the arguments checked before anything is resolved
mock.module = (spec, factory) => {
  if (typeof spec !== "string") throw new TypeError("mock(module, fn) requires a module name string");
  if (typeof factory !== "function") throw new TypeError("mock(module, fn) requires a function");
  return host.mockModule(spec, file ? file.guest : "/", factory);
};
// mock.restore restores every spy made since the last one, as its mockRestore does; a mock that is no spy keeps what it does
mock.restore = () => {
  const spies = [...activeSpies];
  activeSpies.clear();
  for (const f of spies) restoreMock(stateOf(f));
};
mock.clearAllMocks = () => {
  for (const f of allMocks) clearMock(stateOf(f));
};
mock.resetAllMocks = () => {
  for (const f of allMocks) resetMock(stateOf(f));
};

// ------------------------------------------------------------------------------------------------ fake timers (JS10.14)
// jest.useFakeTimers and vi.useFakeTimers, as Bun's documentation describes them (docs/test/time.mdx): the timers a test sets go to a
// clock of its own (the host's, fake.go), which starts at 0 and which only advanceTimersByTime, advanceTimersToNextTimer,
// runAllTimers and runOnlyPendingTimers move (each callback run at its time, in order); Date, performance.now and process.hrtime
// follow it; useRealTimers drops them and puts the real clock back. setTimeout has a property `clock` meanwhile, by which other
// libraries know. The runner's own time limits are the host's (ownTimeout), which no test's clock holds.
// The runner's own promise plumbing keeps the original Promise.resolve and then (taken before any test runs): a test that patches
// Promise.prototype.then does not see the runner wait on it (Bun's runner is native and calls no JavaScript then)
const runnerPromiseResolve = Promise.resolve.bind(Promise), runnerThen = Promise.prototype.then;
const runnerWait = (r, ok, bad) => runnerThen.call(runnerPromiseResolve(r), ok, bad);

function needFake() {
  if (!host.fakeActive()) throw new Error("Fake timers are not active. Call useFakeTimers() first.");
}

const fakeTimersApi = {
  useFakeTimers(opts) {
    let now;
    if (opts !== undefined && typeof opts !== "string") {
      if (!isObj(opts)) throw invalidArgument("useFakeTimers() expects an options object");
      now = opts.now;
      if (now !== undefined) {
        if (now instanceof Date) now = now.getTime();
        else if (typeof now !== "number") throw invalidArgument("'now' must be a number or Date");
        if (!Number.isFinite(now)) throw invalidArgument("'now' must be a finite number or a valid Date");
      }
    }
    // a setTimeout that takes no property (frozen, a WebAssembly object) goes without
    const marked = globalThis.setTimeout;
    if (isObj(marked) && !host.isWasmObject(marked)) Reflect.defineProperty(marked, "clock", { value: true, writable: true, enumerable: true, configurable: true });
    host.fakeStart(now);
    return this;
  },
  useRealTimers() {
    host.fakeStop();
    const marked = globalThis.setTimeout;
    if (isObj(marked) && !host.isWasmObject(marked)) Reflect.deleteProperty(marked, "clock");
    return this;
  },
  advanceTimersByTime(ms) {
    needFake();
    if (typeof ms !== "number") throw invalidArgument("advanceTimersByTime() expects a number of milliseconds");
    if (!(ms >= 0 && ms <= 4294967295)) {
      throw invalidArgument("advanceTimersByTime() ms is out of range. It must be >= 0 and <= 4294967295. Received " + (Number.isFinite(ms) ? ms.toFixed(0) : ms !== ms ? "NaN" : ms < 0 ? "-inf" : "inf"));
    }
    host.fakeAdvance(ms);
    return this;
  },
  advanceTimersToNextTimer() {
    needFake();
    host.fakeNext();
    return this;
  },
  runAllTimers() {
    needFake();
    host.fakeAll();
    return this;
  },
  runOnlyPendingTimers() {
    needFake();
    host.fakePending();
    return this;
  },
  getTimerCount() {
    needFake();
    return host.fakeCount();
  },
  clearAllTimers() {
    needFake();
    host.fakeClear();
    return this;
  },
  isFakeTimers: () => host.fakeActive(),
};

function notProvided(name) {
  return () => {
    throw new Error(name + " is not provided by Arbace's bun:test yet");
  };
}

const jest = {
  fn: mock,
  spyOn,
  mock: (spec, factory) => mock.module(spec, factory),
  restoreAllMocks: mock.restore,
  clearAllMocks: mock.clearAllMocks,
  resetAllMocks: mock.resetAllMocks,
  isMockFunction: isMock,
  setTimeout: ms => {
    defaultTimeout = ms;
  },
  // the chainable calls return their receiver: jest called as a method, undefined called bare (a module's strict this)
  setSystemTime(t) {
    setSystemTime(t);
    return this;
  },
  now: () => Date.now(),
  ...fakeTimersApi,
  requireActual: notProvided("jest.requireActual"),
};
const vi = {
  fn: mock,
  spyOn,
  mock: jest.mock,
  module: jest.mock,
  restoreAllMocks: jest.restoreAllMocks,
  clearAllMocks: jest.clearAllMocks,
  resetAllMocks: jest.resetAllMocks,
  isMockFunction: isMock,
  setSystemTime: jest.setSystemTime,
  useFakeTimers: jest.useFakeTimers,
  useRealTimers: jest.useRealTimers,
  advanceTimersByTime: jest.advanceTimersByTime,
  advanceTimersToNextTimer: jest.advanceTimersToNextTimer,
  runAllTimers: jest.runAllTimers,
  runOnlyPendingTimers: jest.runOnlyPendingTimers,
  getTimerCount: jest.getTimerCount,
  clearAllTimers: jest.clearAllTimers,
  isFakeTimers: jest.isFakeTimers,
};

// setSystemTime(time): what Date gives from now on, a number or a Date; anything else, or no time, its clock again
function setSystemTime(t) {
  const ms = t instanceof Date ? t.getTime() : typeof t === "number" ? t : NaN;
  if (ms === Infinity || ms === -Infinity) throw invalidArgument("setSystemTime() expects a finite number or a Date");
  host.setSystemTime(ms);
}

// ------------------------------------------------------------------------------------------------ collecting tests

function newScope(name, parent, mode) {
  return {
    kind: "describe", name, parent, mode, children: [], only: false, failing: false,
    hooks: { beforeAll: [], beforeEach: [], afterEach: [], afterAll: [] },
  };
}

let collecting = null; // the scope tests are added to

function labelOf(l) {
  if (typeof l === "function") return l.name || "";
  if (l === undefined) return "";
  return String(l);
}

// modifiers: { mode: "run"|"skip"|"todo", only, failing }
// inCI: Bun's CI environment (docs/test/runtime-behavior.mdx's detection; ci-restrictions.test.ts): CI or GITHUB_ACTIONS set to
// a value other than "false" or "0", and CI not set to "false" (the override)
// (on a `bun test` command line the environment as the run began, before a --preload file changed it: Bun reads it at its
// start, and Bun's own repository's preload, test/preload.ts, sets CI; elsewhere process.env when asked)
let ciAtStart;
function inCI() {
  if (runOpts.files !== undefined && ciAtStart !== undefined) return ciAtStart;
  return inCINow();
}

function inCINow() {
  const env = (globalThis.process && globalThis.process.env) || {};
  const on = v => typeof v === "string" && v !== "" && v !== "false" && v !== "0";
  if (env.CI === "false" || env.CI === "0") return false;
  return on(env.CI) || on(env.GITHUB_ACTIONS);
}

const ONLY_IN_CI = ".only is disabled in CI environments to prevent accidentally skipping tests. To override, set the environment variable CI=false.";

// OUTSIDE is Bun's error for a test, a describe or a hook registered outside `bun test` (bun_test.test.ts)
const OUTSIDE = what => "Cannot use " + what + " outside of the test runner. Run \"bun test\" to run tests.";

function addTest(mods, label, a, b) {
  // test.failing needs a test function, unlike test.todo (test-failing.test.ts): checked before where it is called
  if (mods.failing && typeof a !== "function" && typeof b !== "function") throw new TypeError("test.failing expects a function as the second argument");
  if (mods.only && inCI()) throw new Error(ONLY_IN_CI);
  if (current && !collecting) throw new Error("Cannot call test() inside a test. Call it outside the test instead.");
  if (!file) throw new Error(OUTSIDE("test"));
  if (file.preload) throw new Error("Cannot use test during preload.");
  let fn = a, opts = b;
  if (typeof a !== "function" && (typeof b === "function")) {
    fn = b;
    opts = a;
  }
  if (typeof opts === "number") opts = { timeout: opts };
  opts = opts || {};
  // test-retry-repeats-basic-fixture.ts: a test retries or repeats, not both
  if (opts.retry && opts.repeats) throw new Error("Cannot set both retry and repeats");
  let mode = mods.mode;
  if (fn === undefined && mode === "run") mode = "todo";
  if (fn !== undefined && typeof fn !== "function") throw new TypeError("test() expects second argument to be a function");
  const scope = collecting || file.root;
  scope.children.push({
    kind: "test", name: labelOf(label), fn, mode, only: mods.only, failing: mods.failing, parent: scope,
    concurrent: mods.concurrent,
    timeout: opts.timeout, retry: opts.retry || 0, repeats: opts.repeats || 0, args: mods.args,
  });
  if (mods.only) markOnly(scope);
}

function markOnly(scope) {
  file.hasOnly = true;
  for (let s = scope; s; s = s.parent) s.onlyInside = true;
}

function addDescribe(mods, label, fn) {
  if (typeof label === "function" && fn === undefined) {
    fn = label;
    label = fn.name;
  }
  if (!file) throw new Error(OUTSIDE("describe"));
  if (file.preload) throw new Error("Cannot use describe during preload.");
  // an unnamed function for a label (describe.test.ts): Bun's error, the file not loading
  if (typeof label === "function" && typeof fn === "function" && !label.name) {
    throw new Error("describe() expects first argument to be a named class, named function, number, or string");
  }
  if (mods.only && inCI()) throw new Error(ONLY_IN_CI);
  if (current && !collecting) throw new Error("Cannot call describe() inside a test. Call it outside the test instead.");
  const parent = collecting || file.root;
  const s = newScope(labelOf(label), parent, mods.mode);
  s.only = mods.only;
  s.failing = mods.failing;
  s.concurrent = mods.concurrent;
  parent.children.push(s);
  if (mods.only) markOnly(parent);
  if (typeof fn !== "function") {
    if (s.mode === "run") s.mode = "todo";
    return;
  }
  // Bun runs no describe callback here: it queues them (collection.rs), and collectDescribes runs them once the file has loaded
  file.queued.push({ scope: s, parent, fn, args: mods.args });
}

// collectDescribes: the describe callbacks run as Bun runs them (collection.rs's step): one at a time, each scope's in the order
// they were declared and after its parent's callback has ended, an async one waited for with its scope still the one that tests,
// hooks and describes are added to, so what it declares after an await is its own. A callback that throws (or rejects) fails its
// scope, and the callbacks queued in it are not run
async function collectDescribes() {
  const stack = [];
  const take = () => { while (file.queued.length) stack.push(file.queued.pop()); };
  take();
  while (stack.length) {
    const d = stack.pop();
    if (d.parent.failed) continue;
    collecting = d.scope;
    try {
      const r = d.args ? d.fn(...d.args) : d.fn();
      if (isPromiseLike(r)) await new Promise((ok, bad) => { runnerWait(r, ok, bad); });
    } catch (e) {
      d.scope.failed = true;
      d.scope.error = e;
    }
    collecting = null;
    take();
  }
}

function eachName(fmt, row, index) {
  const args = Array.isArray(row) ? row.slice() : [row];
  let s = String(fmt);
  if (!Array.isArray(row) && isObj(row)) {
    s = s.replace(/\$([A-Za-z_$][\w$]*(?:\.[A-Za-z_$][\w$]*)*)/g, (whole, p) => {
      let v = row;
      for (const k of p.split(".")) {
        if (!isObj(v) || !(k in v)) return whole;
        v = v[k];
      }
      return typeof v === "string" ? v : inspect(v, 0, false);
    });
  }
  let i = 0;
  s = s.replace(/%([sdifjop#%])/g, (_m, c) => {
    if (c === "%") return "%";
    if (c === "#") return String(index);
    if (i >= args.length) return "%" + c;
    const v = args[i++];
    switch (c) {
      case "s": return typeof v === "string" ? v : inspect(v, 0, false);
      case "d": return typeof v === "bigint" ? v + "n" : isObj(v) ? "NaN" : pfNum(Number(v));
      case "i": return typeof v === "bigint" ? v + "n" : isObj(v) ? "NaN" : pfNum(Math.trunc(Number(v)));
      case "f": return pfNum(parseFloat(v));
      case "j": try {
        return JSON.stringify(v) ?? "undefined";
      } catch {
        return "[Circular]";
      }
      case "o": case "p": return inspect(v, 0, false);
    }
    return "";
  });
  return s;
}

function makeTestFn(mods) {
  const f = (label, a, b) => {
    if (mods.each) {
      const table = mods.each;
      table.forEach((row, i) => {
        const args = Array.isArray(row) ? row : [row];
        let fn = a, opts = b;
        if (typeof a !== "function" && typeof b === "function") {
          fn = b;
          opts = a;
        }
        const wrapped = fn === undefined ? undefined : function (done) {
          return fn.length > args.length ? fn(...args, done) : fn(...args);
        };
        if (wrapped) Object.defineProperty(wrapped, "length", { value: fn.length > args.length ? 1 : 0 });
        addTest({ ...mods, each: undefined }, eachName(label, row, i), wrapped, opts);
      });
      return undefined;
    }
    addTest(mods, label, a, b);
    return undefined;
  };
  defineModifiers(f, mods, makeTestFn, true);
  return f;
}

function makeDescribeFn(mods) {
  const f = (label, fn) => {
    if (mods.each) {
      mods.each.forEach((row, i) => {
        const args = Array.isArray(row) ? row : [row];
        addDescribe({ ...mods, each: undefined, args }, eachName(label, row, i), fn);
      });
      return undefined;
    }
    addDescribe(mods, label, fn);
    return undefined;
  };
  defineModifiers(f, mods, makeDescribeFn, false);
  return f;
}

function defineModifiers(f, mods, make, isTest) {
  // a modifier is made once and kept (it.failing is test.failing: test-failing.test.ts)
  const lazy = (name, m) => {
    let made;
    Object.defineProperty(f, name, { get: () => made || (made = make({ ...mods, ...m })), configurable: true });
  };
  const cond = (name, fn) => Object.defineProperty(f, name, { value: c => make({ ...mods, ...fn(c) }), configurable: true });
  lazy("only", { only: true });
  lazy("skip", { mode: "skip" });
  lazy("todo", { mode: mods.mode === "skip" ? "skip" : "todo" });
  lazy("concurrent", { concurrent: true });
  lazy("serial", { concurrent: false });
  lazy("failing", { failing: true });
  cond("if", c => (c ? {} : { mode: "skip" }));
  cond("skipIf", c => (c ? { mode: "skip" } : {}));
  cond("todoIf", c => (c ? { mode: mods.mode === "skip" ? "skip" : "todo" } : {}));
  cond("failingIf", c => (c ? { failing: true } : {}));
  cond("concurrentIf", c => (c ? { concurrent: true } : {}));
  cond("serialIf", c => (c ? { concurrent: false } : {}));
  Object.defineProperty(f, "each", {
    value: table => {
      if (!Array.isArray(table) && !(isObj(table) && typeof table[Symbol.iterator] === "function")) {
        throw new TypeError((isTest ? "test" : "describe") + ".each() expects an array or an iterable, got " + pr(table));
      }
      return make({ ...mods, each: Array.from(table) });
    },
    configurable: true,
  });
}

const RUN = { mode: "run", only: false, failing: false };
const test = makeTestFn(RUN);
const describe = makeDescribeFn(RUN);
const xtest = makeTestFn({ ...RUN, mode: "skip" });
const xdescribe = makeDescribeFn({ ...RUN, mode: "skip" });

function hook(kind) {
  return (fn, opts) => {
    if (typeof fn !== "function") throw new TypeError(kind + "() expects a function as the first argument");
    if (!file) throw new Error(OUTSIDE(kind + "()"));
    if (file.preload) {
      runHooks0[kind].push({ fn, timeout: typeof opts === "number" ? opts : opts && opts.timeout });
      return;
    }
    const timeout = typeof opts === "number" ? opts : opts && opts.timeout;
    if (current && !collecting) {
      // afterAll inside a test runs when the test's body ends, before its afterEach hooks (Bun 1.4.5's order)
      if (kind === "afterAll") {
        current.afterBody.push(fn);
        return;
      }
      throw new Error("Cannot call " + kind + "() inside a test. Call it outside the test instead.");
    }
    (collecting || file.root).hooks[kind].push({ fn, timeout });
  };
}
const beforeAll = hook("beforeAll");
const beforeEach = hook("beforeEach");
const afterEach = hook("afterEach");
const afterAll = hook("afterAll");

function onTestFinished(fn) {
  if (!current) throw new Error("onTestFinished() must be called inside a test");
  if (current.concurrent) {
    throw new Error("Cannot call onTestFinished() here. It cannot be called inside a concurrent test. Use test.serial or remove test.concurrent.");
  }
  current.finished.push(fn);
}

function setDefaultTimeout(ms) {
  if (typeof ms !== "number") throw new TypeError("setDefaultTimeout() expects a number");
  defaultTimeout = ms;
}

// ------------------------------------------------------------------------------------------------------- running

class TimeoutError extends Error {
  constructor(ms, what) {
    super(what + " timed out after " + ms + "ms");
    this.name = "TimeoutError";
  }
}

// the running callbacks' stops (an uncaught error, a stall): one at a time but for test.concurrent's groups; stopCurrent the
// latest's
const stoppers = [];
let stopCurrent = null;

// the zombie process killer (Bun's docs, docs/test, "Zombie process killer"; JS11.4d): the processes a test or hook spawned with
// Bun.spawn and left running when it times out are killed, so they do not run on beside the tests after it
let spawnedNow = null;
{
  const B = globalThis.Bun;
  const d = B ? Object.getOwnPropertyDescriptor(B, "spawn") : undefined;
  if (d && typeof d.value === "function" && d.configurable) {
    const orig = d.value;
    const wrapped = {
      spawn(...a) {
        const p = Reflect.apply(orig, this, a);
        if (spawnedNow !== null) spawnedNow.push(p);
        return p;
      },
    }.spawn;
    Object.defineProperty(wrapped, "length", { value: orig.length, configurable: true });
    Object.defineProperty(B, "spawn", { ...d, value: wrapped });
  }
}

function killSpawned(list) {
  for (const p of list) {
    try {
      if (p && p.exitCode === null && p.signalCode === null && !p.killed) p.kill();
    } catch {}
  }
}

// runTicksNow: the next-tick queue drained as the callback returns to the runner (Bun calls a test or a hook from native code,
// and the end of that call drains process.nextTick's queue before the microtasks), each callback's exception uncaught (the
// running test's failure: test-test.test.ts, "test async exceptions fail tests")
function runTicksNow() {
  if (typeof host.runTicks !== "function") return;
  for (const e of host.runTicks()) api.uncaught(e);
}

// call runs fn (a test body or a hook) to its end: its returned promise, or its done callback when it takes one; bounded
// by the timeout on the layer's clock (0 or Infinity: none); an error uncaught meanwhile fails it. It resolves with undefined, or with what
// PAST_LIMIT says of it when Bun's accounting had ended it before (the host's ownPast, of a run with shared limits alone)
const PAST_LIMIT = "past Bun's limit: ";
function pastLimit(timer, ms, what) {
  const p = timer === undefined || host.ownPast === undefined ? undefined : host.ownPast(timer, ms);
  return p && PAST_LIMIT + what + " passed in " + p[0] + " ms of its " + ms + " ms, " + p[1] + " ms its own share of what the tests beside it computed too";
}
function call(fn, args, ms, what, park) {
  return new Promise((resolve, reject) => {
    let timer;
    let settled = false;
    const spawned = [];
    spawnedNow = spawned;
    const finish = (err, failed) => {
      if (settled) return;
      settled = true;
      const past = failed ? undefined : pastLimit(timer, ms, what);
      if (timer !== undefined) host.ownClear(timer);
      const i = stoppers.indexOf(stop);
      if (i >= 0) stoppers.splice(i, 1);
      stopCurrent = stoppers.length ? stoppers[stoppers.length - 1] : null;
      if (spawnedNow === spawned) spawnedNow = null;
      if (err instanceof TimeoutError) killSpawned(spawned);
      if (failed) reject(err);
      else resolve(past);
    };
    const stop = e => finish(e, true);
    // a hook's: an error uncaught while it runs is not the hook's (Bun reports it as an error between tests and the hook
    // goes on: test-test.test.ts, "unhandled errors between tests are reported")
    stop.hook = what !== "this test";
    stoppers.push(stop);
    stopCurrent = stop;
    if (ms > 0 && ms !== Infinity) timer = host.ownTimeout(() => finish(new TimeoutError(ms, what), true), ms);
    try {
      if (fn.length > args.length) {
        const done = err => {
          if (err !== undefined && err !== null && err !== false) finish(err, true);
          else finish(undefined, false);
        };
        const r = fn(...args, done);
        runTicksNow();
        if (park && !settled) park();
        if (isPromiseLike(r)) runnerWait(r, undefined, e => finish(e, true));
      } else {
        const r = fn(...args);
        runTicksNow();
        if (park && isPromiseLike(r) && !(r instanceof Promise && host.promiseState(r) !== "pending")) park();
        if (isPromiseLike(r)) runnerWait(r, () => finish(undefined, false), e => finish(e === undefined ? new Error("Promise rejected with undefined") : e, true));
        else finish(undefined, false);
      }
    } catch (e) {
      finish(e, true);
    }
  });
}

// printOf: an error as Bun's test reporter prints it (the host's error printer: the source lines around its first frame, a
// caret, "error: " and the message, the frames); an expect() failure printed as an Error with its message, "" when the error
// has no frame to show or the host prints none
function printOf(e) {
  if (typeof host.errorPrint !== "function" || !isError(e)) return "";
  try {
    const s = e instanceof AssertionError ? host.errorPrint(e, "Error", typeof e.message === "string" ? plain(e.message) : "") : host.errorPrint(e);
    return typeof s === "string" ? s : "";
  } catch {
    return "";
  }
}

// reasonOf: an error's line in the report; an error whose properties throw as they are read is reported by what can be read
// (Bun prints what it can and goes on: failure-skip.test.ts)
function reasonOf(e) {
  try {
    return (refusalsMet.has(e) ? REFUSAL_MET : "") + reasonOf1(e);
  } catch {
    let name = "Error";
    try {
      if (typeof e.name === "string") name = e.name;
    } catch {}
    return name + ": (its message threw while it was read)";
  }
}

function reasonOf1(e) {
  if (isError(e)) {
    const m = typeof e.message === "string" ? e.message : "";
    if (e instanceof AssertionError) return plain(m);
    const name = typeof e.name === "string" ? e.name : "Error";
    let s = name === "Error" ? m : name + ": " + m;
    if (typeof e.code === "string") s += " (" + e.code + ")";
    return s;
  }
  // a thrown string is printed as itself, as Bun prints it (test-test.test.ts: "error: ##123##")
  if (typeof e === "string") return e;
  try {
    return "thrown: " + pr(e);
  } catch {
    return "thrown: a value";
  }
}

function esc(s) {
  return String(s).replace(/\\/g, "\\\\").replace(/\t/g, "\\t").replace(/\r/g, "\\r").replace(/\n/g, "\\n");
}

const MAX_REASON = 1000;

// report writes a row of the report; for a `bun test` command line's reporter, a failure's error (err) also as Bun prints it
// (its source lines, its message and its stack: printOf) in a fourth field, which the corpus check's report never has
function report(path, verdict, reason, err) {
  let id = file.display + path.map(p => " > " + esc(p)).join("");
  const n = (file.ids.get(id) || 0) + 1;
  file.ids.set(id, n);
  if (n > 1) id += " #" + n;
  let r = esc(reason || "");
  if (r.length > MAX_REASON) r = r.slice(0, MAX_REASON) + "...";
  const printed = verdict === "fail" && arguments.length > 3 && runOpts.files !== undefined ? printOf(err) : "";
  host.report(id + "\t" + verdict + "\t" + r + (printed ? "\t" + esc(printed) : ""));
  file.counts[verdict]++;
  // --bail: the run stops at its Nth failure (a test's, a file's load), the reporter told by the row PATH > (bail)
  if (verdict === "fail" && runOpts.bail > 0 && !bailed && path[0] !== "(unhandled error between tests)" && ++failures >= runOpts.bail) {
    bailed = true;
    host.report(file.display + " > (bail)\tfail\t" + failures);
  }
}

function namesOf(node) {
  const out = [];
  for (let s = node; s && s.parent; s = s.parent) out.unshift(s.name);
  return out;
}

// effective: a test's mode in its scopes (skip wins over todo), only and failing inherited
// (an only inside an only: the nearest one decides, and a describe.only with another only inside runs that one alone,
// only-inside-only.test.ts); a test -t's pattern does not match is "filtered": neither run nor reported
function effective(t) {
  let mode = t.mode, failing = t.failing, near = t.only ? t : null;
  for (let s = t.parent; s; s = s.parent) {
    if (s.mode === "skip") mode = "skip";
    else if (s.mode === "todo" && mode !== "skip") mode = "todo";
    failing = failing || s.failing;
    if (!near && s.only) near = s;
  }
  const only = near !== null && (near === t || !near.onlyInside);
  if ((file.hasOnly || runOpts.only) && !only) mode = "skip";
  if (runOpts.namePattern !== undefined) {
    let re;
    try {
      re = new RegExp(runOpts.namePattern);
    } catch {
      re = null;
    }
    const full = namesOf(t.parent).concat([t.name]).join(" ");
    if (re && !re.test(full)) mode = "filtered";
  }
  return { mode, failing };
}

function hasTests(scope) {
  return scope.children.some(c => c.kind === "test" || hasTests(c));
}

// runs: the test runs (a todo one with a body under --todo too)
function runs(t) {
  const m = effective(t).mode;
  return m === "run" || (m === "todo" && runOpts.todo && typeof t.fn === "function");
}

function runsIn(scope) {
  for (const c of scope.children) {
    if (c.kind === "test" ? runs(c) : runsIn(c)) return true;
  }
  return false;
}

function allTests(scope, out = []) {
  for (const c of scope.children) {
    if (c.kind === "test") out.push(c);
    else allTests(c, out);
  }
  return out;
}

async function runHooks(list, what, park) {
  let past;
  for (const h of list) {
    // (the call first: `past ??= await call(...)` would not call the hooks after the first one past its limit)
    const p = await call(h.fn, [], h.timeout ?? defaultTimeout, what, park);
    past ??= p;
  }
  return past;
}

// reportDescribeErrors: a describe whose callback threw is, in Bun, an error between tests (collection.rs's
// handle_uncaught_exception: the scope `failed`, the error printed under "# Unhandled error between tests", counted in the
// summary's `N error(s)`, the exit status 1), and nothing of the scope runs or is reported: not the tests and hooks it
// registered before the throw, not the describes nested in it (their callbacks are not even called, in Bun; order.rs's
// enter_describe skips a failed scope). One row an error, in the order the scopes were declared: the outermost scope's alone
function reportDescribeErrors(scope) {
  for (const c of scope.children) {
    if (c.kind !== "describe") continue;
    if (c.failed) report(["(unhandled error between tests)"], "fail", reasonOf(c.error), c.error);
    else reportDescribeErrors(c);
  }
}

async function runScope(scope, failure) {
  if (scope.failed) return;
  // a scope with no test at all still runs its beforeAll and afterAll hooks (test-test.test.ts's "should run beforeAll() &
  // afterAll() even without tests"); one whose tests are all skipped does not
  if (bailed) return;
  const live = !failure && (runsIn(scope) || (!hasTests(scope) && !file.hasOnly && !runOpts.only));
  let afterAllNeeded = false;
  if (live && scope.hooks.beforeAll.length) {
    try {
      afterAllNeeded = true;
      await runHooks(scope.hooks.beforeAll, "beforeAll hook");
    } catch (e) {
      failure = "beforeAll hook failed: " + reasonOf(e);
    }
  } else if (live) afterAllNeeded = true;
  const kids = scope.children;
  for (let i = 0; i < kids.length; i++) {
    const c = kids[i];
    // Bun groups consecutive concurrent tests across describe boundaries (concurrent.test.ts: [5,6,7,8]): the tests of a
    // describe whose own tests are all concurrent and which has no beforeAll or afterAll join the group of the tests around it
    const flat = failure ? null : concurrentTests(c);
    if (flat !== null && i + 1 < kids.length && concurrentTests(kids[i + 1]) !== null) {
      const group = flat.slice();
      let j = i + 1;
      while (j < kids.length) {
        const more = concurrentTests(kids[j]);
        if (more === null) break;
        group.push(...more);
        j++;
      }
      await runConcurrent(group, failure);
      i = j - 1;
    } else if (c.kind === "describe") await runScope(c, failure);
    else await runTest(c, failure);
  }
  if (afterAllNeeded && scope.hooks.afterAll.length) {
    try {
      await runHooks(scope.hooks.afterAll, "afterAll hook");
    } catch (e) {
      report(namesOf(scope).concat(["(afterAll)"]), "fail", reasonOf(e), e);
    }
  }
}

// concurrentTests: a concurrent test, or the tests of a describe that has no failing callback, beforeAll or afterAll and whose
// every child is such; else null
function concurrentTests(c) {
  if (c.kind === "test") return isConcurrent(c) ? [c] : null;
  if (c.error || c.hooks.beforeAll.length || c.hooks.afterAll.length || !c.children.length) return null;
  const out = [];
  for (const k of c.children) {
    const t = concurrentTests(k);
    if (t === null) return null;
    out.push(...t);
  }
  return out;
}

function eachHooks(t, kind) {
  const chain = [];
  for (let s = t.parent; s; s = s.parent) chain.unshift(s);
  chain.unshift({ hooks: runHooks0 }); // the run's own (--preload), outermost
  if (kind === "afterEach") chain.reverse();
  const out = [];
  for (const s of chain) {
    const hs = s.hooks[kind];
    // Bun's order (docs/test/lifecycle.mdx, failure-skip.test.ts): a scope's hooks in the order registered, afterEach's
    // scopes from the innermost out
    out.push(...hs);
  }
  return out;
}

async function runTest(t, failure, emit = report, park) {
  const path = namesOf(t.parent).concat([t.name]);
  const eff = effective(t);
  if (bailed || eff.mode === "filtered") return;
  if (eff.mode === "skip") return emit(path, "skip", "");
  if (eff.mode === "todo" && !(runOpts.todo && typeof t.fn === "function")) return emit(path, "todo", "");
  if (failure) return emit(path, "fail", failure);
  if (eff.mode === "todo") {
    // --todo: the todo test's body run once; its failure shown as the todo's, its pass a failure
    const e = await runOnce(t, path, park);
    if (e === undefined) return emit(path, "fail", "this test is marked as todo but passes. Remove `.todo` or check that test is correct.");
    return emit(path, "todo", reasonOf(e));
  }
  const attempts = 1 + (t.retry || runOpts.retry || 0);
  const runs = runOpts.rerunEach > 0 ? runOpts.rerunEach : 1 + (t.repeats || 0);
  let err, tries = 1;
  t.past = undefined;
  for (let r = 0; r < runs; r++) {
    for (let a = 0; a < attempts; a++) {
      // a retry or a repeat counts its snapshots from 0 again, every name's (Bun's Execution.reset_sequence, Jest's)
      if (r > 0 || a > 0) file.snapCounts.clear();
      err = await runOnce(t, path, park);
      tries = a + 1;
      if (err === undefined) break;
    }
    if (err !== undefined) break;
  }
  if (eff.failing) {
    if (err === undefined) return emit(path, "fail", "this test is marked as failing but it passed. Remove `.failing` if tested behavior now works");
    if (isRefusal(err)) {
      refusalsMet.add(err);
      return emit(path, "fail", reasonOf(err), err);
    }
    return emit(path, "pass", "");
  }
  if (err !== undefined) return emit(path, "fail", reasonOf(err), err);
  if (t.past !== undefined) return emit(path, "fail", t.past);
  // a pass after retries: its attempt for the reporter of a `bun test` command line (Bun's "(attempt N)")
  emit(path, "pass", tries > 1 && runOpts.files !== undefined ? "(attempt " + tries + ")" : "");
}

// running: the tests running, test.concurrent's groups more than one; current is the latest begun of those that run (an
// approximation: an await's continuation does not carry its test, so a concurrent test's expect after an await may count
// toward another's assertions)
const running = [];

// MAX_CONCURRENCY: how many of a group of concurrent tests run at once, Bun's default (docs/test/index.mdx's
// --max-concurrency, "The default value is 20")
const MAX_CONCURRENCY = 20;

// runConcurrent runs a group of consecutive concurrent tests at once (docs/test/index.mdx's test.concurrent: they run in
// parallel with each other, a plain test after them alone), at most MAX_CONCURRENCY at a time: each begins once the one
// before it waits (a hook or its body returned a pending promise or took a done callback) or ended, so that synchronous ones
// run one after another, hooks and all (concurrent_immediate.test.ts); their rows reported in the order declared once the
// group ends
async function runConcurrent(group, failure) {
  const out = group.map(() => []);
  const active = new Set();
  const all = [];
  for (let i = 0; i < group.length; i++) {
    const max = runOpts.maxConcurrency === undefined ? MAX_CONCURRENCY : runOpts.maxConcurrency > 0 ? runOpts.maxConcurrency : Infinity;
    while (active.size >= max) await Promise.race(active);
    let parked;
    const waits = new Promise(r => (parked = r));
    let once = false;
    const park = () => {
      if (!once) {
        once = true;
        parked();
      }
    };
    const done = runTest(group[i], failure, (...a) => out[i].push(a), park).finally(() => active.delete(done));
    active.add(done);
    all.push(done);
    await Promise.race([waits, done]);
  }
  await Promise.all(all);
  for (const rows of out) for (const a of rows) report(...a);
}

// runOnce is one run of a test with its hooks: its first error, else undefined
// isConcurrent: the test or its nearest scope that says so is concurrent
function isConcurrent(t) {
  for (let n = t; n; n = n.parent) if (n.concurrent !== undefined) return n.concurrent;
  return !!runOpts.concurrent; // --concurrent: every test not serial
}

async function runOnce(t, path, park) {
  const rec = {
    fullName: path.join(" "), snapName: path.join(" "), assertions: 0, expectAssertions: undefined, hasAssertions: false,
    finished: [], afterBody: [], errors: [], concurrent: isConcurrent(t),
  };
  current = rec;
  running.push(rec);
  let err;
  const ms = t.timeout ?? defaultTimeout;
  try {
    const before = await runHooks(eachHooks(t, "beforeEach"), "beforeEach hook", park);
    const body = await call(t.fn, [], ms, "this test", park);
    t.past ??= before ?? body;
  } catch (e) {
    err = e;
  }
  if (rec.pendingAsserts !== undefined && err === undefined) {
    // the assertions on promises that the test did not await: each judged here, the first failure the test's
    for (const p of rec.pendingAsserts) {
      // made while tests ran at once it may be another test's, which waits for it itself
      if (rec.concurrent && host.promiseWaits(p) > 1) continue;
      try {
        await new Promise((resolve, reject) => {
          const timer = ms > 0 && ms !== Infinity ? host.ownTimeout(() => reject(new TimeoutError(ms, "this test")), ms) : undefined;
          p.then(
            v => {
              t.past ??= pastLimit(timer, ms, "this test");
              if (timer !== undefined) host.ownClear(timer);
              resolve(v);
            },
            e => {
              if (timer !== undefined) host.ownClear(timer);
              reject(e);
            },
          );
        });
      } catch (e) {
        if (err === undefined) err = e;
      }
    }
  }
  for (const f of rec.afterBody) {
    try {
      await call(f, [], ms, "afterAll hook");
    } catch (e) {
      if (err === undefined) err = e;
    }
  }
  try {
    const after = await runHooks(eachHooks(t, "afterEach"), "afterEach hook", park);
    t.past ??= after;
  } catch (e) {
    if (err === undefined) err = e;
  }
  for (const f of rec.finished) {
    try {
      await call(f, [], ms, "onTestFinished hook");
    } catch (e) {
      if (err === undefined) err = e;
    }
  }
  if (err === undefined && rec.errors.length) err = rec.errors[0];
  if (err === undefined && rec.expectAssertions !== undefined && rec.assertions !== rec.expectAssertions) {
    err = new AssertionError(msg("expect.assertions(" + rec.expectAssertions + ")", "Expected " + rec.expectAssertions + " assertion" + (rec.expectAssertions === 1 ? "" : "s") + " to be called but received " + rec.assertions + " assertion call" + (rec.assertions === 1 ? "" : "s") + "."));
  }
  if (err === undefined && rec.hasAssertions && rec.assertions === 0) {
    err = new AssertionError(msg("expect.hasAssertions()", "Expected at least one assertion to be called but received none."));
  }
  running.splice(running.indexOf(rec), 1);
  current = running.length ? running[running.length - 1] : null;
  return err;
}

// ---------------------------------------------------------------------------------------------- the host's entry points

let globalsInstalled = false;

function installGlobals() {
  if (globalsInstalled) return;
  globalsInstalled = true;
  const g = globalThis;
  const set = (k, v) => Object.defineProperty(g, k, { value: v, writable: true, configurable: true, enumerable: false });
  set("describe", describe);
  set("test", test);
  set("it", test);
  set("xdescribe", xdescribe);
  set("xtest", xtest);
  set("xit", xtest);
  set("expect", expect);
  set("beforeAll", beforeAll);
  set("beforeEach", beforeEach);
  set("afterAll", afterAll);
  set("afterEach", afterEach);
  set("onTestFinished", onTestFinished);
  set("jest", jest);
  set("vi", vi);
  set("mock", mock);
  set("spyOn", spyOn);
  set("expectTypeOf", expectTypeOf);
  set("setDefaultTimeout", setDefaultTimeout);
}

const api = {
  // deepMatch(subset, value): Bun.deepMatch, toMatchObject's rule (the value holds every key of the subset, equal by it)
  deepMatch(subset, value) {
    return subsetEquals(value, subset);
  },
  // beginFile(display, guest, timeout): a new file's collection begins (the report's PATH display; guest its path)
  beginFile(display, guest, timeout) {
    installGlobals();
    runOpts = globalThis[Symbol.for("arbace.bun.test")] || {};
    if (ciAtStart === undefined && runOpts.files !== undefined) ciAtStart = inCINow();
    host.mockWaits(); // a previous file's tests' pending mock.module calls hold up no later file
    if (typeof timeout === "number" && timeout > 0) defaultTimeout = timeout;
    const dir = guest.slice(0, guest.lastIndexOf("/"));
    const base = guest.slice(guest.lastIndexOf("/") + 1);
    let snaps;
    file = {
      preload: (runOpts.preload || []).includes(guest),
      display, guest, root: newScope("", null, "run"), hasOnly: false, queued: [], ids: new Map(),
      counts: { pass: 0, fail: 0, skip: 0, todo: 0 }, snapPath: dir + "/__snapshots__/" + base + ".snap", added: new Map(),
      used: new Map(), snapStats: { added: 0, updated: 0, matched: 0 }, inlineCalls: 0, inline: null,
      // a snapshot's number counts the calls under its name in the whole file, so a second test of one name goes on from the
      // first's (Bun's Snapshots.counts, src/runtime/test_runner/snapshot.rs; queue 695)
      snapCounts: new Map(),
      snapshots: () => {
        if (!snaps) {
          const t = host.readFile(dir + "/__snapshots__/" + base + ".snap");
          snaps = t === undefined ? new Map() : parseSnapshots(t);
        }
        return snaps;
      },
    };
    collecting = null;
    current = null;
  },
  // runFile(loadError, loaded): the file's tests run (none when its load failed); its counts. A --preload file runs no test
  // (its hooks are the run's own); after the run's last test file, the run's afterAll hooks. A preload that did not load
  // (JS11.4n): its error kept, the options told (preloadFailed, and unloaded, preloadFailedFile), no line of its own
  async runFile(loadError, loaded) {
    if (file.preload) {
      if (!loaded && !preloadFailed) {
        preloadFailed = true;
        preloadError = loadError;
        runOpts.preloadFailed = true;
        runOpts.unloaded = preloadFailedFile;
      }
      return file.counts;
    }
    try {
      if (bailed) return file.counts;
      if (!loaded) {
        report(["(load)"], "fail", reasonOf(loadError));
        // the tests it had declared by then, those of its describes too, each a failing row (Bun names none of them)
        await collectDescribes();
        for (const t of allTests(file.root)) report(namesOf(t.parent).concat([t.name]), "fail", "the file did not load: " + reasonOf(loadError));
        return file.counts;
      }
      report(["(load)"], "pass", "");
      // the file's top-level mock.module calls whose factories are pending: its tests start once each has patched, failed or
      // been replaced (docs/test/mocks.mdx)
      for (const p of host.mockWaits()) await p;
      await collectDescribes();
      reportDescribeErrors(file.root);
      if (!runStarted) {
        runStarted = true;
        try {
          await runHooks(runHooks0.beforeAll, "beforeAll hook");
        } catch (e) {
          report(["(unhandled error between tests)"], "fail", reasonOf(e), e);
        }
      }
      await runScope(file.root, undefined);
      if (file.inline && file.inline.edits.length) await writeInline(file);
      // -u after --bail stopped the run: the old file kept
      if ((file.added.size || (runOpts.update && file.used.size)) && !(runOpts.update && bailed)) await writeSnapshots(file);
      // a `bun test` command line's reporter: the file's snapshots, added, updated and matched
      const st = file.snapStats;
      if (runOpts.files !== undefined && st.added + st.updated + st.matched > 0) host.report(file.display + " > (snapshots)\tpass\t" + st.added + " " + st.updated + " " + st.matched);
      return file.counts;
    } finally {
      if (++filesRun === runOpts.files && runStarted && runHooks0.afterAll.length) {
        try {
          await runHooks(runHooks0.afterAll, "afterAll hook");
        } catch (e) {
          report(["(unhandled error between tests)"], "fail", reasonOf(e), e);
        }
      }
    }
  },
  // uncaught(err): an error no one caught (a timer's callback, a rejection no one handled) fails the running test, else
  // the file's line for errors between tests
  uncaught(err) {
    if (stopCurrent && stopCurrent.hook) {
      if (file) report(["(unhandled error between tests)"], "fail", reasonOf(err), err);
      return;
    }
    if (stopCurrent) {
      stopCurrent(err);
      return;
    }
    if (current) {
      current.errors.push(err);
      return;
    }
    if (file) report(["(unhandled error between tests)"], "fail", reasonOf(err), err);
  },
  // stall(): the event loop has nothing left to run while a callback waits: it fails
  stall() {
    if (stoppers.length) {
      for (const stop of stoppers.slice()) stop(new Error("the event loop has nothing left to run while this test waits (it can never finish)"));
      return true;
    }
    return false;
  },
};
host.register(api);

// preloadFailedFile(display, guest): a test file of a run whose preload did not load (JS11.4n): as in Bun's test command, the
// file is not loaded, and its load fails with the preload's error (each file of the run alike); the driver calls it, through
// the options' unloaded, in place of loading the file
function preloadFailedFile(display, guest) {
  api.beginFile(display, guest);
  if (!bailed) report(["(load)"], "fail", reasonOf(preloadError));
  filesRun++;
}

export {
  describe, test, test as it, xdescribe, xtest, xtest as xit, expect, beforeAll, beforeEach, afterAll, afterEach,
  onTestFinished, mock, spyOn, jest, vi, expectTypeOf, setDefaultTimeout, setSystemTime,
};
