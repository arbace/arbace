import { test, describe } from "bun:test";
const compute = async (ms: number) => {
  for (let left = ms; left > 0; left -= 15) {
    const t = performance.now();
    while (performance.now() - t < 15) {}
    await Bun.sleep(0);
  }
};
describe.concurrent("at once", () => {
  for (let i = 0; i < 8; i++) test("computes " + i, () => compute(150), 600);
  test("waits too long", () => Bun.sleep(5000), 600);
});
