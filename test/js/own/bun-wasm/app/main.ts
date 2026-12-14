// jsi's own Bun case for WebAssembly on the Bun host (doc/js/SPEC.md §17.2's JS11.4i): a module made from bytes here,
// validated, compiled and instantiated with an import called from Wasm, its exported memory's buffer read and grown (the old
// buffer detached), a trap a catchable RuntimeError, compileStreaming of a Response and its Web API refusals (the MIME type,
// the status, a used body, a non-Response), a struct reference an exported GC object. Arbace's own, from the WebAssembly
// JavaScript Interface and Web API.

// (module
//   (import "env" "log" (func $log (param i32)))
//   (memory (export "mem") 1 3)
//   (func (export "run") (param i32 i32) (result i32)
//     (i32.store8 (i32.const 0) (i32.const 42))
//     (call $log (i32.add (local.get 0) (local.get 1)))
//     (i32.mul (local.get 0) (local.get 1)))
//   (func (export "trap") unreachable))
const bytes = new Uint8Array([
  0x00, 0x61, 0x73, 0x6d, 0x01, 0x00, 0x00, 0x00,
  0x01, 0x0e, 0x03, 0x60, 0x01, 0x7f, 0x00, 0x60, 0x02, 0x7f, 0x7f, 0x01, 0x7f, 0x60, 0x00, 0x00,
  0x02, 0x0b, 0x01, 0x03, 0x65, 0x6e, 0x76, 0x03, 0x6c, 0x6f, 0x67, 0x00, 0x00,
  0x03, 0x03, 0x02, 0x01, 0x02,
  0x05, 0x04, 0x01, 0x01, 0x01, 0x03,
  0x07, 0x14, 0x03, 0x03, 0x6d, 0x65, 0x6d, 0x02, 0x00, 0x03, 0x72, 0x75, 0x6e, 0x00, 0x01, 0x04, 0x74, 0x72, 0x61, 0x70,
  0x00, 0x02,
  0x0a, 0x1b, 0x02,
  0x15, 0x00, 0x41, 0x00, 0x41, 0x2a, 0x3a, 0x00, 0x00, 0x20, 0x00, 0x20, 0x01, 0x6a, 0x10, 0x00, 0x20, 0x00, 0x20, 0x01,
  0x6c, 0x0b,
  0x03, 0x00, 0x00, 0x0b,
]);

const logged: number[] = [];
const imports = { env: { log: (x: number) => { logged.push(x); } } };

console.log("validate", WebAssembly.validate(bytes), WebAssembly.validate(new Uint8Array([0, 0x61, 0x73, 0x6d, 2, 0, 0, 0])));
const mod = new WebAssembly.Module(bytes);
console.log("exports", JSON.stringify(WebAssembly.Module.exports(mod)));
console.log("imports", JSON.stringify(WebAssembly.Module.imports(mod)));
const inst = new WebAssembly.Instance(mod, imports);
const ex = inst.exports as any;
console.log("run", ex.run(6, 7), "logged", logged.join(","));
const mem = ex.mem as WebAssembly.Memory;
const buf = mem.buffer;
console.log("memory", mem instanceof WebAssembly.Memory, buf.byteLength, new Uint8Array(buf)[0]);
console.log("grow", mem.grow(1), buf.byteLength, mem.buffer.byteLength, new Uint8Array(mem.buffer)[0]);
try {
  mem.grow(5);
} catch (e: any) {
  console.log("grow past the maximum", e.name);
}
try {
  ex.trap();
} catch (e: any) {
  console.log("trap", e instanceof WebAssembly.RuntimeError, e.name);
}
try {
  new WebAssembly.Module(new Uint8Array([1, 2, 3]));
} catch (e: any) {
  console.log("compile error", e instanceof WebAssembly.CompileError);
}
try {
  new WebAssembly.Instance(mod, { env: {} });
} catch (e: any) {
  console.log("link error", e instanceof WebAssembly.LinkError);
}
console.log("no globals", typeof (globalThis as any).Module, typeof (globalThis as any).Instance, typeof (globalThis as any).Memory);
console.log("tag", Object.prototype.toString.call(WebAssembly), Object.prototype.toString.call(mod));

const wasmResponse = (init?: ResponseInit) =>
  new Response(bytes, { headers: { "Content-Type": "Application/Wasm" }, ...init });
const streamed = await WebAssembly.compileStreaming(Promise.resolve(wasmResponse()));
console.log("compileStreaming", streamed instanceof WebAssembly.Module);
const both = await WebAssembly.instantiateStreaming(wasmResponse(), imports);
console.log("instantiateStreaming", (both.instance.exports as any).run(2, 3), logged.join(","));
const refusals: [string, any][] = [
  ["type", new Response(bytes, { headers: { "Content-Type": "application/wasm; x" } })],
  ["status", wasmResponse({ status: 404 })],
  ["source", new Uint8Array(4)],
];
const used = wasmResponse();
await used.arrayBuffer();
refusals.push(["used", used]);
for (const [what, src] of refusals) {
  try {
    await WebAssembly.compileStreaming(src);
    console.log("refused", what, "no");
  } catch (e: any) {
    console.log("refused", what, e.name + ": " + e.message);
  }
}

// (module (type $s (struct (field (mut i32)))) (func (export "mk") (result (ref null $s)) struct.new_default $s))
const gcBytes = new Uint8Array([0, 0x61, 0x73, 0x6d, 1, 0, 0, 0, 1, 10, 2, 0x5f, 1, 0x7f, 1, 0x60, 0, 1, 0x63, 0, 3, 2, 1, 1, 7,
  6, 1, 2, 0x6d, 0x6b, 0, 0, 10, 7, 1, 5, 0, 0xfb, 1, 0, 0x0b]);
const gc = (new WebAssembly.Instance(new WebAssembly.Module(gcBytes)).exports as any).mk();
let gcSet: string;
try {
  gcSet = String(Reflect.set(gc, "x", 1));
} catch (e: any) {
  gcSet = e.name + ": " + e.message; // [[Set]] throws, as JavaScriptCore's does, in sloppy code too
}
console.log("gc object", typeof gc, Object.getPrototypeOf(gc), Reflect.ownKeys(gc).length, Object.isExtensible(gc), gcSet, gc.x);

// (module (global (import "e" "g") (mut i32)) (func (export "bump") (result i32)
//   global.get 0 i32.const 1 i32.add global.set 0 global.get 0))
const globalBytes = new Uint8Array([0, 0x61, 0x73, 0x6d, 1, 0, 0, 0, 1, 5, 1, 0x60, 0, 1, 0x7f, 2, 8, 1, 1, 0x65, 1, 0x67, 3,
  0x7f, 1, 3, 2, 1, 0, 7, 8, 1, 4, 0x62, 0x75, 0x6d, 0x70, 0, 0, 10, 13, 1, 11, 0, 0x23, 0, 0x41, 1, 0x6a, 0x24, 0, 0x23, 0,
  0x0b]);
const counter = new WebAssembly.Global({ value: "i32", mutable: true }, 40);
const bump = (new WebAssembly.Instance(new WebAssembly.Module(globalBytes), { e: { g: counter } }).exports as any).bump;
console.log("global", bump(), bump(), counter.value, (counter.value = 7, bump()), counter.valueOf());
const fixed = new WebAssembly.Global({ value: "i64" }, 5n);
try {
  fixed.value = 6n;
} catch (e: any) {
  console.log("immutable", e.name, fixed.value);
}
try {
  new WebAssembly.Instance(new WebAssembly.Module(globalBytes), { e: { g: fixed } });
} catch (e: any) {
  console.log("global link error", e instanceof WebAssembly.LinkError);
}
