// Arbace's own bun:test suite (JS10.2): async tests, done callbacks, the clock and the timeout.
import { describe, test, expect, setSystemTime, jest } from "bun:test";

describe("async", () => {
  test("a returned promise", async () => {
    const v = await new Promise(r => setTimeout(() => r(7), 50));
    expect(v).toBe(7);
  });
  test("done", done => {
    setTimeout(() => { expect(1).toBe(1); done(); }, 10);
  });
  test("the runner does not call a patched Promise.prototype.then (JS11.4)", async () => {
    const originalThen = Promise.prototype.then;
    let calls = 0;
    // @ts-ignore
    Promise.prototype.then = function (...args) { calls++; return originalThen.apply(this, args); };
    try {
      await new Promise(r => setTimeout(r, 5));
      await Promise.resolve(1);
      expect(calls).toBe(0);
    } finally {
      Promise.prototype.then = originalThen;
    }
  });
  test("done with an error fails", done => {
    setTimeout(() => done(new Error("reported through done")), 10);
  });
  test("the timeout", async () => {
    await new Promise(r => setTimeout(r, 10000));
  }, 100);
  test("the default timeout is 5,000 ms", async () => {
    await new Promise(r => setTimeout(r, 4900));
  });
  test("past the default timeout", async () => {
    await new Promise(r => setTimeout(r, 5100));
  });
  test("an uncaught error in a timer fails the test", async () => {
    setTimeout(() => { throw new Error("from a timer"); }, 1);
    await new Promise(r => setTimeout(r, 20));
  });
  test("an unhandled rejection fails the test", async () => {
    Promise.reject(new Error("nobody caught it"));
    await new Promise(r => setTimeout(r, 1));
  });
  test("a promise that never settles", () => new Promise(() => {}));
});

describe("the clock", () => {
  test("setSystemTime", () => {
    setSystemTime(new Date("2020-01-01T00:00:00Z"));
    expect(new Date().toISOString()).toBe("2020-01-01T00:00:00.000Z");
    expect(Date.now()).toBe(1577836800000);
    setSystemTime();
    expect(Date.now()).toBeGreaterThan(1577836800000);
  });
  test("jest.setSystemTime", () => {
    jest.setSystemTime(0);
    expect(Date.now()).toBe(0);
    jest.setSystemTime();
  });
});
