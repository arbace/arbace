// mock and spyOn (JS11.4, js/bun/test.ts): a mock's record, its implementations and their order, the methods' receiver, a spy on a
// method, on a value and on an accessor, what restores it, and the matchers of calls. Arbace's own, from Bun's and Jest's
// documentation.
const { jest, mock, spyOn, expect } = (Bun as any).jest(import.meta.path);
const attempt = (f: () => any) => { try { const r = f(); return r === undefined ? "ok" : r; } catch (e: any) { return `${e.name} ${e.code ?? ""}: ${Bun.stripANSI(e.message).split("\n")[0]}`; } };

const add = mock(function add(a: number, b: number) { return a + b; });
console.log(add.name, add.length, add(1, 2), add.mock.calls, add.mock.results, add.mock.lastCall, Object.prototype.toString.call(add));
add.mockReturnValueOnce(9).mockImplementationOnce(() => 8).mockReturnValue(7);
console.log(add(), add(), add(), add());
add.mockReset();
console.log(add(1, 2), add.mock.calls.length, add.getMockImplementation());
console.log(attempt(() => add.mockReturnValue.call({}, 1)));

const boom = jest.fn(() => { throw new Error("boom"); });
console.log(attempt(boom), boom.mock.results[0].type);
const rejecting = jest.fn().mockRejectedValue(new Error("later"));
console.log(await rejecting().catch((e: Error) => e.message), await jest.fn().mockResolvedValueOnce(3)());
class Made { n: number; constructor(n: number) { this.n = n; } }
const Maker = mock(Made);
const made = new Maker(4);
console.log(made.n, Maker.mock.instances.length, Maker.mock.contexts.length);
const within = jest.fn(() => "outside");
console.log(within.withImplementation(() => "inside", () => { console.log(within()); }), within());

const obj: any = { greet(n: string) { return "hello " + n; }, value: 5, get got() { return 1; } };
const spy = spyOn(obj, "greet");
console.log(obj.greet("a"), spy.mock.calls.length, obj.greet === spy);
spy.mockImplementation(() => "spied");
console.log(obj.greet("b"));
spy.mockRestore();
console.log(obj.greet("c"), obj.greet === spy, spy.mock.calls.length);
const value = spyOn(obj, "value");
console.log(obj.value, value.mock.calls.length);
jest.restoreAllMocks();
console.log(obj.value, Object.getOwnPropertyDescriptor(obj, "value")!.writable);
console.log(attempt(() => spyOn(obj, "got")), "|", attempt(() => spyOn(obj)), "|", attempt(() => spyOn(null, "x")));
{
  using held = spyOn(obj, "greet").mockReturnValue("held");
  console.log(obj.greet("d"), held.mock.calls);
}
console.log(obj.greet("e"));

const called = jest.fn((x: any) => x);
called(1);
called(1, undefined);
called({ a: 1 });
const ok = (f: () => any) => attempt(() => { f(); }) === "ok";
console.log(ok(() => expect(called).toHaveBeenCalledWith(1, undefined)), ok(() => expect(called).toHaveBeenLastCalledWith({ a: 1 })), ok(() => expect(called).toHaveBeenNthCalledWith(1, 1, undefined)), ok(() => expect(called).toHaveBeenNthCalledWith(1, 1)));
console.log(ok(() => expect(called).toHaveReturnedTimes(3)), ok(() => expect(called).toHaveLastReturnedWith({ a: 1 })), attempt(() => expect(called).toHaveBeenCalledTimes(-1)));
console.log(attempt(() => expect(called).toHaveBeenCalled(1)), "|", attempt(() => expect(() => {}).toHaveBeenCalled()));
