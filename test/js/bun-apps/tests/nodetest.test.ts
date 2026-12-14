// node:test over bun:test (doc/js/SPEC.md §17.2's JS10.13): describe and test with node:assert, the hooks before and after,
// a test's context (its name, t.test's subtests in order), the done callback, skip and todo by option.
import { after, before, beforeEach, describe, it, test } from "node:test";
import assert from "node:assert";

const log: string[] = [];
describe("node:test", () => {
  before(() => log.push("before"));
  beforeEach(() => log.push("each"));
  after(() => assert.deepStrictEqual(log.slice(0, 2), ["before", "each"]));
  test("a passing test", () => {
    assert.strictEqual(1 + 1, 2);
  });
  test("its context", async t => {
    assert.strictEqual(t.name, "its context");
    const order: number[] = [];
    await t.test("first", () => { order.push(1); });
    await t.test("second", () => { order.push(2); });
    assert.deepStrictEqual(order, [1, 2]);
  });
  it("a done callback", (_t, done) => {
    setTimeout(done, 1);
  });
  test("a failing assertion", () => {
    assert.strictEqual(1, 2, "one is not two");
  });
  test("skipped by option", { skip: true }, () => {
    throw new Error("not run");
  });
  test("todo by option", { todo: true });
});
