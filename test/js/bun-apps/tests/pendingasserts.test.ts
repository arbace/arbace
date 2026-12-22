// Arbace's own bun:test suite (JS11.4 last-T): an assertion on a promise the test did not await (toThrow of a function that
// returns one) is judged inside its own test, before its afterEach hooks, as Bun's toThrow waits for the promise
// (waitForPromise); a late failure is the test's, not the next one's.
import { test, expect, afterEach } from "bun:test";

const wait = (ms: number) => new Promise(r => setTimeout(r, ms));
let ended = 0;
afterEach(() => { ended++; });

test("an async function that rejects late satisfies toThrow", () => {
  expect(async () => { await wait(20); throw new Error("late"); }).toThrow("late");
});

// the failure's text, with "Received value": Bun at a7733435cf40, src/runtime/test_runner/expect/toThrow.rs:426
test("an async function that does not throw fails its own test", () => {
  expect(async () => { await wait(20); }).toThrow("never thrown");
});

test("the next test is not blamed", async () => {
  await wait(60);
  expect(ended).toBe(2);
});

// the promise waited for where the matcher is called, the event loop run (its timers and I/O), as Bun's waitForPromise (JSS96):
// the statement after the matcher sees it settled
test("toThrow waits through the event loop where it is called", () => {
  let settled = false;
  expect(async () => { await wait(20); settled = true; throw new Error("waited"); }).toThrow("waited");
  expect(settled).toBe(true);
});

// of tests that run at once, the one that ends first does not wait for an assertion that another test awaits
test.concurrent("awaits an assertion that takes long", async () => {
  await wait(5);
  await expect(async () => { await wait(600); throw new Error("slow"); }).toThrow("slow");
  await expect(wait(600).then(() => { throw new Error("slow too"); })).rejects.toThrow("slow too");
});
test.concurrent("ends before it, within its own limit", async () => {
  await wait(30);
}, 300);
