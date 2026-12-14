// Arbace's own bun:test suite (JS11.4): the describe callbacks are queued and run one at a time once the file has loaded, each
// scope's after its parent's has ended, as Bun collects them; what an async callback declares after an await (a test, a hook, a
// describe) is its describe's own, under its name and in its place.
import { describe, test, expect, beforeEach } from "bun:test";

const order: string[] = [];
let hooked = 0;

describe("async", async () => {
  order.push("async");
  test("before the await", () => {
    expect(hooked).toBe(1);
  });
  await Bun.sleep(5);
  order.push("async, later");
  beforeEach(() => {
    hooked++;
  });
  test("after the await", () => {
    expect(hooked).toBe(2);
  });
  describe("nested", () => {
    order.push("nested");
    test("inner", () => {
      expect(hooked).toBe(3);
    });
  });
  order.push("async, its end");
});

describe("next", () => {
  order.push("next");
  test("runs without the hook", () => {
    expect(hooked).toBe(3);
  });
});

order.push("top level");

test("the order", () => {
  expect(order).toEqual(["top level", "async", "async, later", "async, its end", "nested", "next"]);
});
