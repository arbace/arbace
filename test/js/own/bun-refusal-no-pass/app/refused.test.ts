import { password } from "bun";
import { expect, test } from "bun:test";

const refused = () => (password as any).hashSync("x", { algorithm: "none" });
test("a bare toThrow", () => {
  expect(refused).toThrow();
});
test("toThrow of a class", () => {
  expect(refused).toThrow(Error);
});
test("a promise's", async () => {
  await expect((async () => refused())()).rejects.toThrow();
});
test.failing("a failing test", () => {
  refused();
});
test("asked for by its text", () => {
  expect(refused).toThrow("does not provide Bun.password.hashSync");
});
test("not.toThrow of what throws nothing", () => {
  expect(() => {}).not.toThrow();
});
test("an error of the program's own", () => {
  expect(() => {
    throw new Error("mine");
  }).toThrow();
});
