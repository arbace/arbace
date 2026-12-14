// Arbace's own bun:test suite (JS10.2): each matcher's pass, its negation and its failure message.
import { describe, test, expect } from "bun:test";

// msg: the failure message of an assertion that must fail
function msg(f: () => unknown): string {
  try {
    f();
  } catch (e) {
    return (e as Error).message;
  }
  throw new Error("the assertion passed");
}

describe("equality", () => {
  test("toBe", () => {
    expect(1).toBe(1);
    expect(NaN).toBe(NaN);
    expect(-0).not.toBe(0);
    const o = {};
    expect(o).toBe(o);
    expect({}).not.toBe({});
    expect(msg(() => expect(2).toBe(3))).toBe("expect(received).toBe(expected)\n\nExpected: 3\nReceived: 2\n");
    expect(msg(() => expect(2).not.toBe(2))).toBe("expect(received).not.toBe(expected)\n\nExpected: not 2\n");
  });
  test("toEqual", () => {
    expect({ a: 1, b: [1, 2, { c: "x" }] }).toEqual({ a: 1, b: [1, 2, { c: "x" }] });
    expect({ a: 1, u: undefined }).toEqual({ a: 1 });
    expect([1, 2]).not.toEqual([2, 1]);
    expect(new Map([["a", 1], ["b", 2]])).toEqual(new Map([["b", 2], ["a", 1]]));
    expect(new Set([1, 2])).toEqual(new Set([2, 1]));
    expect(new Date(5)).toEqual(new Date(5));
    expect(/a/g).toEqual(/a/g);
    expect(new Uint8Array([1, 2])).toEqual(new Uint8Array([1, 2]));
    expect(msg(() => expect({ a: 1 }).toEqual({ a: 2 }))).toContain("expect(received).toEqual(expected)");
  });
  test("toStrictEqual", () => {
    expect({ a: 1 }).toStrictEqual({ a: 1 });
    expect({ a: 1, u: undefined }).not.toStrictEqual({ a: 1 });
    class A { x = 1; }
    expect(new A()).not.toStrictEqual({ x: 1 });
    expect([, 1]).not.toStrictEqual([undefined, 1]);
    expect(msg(() => expect([1]).toStrictEqual([2]))).toContain("expect(received).toStrictEqual(expected)");
  });
  test("toStrictEqual: typed arrays", () => {
    // JS11.4: a Buffer and a Uint8Array of the same bytes are strictly equal, as in Bun (both JSUint8Array there)
    expect(Buffer.from([1, 2, 255])).toStrictEqual(new Uint8Array([1, 2, 255]));
    expect(new Uint8Array([1, 2])).toStrictEqual(Buffer.from([1, 2]));
    // another element type is another type
    expect(new Uint8Array([1, 2])).not.toStrictEqual(new Int8Array([1, 2]));
    expect(Buffer.from([1, 2])).not.toStrictEqual(new Uint8ClampedArray([1, 2]));
  });
  test("a module namespace is an ordinary object to toEqual, not to toStrictEqual (JS11.4)", async () => {
    const ns = await import("./lib/math");
    expect(Object.prototype.toString.call(ns)).toBe("[object Module]");
    expect(ns).toEqual({ double: ns.double });
    expect({ double: ns.double }).toEqual(ns);
    expect(ns).not.toEqual({});
    expect(ns).not.toEqual({ double: () => 0 });
    expect(ns).not.toStrictEqual({ double: ns.double });
    expect(ns).toStrictEqual(await import("./lib/math"));
  });
  test("jest-extended's argument checks and Bun's not.not (JS11.4)", () => {
    expect(() => expect().pass(1 as any)).toThrow("Expected message to be a string for 'pass'.");
    expect(() => expect(1).toBeWithin(0)).toThrow("toBeWithin() requires 2 arguments");
    expect({}).not.toBeWithin(0, 1);
    expect(() => expect("a").toIncludeRepeated("", 1)).toThrow();
    expect(() => expect({}).toEqualIgnoringWhitespace({})).toThrow("requires argument to be a string");
    expect(new Blob(["x"])).not.toBeEmpty();
    expect(1).not.not.toBe(1);
    expect(() => expect.unreachable("")).toThrow(expect.objectContaining({ name: "UnreachableError" }));
  });
  test("toMatchObject", () => {
    expect({ a: 1, b: { c: 2, d: 3 } }).toMatchObject({ b: { c: 2 } });
    expect([{ a: 1, b: 2 }]).toMatchObject([{ a: 1 }]);
    expect({ a: 1 }).not.toMatchObject({ a: 2 });
    expect(msg(() => expect({ a: 1 }).toMatchObject({ b: 1 }))).toContain("expect(received).toMatchObject(expected)");
  });
});

describe("values", () => {
  test("truthiness and kinds", () => {
    expect(1).toBeTruthy();
    expect(0).toBeFalsy();
    expect(null).toBeNull();
    expect(undefined).toBeUndefined();
    expect(1).toBeDefined();
    expect(NaN).toBeNaN();
    expect(null).toBeNil();
    expect(true).toBeBoolean();
    expect(true).toBeTrue();
    expect(false).toBeFalse();
    expect(1).toBeNumber();
    expect(2).toBeInteger();
    expect(1.5).toBeFinite();
    expect(3).toBePositive();
    expect(-3).toBeNegative();
    expect(4).toBeEven();
    expect(5).toBeOdd();
    expect("s").toBeString();
    expect(Symbol()).toBeSymbol();
    expect(() => 1).toBeFunction();
    expect(new Date()).toBeDate();
    expect(new Date(NaN)).not.toBeValidDate();
    expect([]).toBeArray();
    expect([1, 2]).toBeArrayOfSize(2);
    expect({}).toBeObject();
    expect("").toBeEmpty();
    expect({}).toBeEmptyObject();
    expect(2).toBeOneOf([1, 2]);
    expect(new Map()).toBeInstanceOf(Map);
    expect(1).toBeTypeOf("number");
    expect(msg(() => expect(1).toBeNull())).toBe("expect(received).toBeNull()\n\nReceived: 1\n");
  });
  test("comparisons", () => {
    expect(2).toBeGreaterThan(1);
    expect(2).toBeGreaterThanOrEqual(2);
    expect(1).toBeLessThan(2);
    expect(2).toBeLessThanOrEqual(2);
    expect(0.1 + 0.2).toBeCloseTo(0.3);
    expect(5).toBeWithin(1, 10);
    expect(msg(() => expect(1).toBeGreaterThan(2))).toBe("expect(received).toBeGreaterThan(expected)\n\nExpected: > 2\nReceived: 1\n");
  });
});

describe("collections and strings", () => {
  test("contain and length", () => {
    expect([1, 2, 3]).toHaveLength(3);
    expect("abc").toHaveLength(3);
    expect([1, 2, 3]).toContain(2);
    expect("hello").toContain("ell");
    expect([{ a: 1 }]).toContainEqual({ a: 1 });
    expect({ a: 1, b: 2 }).toContainKey("a");
    expect({ a: 1, b: 2 }).toContainKeys(["a", "b"]);
    expect({ a: 1, b: 2 }).toContainAllKeys(["b", "a"]);
    expect({ a: 1 }).toContainAnyKeys(["a", "z"]);
    expect({ a: 1, b: 2 }).toContainValue(2);
    expect({ a: 1, b: 2 }).toContainValues([1]);
    expect({ a: 1, b: 2 }).toContainAllValues([2, 1]);
    expect({ a: 1 }).toContainAnyValues([9, 1]);
    expect(msg(() => expect([1]).toContain(2))).toContain("expect(received).toContain(expected)");
  });
  test("strings", () => {
    expect("hello").toStartWith("he");
    expect("hello").toEndWith("lo");
    expect("hello").toInclude("ll");
    expect("abab").toIncludeRepeated("ab", 2);
    expect("hello").toMatch(/l+/);
    expect("hello").toMatch("ell");
    expect("hello").toEqualIgnoringWhitespace(" h e llo ");
  });
  test("toHaveProperty", () => {
    const o = { a: { b: [1, { c: 3 }] } };
    expect(o).toHaveProperty("a.b");
    expect(o).toHaveProperty("a.b.1.c", 3);
    expect(o).toHaveProperty(["a", "b", 0], 1);
    expect(o).not.toHaveProperty("a.z");
  });
});

describe("throwing", () => {
  test("toThrow", () => {
    const f = () => { throw new TypeError("bad thing"); };
    expect(f).toThrow();
    expect(f).toThrow("bad");
    expect(f).toThrow(/thing$/);
    expect(f).toThrow(TypeError);
    expect(f).toThrowError("bad thing");
    expect(f).toThrow({ message: "bad thing" });
    expect(() => 1).not.toThrow();
    expect(msg(() => expect(() => 1).toThrow())).toContain("expect(received).toThrow()");
  });
  test("resolves and rejects", async () => {
    await expect(Promise.resolve(4)).resolves.toBe(4);
    await expect(Promise.reject(new Error("no"))).rejects.toThrow("no");
    await expect(Promise.reject(5)).rejects.toBe(5);
    await expect(Promise.resolve(1)).resolves.not.toBe(2);
  });
});

describe("asymmetric", () => {
  test("matchers inside equality", () => {
    expect({ a: 1, s: "xyz", d: new Date() }).toEqual({ a: expect.any(Number), s: expect.stringContaining("y"), d: expect.anything() });
    expect([1, 2, 3]).toEqual(expect.arrayContaining([3, 1]));
    expect({ a: 1, b: 2 }).toEqual(expect.objectContaining({ b: 2 }));
    expect("abc").toEqual(expect.stringMatching(/^a/));
    expect(0.1 + 0.2).toEqual(expect.closeTo(0.3, 5));
    expect({ a: 2 }).toEqual({ a: expect.not.stringContaining("x") });
    expect([1]).toEqual(expect.not.arrayContaining([2]));
  });
  test("expect.extend", () => {
    expect.extend({
      toBeDivisibleBy(received: number, d: number) {
        const pass = received % d === 0;
        return { pass, message: () => `expected ${received} ${pass ? "not " : ""}to be divisible by ${d}` };
      },
    });
    (expect(10) as any).toBeDivisibleBy(5);
    (expect(10) as any).not.toBeDivisibleBy(3);
    expect({ n: 9 }).toEqual({ n: (expect as any).toBeDivisibleBy(3) });
    // the signature before the matcher's message: Bun at a7733435cf40, src/runtime/test_runner/expect.rs:1536 and 345-367
    expect(msg(() => (expect(7) as any).toBeDivisibleBy(2))).toBe("expect(received).toBeDivisibleBy(d: number)\n\nexpected 7 to be divisible by 2");
  });
  test("assertions", () => {
    expect.assertions(2);
    expect(1).toBe(1);
    expect(2).toBe(2);
  });
  test("hasAssertions", () => {
    expect.hasAssertions();
    expect(1).toBe(1);
  });
  test("unreachable", () => {
    expect(msg(() => expect.unreachable("never"))).toBe("never");
  });
  test("pass and fail", () => {
    expect().pass();
    expect(msg(() => expect().fail("told to"))).toBe("told to");
  });
});
