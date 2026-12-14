// Arbace's own bun:test suite (JS10.2): mock functions, spies and mocked modules.
import { describe, test, expect, mock, spyOn, jest } from "bun:test";
import { double } from "./lib/math.ts";

describe("mock", () => {
  test("calls, results and the matchers", () => {
    const f = mock((a: number, b: number) => a + b);
    expect(f(1, 2)).toBe(3);
    f(3, 4);
    expect(f).toHaveBeenCalled();
    expect(f).toHaveBeenCalledTimes(2);
    expect(f).toHaveBeenCalledWith(1, 2);
    expect(f).toHaveBeenLastCalledWith(3, 4);
    expect(f).toHaveBeenNthCalledWith(1, 1, 2);
    expect(f).toHaveReturned();
    expect(f).toHaveReturnedTimes(2);
    expect(f).toHaveReturnedWith(7);
    expect(f).toHaveLastReturnedWith(7);
    expect(f).toHaveNthReturnedWith(1, 3);
    expect(f.mock.calls).toEqual([[1, 2], [3, 4]]);
    expect(f.mock.results[0]).toEqual({ type: "return", value: 3 });
    expect(f).toBeCalledTimes(2);
  });
  test("implementations", () => {
    const f = jest.fn();
    expect(f()).toBeUndefined();
    f.mockReturnValue(1).mockReturnValueOnce(2);
    expect([f(), f(), f()]).toEqual([2, 1, 1]);
    f.mockImplementation(() => 9);
    expect(f()).toBe(9);
    f.mockClear();
    expect(f.mock.calls).toHaveLength(0);
    f.mockReset();
    expect(f()).toBeUndefined();
    const g = mock(() => { throw new Error("boom"); });
    expect(() => g()).toThrow("boom");
    expect(g.mock.results[0].type).toBe("throw");
    expect(g).not.toHaveReturned();
  });
  test("async values", async () => {
    const f = mock().mockResolvedValue(5);
    expect(await f()).toBe(5);
    const r = mock().mockRejectedValueOnce(new Error("no"));
    await expect(r()).rejects.toThrow("no");
  });
  test("spyOn", () => {
    const o = { add(a: number) { return a + 1; } };
    const s = spyOn(o, "add");
    expect(o.add(1)).toBe(2);
    expect(s).toHaveBeenCalledWith(1);
    s.mockImplementation(() => 0);
    expect(o.add(1)).toBe(0);
    s.mockRestore();
    expect(o.add(1)).toBe(2);
  });
  test("the not-called message", () => {
    const f = mock();
    let m = "";
    try { expect(f).toHaveBeenCalled(); } catch (e) { m = (e as Error).message; }
    expect(m).toStartWith("expect(received).toHaveBeenCalled()");
  });
});

describe("mock.module", () => {
  test("a module replaced before its import", async () => {
    mock.module("./lib/math.ts", () => ({ double: (n: number) => n * 10 }));
    const m = await import("./lib/math.ts");
    expect(m.double(2)).toBe(20);
  });
  test("a module that does not exist", async () => {
    mock.module("not-a-real-package", () => ({ default: 42, named: "n" }));
    const m = await import("not-a-real-package");
    expect(m.default).toBe(42);
    expect(m.named).toBe("n");
  });
  test("the static import updated too (live bindings, docs/test/mocks.mdx)", () => {
    expect(double(2)).toBe(20);
  });
});
