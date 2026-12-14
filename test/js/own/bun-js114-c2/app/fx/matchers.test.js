import { test, expect, jest, mock } from "bun:test";

test("chainable timers and the system time", () => {
  const before = Date.now();
  expect(jest.useFakeTimers()).toBe(jest);
  expect(jest.setSystemTime(-1)).toBe(jest);
  expect(Date.now()).toBe(-1);
  jest.setSystemTime();
  expect(Date.now()).toBeGreaterThanOrEqual(before);
  expect(jest.clearAllTimers()).toBe(jest);
  const { setSystemTime } = jest;
  expect(setSystemTime(0)).toBeUndefined();
  expect(jest.useRealTimers()).toBe(jest);
});

test("matcher utils run a custom inspect", () => {
  let caught = "";
  expect.extend({
    probe(received) {
      try {
        this.utils.printReceived(received);
      } catch (e) {
        caught = e.message;
      }
      return { pass: true, message: () => "" };
    },
  });
  expect({ [Symbol.for("nodejs.util.inspect.custom")]() { throw new Error("inspect threw"); } }).probe();
  expect(caught).toBe("inspect threw");
});

test("toHaveReturnedWith reads each result once", () => {
  const m = mock(i => ({ tag: "r" + i }));
  for (let i = 0; i < 4; i++) m(i);
  let reads = 0;
  const want = { get tag() { if (++reads === 2) m.mock.results.length = 0; return "none"; } };
  let message = "";
  try {
    expect(m).toHaveReturnedWith(want);
  } catch (e) {
    message = e.message;
  }
  console.log(JSON.stringify(message.match(/r\d/g)));
});
