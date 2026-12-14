import { test, describe } from "bun:test";
const compute = async (ms: number) => {
  for (let left = ms; left > 0; left -= 15) {
    const t = performance.now();
    while (performance.now() - t < 15) {}
    await Bun.sleep(0);
  }
};
describe.concurrent("a few", () => {
  for (let i = 0; i < 3; i++) test("computes " + i, () => compute(150), 2000);
});
