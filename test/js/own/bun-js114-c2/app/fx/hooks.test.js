import { test, expect, beforeEach } from "bun:test";

beforeEach(async () => {
  Promise.resolve().then(() => {
    throw new Error("## from a hook ##");
  });
  await Bun.sleep(1);
});

test("runs after the hook's stray error", () => {
  expect(1).toBe(1);
});

test("a nextTick throw fails its test", async () => {
  process.nextTick(() => {
    throw new Error("## from a tick ##");
  });
  await 1;
});

test("a one-line toEqual failure", () => {
  expect(new ArrayBuffer(3)).toHaveLength(3);
  expect(1).toEqual(2);
});
