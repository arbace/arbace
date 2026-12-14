import { test, expect } from "bun:test";
test("even, from the root's preload", () => { (expect(4) as any).toBeEven(); });
