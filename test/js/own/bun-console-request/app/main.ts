// JS11.4k (doc/js/SPEC.md §17.2): the console's and Request's leftovers of Bun's own tests, written from their behaviour.
// The console: a group's multi-line label indents only its first line, an inspected value every line; console.dir's BigInt
// depth is the number's; a long array breaks where Bun's estimated line passes 80 and cuts at 100 items; %d of a number in
// exponent form is its exact value's leading digit.
console.group("label\nsecond line");
console.log({ a: 1 });
console.log([1, 2, 3]);
console.groupEnd();
let o: any = {}, c = o;
for (let i = 0; i < 6; i++) { c.n = {}; c = c.n; }
console.dir(o, { depth: 2n });
console.log(Bun.inspect(o, { depth: 2 }) === Bun.inspect(o, { depth: 2n } as any));
console.log(Array(120).fill(0));
console.log([[Array(30).fill(44)]]);
console.log(Array.from({ length: 25 }, (_, i) => "s" + i));
console.log("%d %d %i", Number.MIN_VALUE, Number.MIN_VALUE * 2, 5e-12);
console.log(Bun.inspect(new SharedArrayBuffer(3)));

// Request: a present signal of null detaches from the input's; new Request(request) leaves the input's body readable (Bun's);
// a subclass is read through its own url, method and headers.
const ctl = new AbortController();
const orig = new Request("http://example.com/", { signal: ctl.signal });
const bare = new Request(orig, { signal: null });
const derived = new Request(orig, { signal: undefined });
ctl.abort(new Error("gone"));
console.log("signal null:", bare.signal.aborted, "undefined:", derived.signal.aborted);
const posted = new Request("http://example.com/", { method: "POST", body: "bun" });
const copy = new Request(posted);
console.log("bodies:", await posted.text(), await copy.text());
class Sub extends Request {
  constructor(input: string) {
    super(input);
    Object.defineProperty(this, "url", { get() { return "http://example.org/other"; } });
    Object.defineProperty(this, "headers", { get() { return { "X-Mine": "1" }; } });
  }
  // @ts-ignore
  get method() { return "PUT"; }
}
const r = new Request(new Sub("http://example.com/"));
console.log("subclass:", r.method, r.url, r.headers.get("x-mine"));
class Bad extends Request {
  constructor(input: string) {
    super(input);
    Object.defineProperty(this, "headers", { get() { return { "[not a name]": "1" }; } });
  }
}
try {
  new Request(new Bad("http://example.com/"));
} catch (e) {
  console.log("bad header:", (e as Error).name, (e as Error).message);
}

// The parked: Worker and Bun.build refuse by name (survey §10.2).
for (const f of [() => new Worker("./x.js"), () => (Bun as any).build({ entrypoints: [] })]) {
  try {
    f();
  } catch (e) {
    console.log((e as any).code + ": " + (e as Error).message);
  }
}
