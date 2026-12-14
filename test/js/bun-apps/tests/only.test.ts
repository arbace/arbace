// Arbace's own bun:test suite (JS10.2): test.only makes the file's other tests skip.
import { describe, test } from "bun:test";

test("not only", () => { throw new Error("never runs"); });
test.only("only", () => {});
describe.only("an only describe", () => {
  test("inside", () => {});
});
describe("another", () => {
  test("skipped by only", () => { throw new Error("never runs"); });
});
