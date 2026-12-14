import { test } from "bun:test";
console.log("never loaded: two");
test("two", () => {});
