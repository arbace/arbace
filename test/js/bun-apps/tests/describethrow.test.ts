// Arbace's own bun:test suite (JS11.4 DESC): a describe whose callback throws is an error between tests, the row
// `(unhandled error between tests)`, as Bun has it; the tests registered before the throw, and the describes nested in it, never run.
import { describe, test, expect } from "bun:test";

test("before", () => {
  expect(1).toBe(1);
});

describe("throws after a test", () => {
  test("registered before the throw", () => {
    expect(1).toBe(1);
  });
  describe("nested", () => {
    test("also not run", () => {});
  });
  throw new Error("describe boom");
});

describe("fine", () => {
  test("runs", () => {
    expect(2).toBe(2);
  });
});
