import { beforeAll, test, expect } from "bun:test";
beforeAll(() => console.log("file: beforeAll"));
test("one", () => {
  console.log("one");
  expect(1).toBe(1);
});
test("retried", () => {
  if (++globalThis.tries < 2) throw new Error("first try");
}, { retry: 2 });
globalThis.tries = 0;
