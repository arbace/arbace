// The preload's matcher and environment, used without importing it.
import { test, expect } from "bun:test";
test("the preload's matcher", () => {
  (expect(7) as any).toBeSeven();
  (expect(8) as any).not.toBeSeven();
});
test("the preload's environment", () => {
  expect(process.env.FROM_PRELOAD).toBe("set by the preload");
});
