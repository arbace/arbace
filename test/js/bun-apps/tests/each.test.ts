// Arbace's own bun:test suite (JS10.2): .each's rows and their names.
import { describe, test, expect } from "bun:test";

test.each([[1, 1, 2], [2, 3, 5]])("add(%i, %i) -> %i", (a, b, s) => { expect(a + b).toBe(s); });
test.each([1, 2])("one value %d", n => { expect(n).toBeGreaterThan(0); });
test.each([{ a: 1, b: "x" }])("object $a $b", ({ a, b }) => { expect(a).toBe(1); expect(b).toBe("x"); });
test.each([["s", 1.5, { k: 1 }, [1], "p"]])("formats %s %f %j %o %p %# %%", () => {});
describe.each([[1], [2]])("block %d", n => {
  test("inner", () => { expect(n).toBeNumber(); });
});
test.each([[1, 2]])("with done %i %i", (a, b, done) => { expect(typeof done).toBe("function"); done(); });
