import { test } from "bun:test";
test.each([1, 2, 3])("kept %d", () => {});
test("dropped by -t", () => {});
test.failing("kept failing", () => {});
test.skip("kept skipped", () => {});
