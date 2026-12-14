import { describe, expect, test } from "bun:test";
describe("outer", () => {
  test("adds", () => { expect(1 + 1).toBe(2); });
  describe("inner", () => {
    test("fails", () => { expect([1, 2]).toEqual([1, 3]); });
    test.skip("skipped", () => {});
  });
  test.todo("later");
});
test("top", () => { expect("a").toBe("a"); expect(true).toBeTruthy(); });
