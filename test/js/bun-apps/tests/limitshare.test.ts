import { describe, test } from "bun:test";
// Tests that run at once share the time they compute (the driver's --limits shared, which the suite's run and the check of Bun's tests
// ask for; doc/js/SPEC.md, "a test's limit among others"): eight compute 150 ms each in steps, 1.2 s in all, under a limit of 600 ms.
// Each comes to its end and is reported as past the limit Bun's accounting gives it, never as a pass; one that waits too long is
// stopped at its limit, and the one after the group, charged to nobody else, passes.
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
test("computes within its limit, alone", () => compute(150), 600);
