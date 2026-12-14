// expect (JS11.4, js/bun/test.ts): custom matchers and their results, the label of expect(value, label), the promises resolves,
// rejects, resolvesTo and rejectsTo wait for, and the equality's rules. Arbace's own, from Bun's documentation and Jest's.
const { expect } = (Bun as any).jest(import.meta.path);
const plain = (s: string) => s.replace(/\x1b\[[0-9;]*m/g, "");
const said = (f: () => any) => {
  try {
    const r = f();
    return r instanceof Promise ? "a promise" : "ok";
  } catch (e: any) {
    return `${e.name}: ${plain(e.message)}`;
  }
};

expect.extend({
  toBeWithin(received: number, floor: number, ceiling: number) {
    const pass = received >= floor && received <= ceiling;
    return { pass, message: () => `expected ${received}${this.isNot ? " not" : ""} within ${floor} to ${ceiling}` };
  },
  async toBeLater(received: number) {
    return { pass: received > 0, message: "never" };
  },
  toBeBad() {
    return 7;
  },
});
console.log(said(() => expect(5).toBeWithin(1, 9)));
console.log(said(() => expect(50).toBeWithin(1, 9)));
console.log(said(() => expect(5).not.toBeWithin(1, 9)));
console.log(said(() => expect(1).toBeLater()), said(() => expect(-1).toBeLater()).split("\n").pop());
console.log(said(() => expect(1).toBeBad()));
console.log(said(() => expect({ a: 5 }).toEqual({ a: expect.toBeWithin(1, 9) })), said(() => expect({ a: 5 }).toEqual({ a: expect.not.toBeWithin(1, 9) })) !== "ok");

console.log(said(() => expect(1, "the label").toBe(2)));
console.log(said(() => expect(1, { toString: () => "an object's" }).toBe(2)).split("\n")[0]);

// a promise that only jobs settle is waited for where the matcher is called; one that waits for a timer gives a promise
console.log(said(() => expect(Promise.resolve(4)).resolves.toBe(4)), said(() => expect(Promise.resolve(4)).resolves.toBe(5)).split("\n")[0]);
console.log(said(() => expect(Bun.sleep(1).then(() => 4)).resolves.toBe(4)));
console.log(said(() => expect({ p: Promise.resolve(4) }).toEqual({ p: expect.resolvesTo.any(Number) })), said(() => expect({ p: Promise.reject(new Error("no")) }).toEqual({ p: expect.rejectsTo.objectContaining({ message: "no" }) })));
let thens = 0;
class Counting extends Promise<any> {
  then(a?: any, b?: any): any { thens++; return super.then(a, b); }
}
const held = expect(new Counting((r) => setTimeout(() => r(1), 1))).resolves.toBe(1);
console.log("then called", thens);
await held;

const eq = (a: any, b: any) => [said(() => expect(a).toEqual(b)) === "ok", said(() => expect(a).toStrictEqual(b)) === "ok"].join(" ");
class Point { constructor(public x: number) {} }
console.log("undefined key", eq({ a: 1, b: undefined }, { a: 1 }), "class", eq(new Point(1), { x: 1 }), "hole", eq([, 1], [undefined, 1]));
console.log("url", eq(new URL("http://a/b"), new URL("http://a/c")), "boxed", eq(new String("a"), new String("b")), "floats", eq(new Float64Array([NaN]), new Float64Array([NaN])));
console.log("sets", eq(new Set([{ a: 1 }, 2]), new Set([2, { a: 1 }])), "symbols", eq({ [Symbol.for("s")]: 1 }, { [Symbol.for("s")]: 2 }));
console.log("contain", said(() => expect([NaN]).toContain(NaN)) === "ok", said(() => expect([-0]).toContain(0)) === "ok", said(() => expect([NaN]).toContainEqual(NaN)) === "ok");
console.log("property", said(() => expect({ a: [{ b: 1 }] }).toHaveProperty("a[0].b", 1)), said(() => expect({ "a.b": 1 }).toHaveProperty(["a.b"])), said(() => expect({ a: 1 }).toHaveProperty("a.b")) !== "ok");
