import { beforeAll, afterAll, beforeEach, test } from "bun:test";
beforeAll(() => console.log("run: beforeAll"));
afterAll(() => console.log("run: afterAll"));
beforeEach(() => console.log("run: beforeEach"));
try {
  test("in preload", () => {});
} catch (e) {
  console.log("preload: " + (e as Error).message);
}
