import { expect, test } from "bun:test";
test("one", () => { expect(1).toBe(1); });
test("two", async () => { await Bun.sleep(1); expect(2).toBeGreaterThan(1); });
