// Arbace's own bun:test suite (JS10.2): the hooks' order and onTestFinished.
import { describe, test, expect, beforeAll, beforeEach, afterEach, afterAll, onTestFinished } from "bun:test";

const log: string[] = [];
beforeAll(() => { log.push("beforeAll"); });
beforeEach(() => { log.push("beforeEach"); });
afterEach(() => { log.push("afterEach"); });
afterAll(() => { log.push("afterAll"); });

test("first", () => { log.push("first"); onTestFinished(() => log.push("finished")); });
describe("inner", () => {
  beforeEach(() => { log.push("inner beforeEach"); });
  afterEach(() => { log.push("inner afterEach"); });
  test("second", () => { log.push("second"); });
});
test("order", () => {
  expect(log).toEqual(["beforeAll", "beforeEach", "first", "afterEach", "finished",
    "beforeEach", "inner beforeEach", "second", "inner afterEach", "afterEach", "beforeEach"]);
});
describe("a failing beforeAll", () => {
  beforeAll(() => { throw new Error("setup broke"); });
  test("not run", () => {});
});
describe("afterAll inside a test", () => {
  const out: string[] = [];
  afterEach(() => { out.push("afterEach"); });
  test("registers", () => {
    afterAll(() => { out.push("inner afterAll"); });
    onTestFinished(() => { out.push("onTestFinished"); });
    out.push("test");
  });
  test("ran after the body, before afterEach", () => {
    expect(out).toEqual(["test", "inner afterAll", "afterEach", "onTestFinished"]);
  });
});
test.concurrent("onTestFinished refused in a concurrent test", () => {
  expect(() => onTestFinished(() => {})).toThrow("It cannot be called inside a concurrent test");
});
describe("a scope's afterEach hooks in the order registered (JS11.4: Bun's, failure-skip.test.ts)", () => {
  const out: string[] = [];
  afterEach(() => { out.push("afterEach 1"); });
  afterEach(() => { out.push("afterEach 2"); });
  describe("inner", () => {
    afterEach(() => { out.push("inner afterEach 1"); });
    afterEach(() => { out.push("inner afterEach 2"); });
    test("runs", () => {});
  });
  test("their order", () => {
    expect(out).toEqual(["inner afterEach 1", "inner afterEach 2", "afterEach 1", "afterEach 2"]);
  });
});
describe("an error whose message throws as it is read", () => {
  class Throwing extends Error {
    get message(): string { throw new TypeError("getter throws"); }
  }
  test("fails", () => { throw new Throwing(); });
  test("the next test still runs", () => { expect(1).toBe(1); });
});

// JS11.4: a scope with no test still runs its beforeAll and afterAll hooks (Bun's, test-test.test.ts)
const emptyLog: string[] = [];
describe("a describe without tests", () => {
  beforeAll(() => { emptyLog.push("beforeAll"); });
  beforeEach(() => { emptyLog.push("beforeEach"); });
  afterAll(() => { emptyLog.push("afterAll"); });
});
test("its beforeAll and afterAll ran, no beforeEach", () => {
  expect(emptyLog).toEqual(["beforeAll", "afterAll"]);
});
