import { test } from "bun:test";
test("computes too long", async () => {
  const t = performance.now();
  while (performance.now() - t < 1500) await Bun.sleep(0);
}, 300);
