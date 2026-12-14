// Arbace's own bun:test suite (JS10.2): snapshots checked against __snapshots__/snapshots.test.ts.snap, never written.
import { describe, test, expect } from "bun:test";

describe("snapshots", () => {
  test("values", () => {
    expect("hello").toMatchSnapshot();
    expect({ b: [1, 2], a: { c: null }, d: undefined }).toMatchSnapshot();
    expect(42).toMatchSnapshot("with a hint");
  });
  test("collections", () => {
    expect(new Map([["k", 1]])).toMatchSnapshot();
    expect(new Set(["x"])).toMatchSnapshot();
  });
  test("asymmetric properties", () => {
    expect({ id: 17, name: "n" }).toMatchSnapshot({ id: expect.any(Number) });
  });
  test("boxed primitives and carriage returns", () => {
    expect(new Number(1)).toMatchSnapshot();
    expect(new Boolean(false)).toMatchSnapshot();
    expect("a\r\nb\rc").toMatchSnapshot();
  });
  test("thrown errors", () => {
    expect(() => { throw new Error("broken"); }).toThrowErrorMatchingSnapshot();
  });
  test("inline", () => {
    expect({ a: 1 }).toMatchInlineSnapshot(`
      {
        "a": 1,
      }
    `);
    expect("s").toMatchInlineSnapshot(`"s"`);
    expect(() => { throw new Error("inline broken"); }).toThrowErrorMatchingInlineSnapshot(`"inline broken"`);
  });
});
