// Arbace's own bun:test suite (JS10.2): the test and describe modifiers.
import { describe, test, it, expect } from "bun:test";

test("plain", () => {});
it("it is test", () => {});
test.skip("skipped", () => { throw new Error("never runs"); });
test.todo("todo without a body");
test.if(true)("if true runs", () => {});
test.if(false)("if false skips", () => { throw new Error("never runs"); });
test.skipIf(true)("skipIf true skips", () => { throw new Error("never runs"); });
test.todoIf(true)("todoIf true is todo", () => {});
test.failing("failing that fails passes", () => { expect(1).toBe(2); });
test.concurrent("concurrent runs in order", () => {});
test.serial("serial runs", () => {});
describe.skip("a skipped describe", () => {
  test("inside", () => { throw new Error("never runs"); });
});
describe.todo("a todo describe", () => {
  test("inside", () => {});
});
describe.if(false)("a describe if false", () => {
  test("inside", () => {});
});
describe("nested", () => {
  describe("deeper", () => {
    test("leaf", () => {});
  });
});
test("with options", () => {}, { timeout: 100 });
test("with a retry", (() => { let n = 0; return () => { n++; if (n < 3) throw new Error("not yet"); }; })(), { retry: 3 });
test(".only refused in CI (JS11.4: Bun's, ci-restrictions.test.ts)", () => {
  process.env.CI = "true";
  try {
    expect(() => test.only("x", () => {})).toThrow(".only is disabled in CI environments");
    expect(() => describe.only("y", () => {})).toThrow(".only is disabled in CI environments");
  } finally {
    delete process.env.CI;
  }
});
test("it.failing is test.failing, and needs a function (JS11.4: Bun's, test-failing.test.ts)", () => {
  expect(it.failing).toBe(test.failing);
  expect(() => (test.failing as any)("no function")).toThrow("test.failing expects a function as the second argument");
});
