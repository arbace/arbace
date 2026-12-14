import { test, expect } from "bun:test";
test("inline", () => {
  expect("one").toMatchInlineSnapshot();
  expect({ a: 1, b: [2] }).toMatchInlineSnapshot();
});
