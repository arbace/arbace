import { expect, test } from "bun:test";
import { keep } from "./kept";

test("made here", () => {
  keep().toMatchSnapshot();
});
test("kept from another test of this file", () => {
  keep().toMatchSnapshot();
});
