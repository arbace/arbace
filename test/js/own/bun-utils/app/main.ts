// Bun's utilities of doc/js/SPEC.md §17.2's JS10.12, each against what Bun's documentation states (docs/runtime/utils.mdx,
// streams.mdx, cookies.mdx, toml.mdx) and Node's for util.parseArgs: the byte sinks and the stream readers, peek, the file
// URLs, stripANSI, the shell's refusal (parked), Bun.Cookie and Bun.CookieMap, TOML.parse's errors and date/times,
// TOML.stringify.
import { concatArrayBuffers, ArrayBufferSink, peek, pathToFileURL, fileURLToPath, stripANSI, Cookie, CookieMap, TOML, $ } from "bun";
import { parseArgs } from "node:util";

const hex = (b: ArrayBuffer | Uint8Array) => Array.from(new Uint8Array(b as ArrayBuffer), x => x.toString(16).padStart(2, "0")).join("");
const err = (f: () => unknown) => {
  try {
    f();
    return "no error";
  } catch (e) {
    return (e as Error).name + ": " + (e as Error).message;
  }
};
const stream = (...parts: string[]) => new ReadableStream({
  start(c) {
    for (const p of parts) c.enqueue(new TextEncoder().encode(p));
    c.close();
  },
});

// sinks
const joined = concatArrayBuffers([new Uint8Array([1, 2]), new Uint8Array([3]).buffer, new Uint8Array([4, 5, 6])]);
console.log("concat: " + (joined instanceof ArrayBuffer) + " " + hex(joined));
console.log("concat capped, as Uint8Array: " + hex(concatArrayBuffers([new Uint8Array([1, 2, 3]), new Uint8Array([4])], 3, true)));
const sink = new ArrayBufferSink();
sink.start({ asUint8Array: true, stream: true });
sink.write("hi");
sink.write(new Uint8Array([33]));
console.log("sink flush: " + hex(sink.flush() as Uint8Array));
sink.write("!");
console.log("sink end: " + hex(sink.end() as Uint8Array));
console.log("sink closed: " + err(() => sink.write("x")));

// stream readers
console.log("text: " + (await Bun.readableStreamToText(stream("a", "b", "c"))));
console.log("json: " + JSON.stringify(await Bun.readableStreamToJSON(stream('{"k":', "[1,2]}"))));
console.log("array: " + (await Bun.readableStreamToArray(stream("x", "y"))).length);
console.log("bytes: " + hex(await Bun.readableStreamToBytes(stream("AB"))));
console.log("blob: " + (await (await Bun.readableStreamToBlob(stream("blob"))).text()));

// peek
const done = Promise.resolve(42);
await done;
console.log("peek: " + peek(done) + " " + peek.status(done) + " " + peek.status(new Promise(() => {})) + " " + peek(7));

// file URLs and ANSI
console.log("pathToFileURL: " + pathToFileURL("/tmp/a b#c").href);
console.log("fileURLToPath: " + fileURLToPath("file:///tmp/a%20b"));
console.log("pathToFileURL(1): " + err(() => pathToFileURL(1 as any)));
console.log("stripANSI: " + JSON.stringify(stripANSI("\x1b[31mred\x1b[39m \x1b]8;;http://x\x07link\x1b]8;;\x07 plain")));

// the shell: parked
console.log("$: " + err(() => ($ as any)`echo hi`));

// cookies
const c = new Cookie("sid", "a b;c", { domain: "example.com", path: "/app", expires: 0, maxAge: 60, secure: true, httpOnly: true, sameSite: "strict" });
console.log("cookie: " + c.serialize());
console.log("cookie json: " + JSON.stringify(c.toJSON()));
const parsed = Cookie.parse("theme=dark; Path=/; Max-Age=0; HttpOnly; SameSite=None; Partitioned");
console.log("parsed: " + [parsed.name, parsed.value, parsed.path, parsed.maxAge, parsed.httpOnly, parsed.sameSite, parsed.partitioned, parsed.isExpired()].join(" "));
console.log("bad name: " + err(() => new Cookie("a b", "v")));
console.log("bad sameSite: " + err(() => new Cookie("a", "v", { sameSite: "loose" as any })));
console.log("bad expires: " + err(() => new Cookie("a", "v", { expires: NaN })));
const jar = new CookieMap("a=1; b=hello%20world; a=2; =x; c");
console.log("map: " + jar.size + " " + JSON.stringify(jar.toJSON()));
jar.set("n", "v", { path: "/" });
jar.delete("b");
jar.delete({ name: "__Host-x" });
console.log("map keys: " + [...jar.keys()].join(","));
console.log("map changes: " + JSON.stringify(jar.toSetCookieHeaders()));

// TOML
const doc = TOML.parse('title = "t"\n[owner]\nborn = 1979-05-27T00:32:00-07:00\nday = 1979-05-27\n[[items]]\nn = 0x1F\n[[items]]\nn = 1_000\n') as any;
console.log("toml: " + doc.title + " " + doc.owner.born.constructor.name + "(" + String(doc.owner.born) + ") " + doc.owner.day.constructor.name + " " + doc.items.map((i: any) => i.n).join(","));
for (const bad of ["a = 1\na = 2", "[a]\n[a]", "a = 01", "a = tru", "a = 9007199254740992", 'a = "x" y = 2', "a = {b = 1}\na.c = 2", "[[t]]\n[t]", "a = 1979-13-01"]) {
  console.log("toml " + JSON.stringify(bad) + ": " + err(() => TOML.parse(bad)));
}
console.log("stringify: " + JSON.stringify(TOML.stringify({ name: "app", big: 1e20, nz: -0, server: { port: 8080, tls: { on: true } }, points: [{ x: 1 }, { x: 2 }], mixed: [1, { b: 2 }] })));
console.log("stringify null: " + err(() => TOML.stringify({ a: null })));

// util.parseArgs
const r = parseArgs({ args: ["-vf", "out.txt", "--name=x", "--", "rest"], options: { v: { type: "boolean", short: "v" }, file: { type: "string", short: "f" }, name: { type: "string" } }, allowPositionals: true, tokens: true });
console.log("parseArgs: " + JSON.stringify(r.values) + " " + JSON.stringify(r.positionals) + " " + r.tokens!.map(t => t.kind).join(","));
console.log("parseArgs unknown: " + err(() => parseArgs({ args: ["--nope"], options: {} })));

// TextDecoder's options and fatal errors (the Encoding standard's label whitespace; WebIDL's dictionary, in Node's words)
console.log("decoder options 5: " + err(() => new TextDecoder("utf-8", 5 as any)) + " " + (() => { try { new TextDecoder("utf-8", "x" as any); } catch (e) { return (e as any).code; } })());
console.log("decoder label \\v: " + err(() => new TextDecoder("\vutf-8")) + "; label \\t: " + new TextDecoder("\tutf-8\n").encoding);
console.log("decoder fatal code: " + (() => { try { new TextDecoder("utf-8", { fatal: true }).decode(new Uint8Array([0xc0])); } catch (e) { return (e as any).code; } })());
