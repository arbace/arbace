import { test } from "bun:test";
test.todo("not written yet");
test.todo("fails as expected", () => {
  throw new Error("still failing");
});
test.todo("passes already", () => {});
