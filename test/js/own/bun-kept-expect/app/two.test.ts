import { expect, test } from "bun:test";
import { keep } from "./kept";

test("kept from another file: a plain matcher", () => {
  keep().toBe(25);
});
test("kept from another file: a snapshot", () => {
  keep().toMatchSnapshot();
});
test("kept from another file: its not", () => {
  expect(() => keep().not.toThrowErrorMatchingSnapshot()).toThrow("outside of a test");
});
test("an expect of this file", () => {
  expect(26).toMatchSnapshot();
});
