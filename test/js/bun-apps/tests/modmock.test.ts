// Arbace's own bun:test suite (JS11.4): mock.module of a module already imported updates its live bindings (docs/test/mocks.mdx:
// "Calling mock.module() overrides the module even if it has already been imported"), a pending factory's promise
// returned and the update made when it settles, spyOn on a module namespace.
import { describe, test, expect, mock, spyOn } from "bun:test";
import { value, twice } from "./lib/live.ts";
import * as live from "./lib/live.ts";
import * as spied from "./lib/spied.ts";

describe("mock.module", () => {
  test("an imported binding is updated in place", () => {
    expect(value).toBe(1);
    expect(mock.module("./lib/live.ts", () => ({ value: 2, extra: 9 }))).toBeUndefined();
    expect(value).toBe(2);
    expect(live.value).toBe(2);
    // the module's own code reads the binding too; an export the module does not have is not added
    expect(twice()).toBe(4);
    expect("extra" in live).toBe(false);
  });
  test("a pending factory updates the module once it settles", async () => {
    const gate = Promise.withResolvers<object>();
    const done = mock.module("./lib/live.ts", () => gate.promise);
    expect(done).toBeInstanceOf(Promise);
    expect(value).toBe(2);
    gate.resolve({ value: 3 });
    expect(await done).toBeUndefined();
    expect(value).toBe(3);
  });
  test("a factory whose value is not an object", () => {
    expect(() => mock.module("./lib/live.ts", () => 42)).toThrow("mock(module, fn) requires a function that returns an object");
    expect(value).toBe(3);
  });
  test("the arguments", () => {
    expect(() => mock.module(1 as any, () => ({}))).toThrow("mock(module, fn) requires a module name string");
    expect(() => (mock.module as any)("./lib/live.ts")).toThrow("mock(module, fn) requires a function");
  });
  test("a module not loaded yet is mocked when imported", async () => {
    mock.module("./lib/not-there.ts", () => ({ answer: 42 }));
    expect((await import("./lib/not-there.ts")).answer).toBe(42);
  });
});

describe("spyOn a namespace", () => {
  test("the module's importers see the spy, restored by mock.restore", () => {
    const original = spied.greet;
    const spy = spyOn(spied, "greet");
    expect(spied.greetAll(["a", "b"])).toEqual(["hello a", "hello b"]);
    expect(spy).toHaveBeenCalledTimes(2);
    mock.restore();
    expect(spied.greet).toBe(original);
  });
});
