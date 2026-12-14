import { describe, test, expect } from "bun:test";

test("before", () => {
  expect(1).toBe(1);
});

describe("throws after a test", () => {
  test("registered before the throw: never run", () => {
    expect(1).toBe(1);
  });
  describe("nested before the throw", () => {
    test("never run either", () => {});
    throw new Error("## the nested one ##");
  });
  throw new Error("## the outer one ##");
});

describe("empty and throwing", () => {
  throw new Error("## no test at all ##");
});

describe("fine", () => {
  test("runs", () => {
    expect(2).toBe(2);
  });
});

test("after", () => {
  expect(1).toBe(1);
});
