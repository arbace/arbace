// Arbace's own bun:test suite (JS11.4): consecutive test.concurrent tests run at once (docs/test/index.mdx), their rows in the
// order declared.
import { describe, test, expect } from "bun:test";

const wait = (ms: number) => new Promise(r => setTimeout(r, ms));

describe("two concurrent tests that wait a second each", () => {
  let start = 0;
  const ends: string[] = [];
  test("start", () => { start = Date.now(); });
  test.concurrent("the slower, first", async () => { await wait(1000); ends.push("first"); });
  test.concurrent("the faster, second", async () => { await wait(900); ends.push("second"); });
  test("take about a second together, not two", () => {
    const took = Date.now() - start;
    expect(ends).toEqual(["second", "first"]);
    expect(took).toBeLessThan(1700);
  });
});

describe("a concurrent test that fails", () => {
  test.concurrent("fails after a wait", async () => { await wait(10); throw new Error("late"); });
  test.concurrent("passes beside it", async () => { await wait(20); });
});

// Bun groups consecutive concurrent tests across describe boundaries (concurrent.test.ts of Bun's suite: [5,6,7,8]): a
// describe with no beforeAll and afterAll whose tests are all concurrent joins the group of the tests around it
describe("concurrent tests of describes beside each other run as one group", () => {
  const log: string[] = [];
  const tick = () => new Promise(r => setTimeout(r, 10));
  test.concurrent("a", async () => { log.push("start a"); await tick(); log.push("end a"); });
  describe("inner", () => {
    test.concurrent("b", async () => { log.push("start b"); await tick(); log.push("end b"); });
  });
  test.concurrent("c", async () => { log.push("start c"); await tick(); log.push("end c"); });
  test("all three started before any ended", () => {
    expect(log.slice(0, 3)).toEqual(["start a", "start b", "start c"]);
  });
});
