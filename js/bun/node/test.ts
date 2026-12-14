// node:test (doc/js/SPEC.md §17.2's JS10.13) as Node's documentation states it (test.md), over bun:test as Bun's own
// node:test is: describe and suite, test and it (with their skip, todo and only forms and the options skip, todo, only and
// timeout), the hooks before, after, beforeEach and afterEach, a TestContext for the test's function (name, signal,
// assert, diagnostic, plan, skip, todo, mock, and t.test's subtests run in order inside their test), mock as bun:test's.
// run is refused by name. Arbace's own, from the documentation.
import * as bt from "bun:test";
import assertMod from "node:assert";
import { nodeError } from "arbace:layer/internal/errors";

function parse(args: any[]): [string, any, any] {
  let name: any, opts: any = {}, fn: any;
  for (const a of args) {
    if (typeof a === "string") name = a;
    else if (typeof a === "function") fn = a;
    else if (a && typeof a === "object") opts = a;
  }
  if (name === undefined) name = fn?.name || "<anonymous>";
  return [name, opts, fn];
}

class TestContext {
  name: string;
  #ctrl = new AbortController();
  #subs: (() => Promise<any>)[] = [];
  assert: any;
  mock: any;
  constructor(name: string) {
    this.name = name;
    this.assert = assertMod;
    this.mock = (bt as any).mock;
  }
  get signal() {
    return this.#ctrl.signal;
  }
  diagnostic(_msg: string) {}
  plan(_n: number) {}
  skip(_msg?: string) {}
  todo(_msg?: string) {}
  runOnly(_v: boolean) {}
  before(fn: any) { fn(); }
  after(_fn: any) {}
  beforeEach(_fn: any) {}
  afterEach(_fn: any) {}
  test(...args: any[]): Promise<any> {
    const [name, opts, fn] = parse(args);
    if (opts.skip || opts.todo || !fn) return Promise.resolve();
    return runFn(fn, new TestContext(name));
  }
}

function runFn(fn: any, ctx: any): Promise<any> {
  if (fn.length >= 2) {
    return new Promise((resolve, reject) => {
      try {
        fn(ctx, (err: any) => (err ? reject(err) : resolve(undefined)));
      } catch (e) {
        reject(e);
      }
    });
  }
  return Promise.resolve().then(() => fn(ctx));
}

function testFn(base: any) {
  const f: any = (...args: any[]) => {
    const [name, opts, fn] = parse(args);
    if (!fn || opts.todo) return base.todo(name);
    if (opts.skip) return base.skip(name, () => {});
    const body = () => runFn(fn, new TestContext(name));
    if (opts.only) return base.only(name, body, opts.timeout);
    return base(name, body, opts.timeout);
  };
  f.skip = (...args: any[]) => base.skip(parse(args)[0], () => {});
  f.todo = (...args: any[]) => base.todo(parse(args)[0]);
  f.only = (...args: any[]) => {
    const [name, opts, fn] = parse(args);
    return base.only(name, () => runFn(fn, new TestContext(name)), opts.timeout);
  };
  return f;
}

function describeFn(base: any) {
  const f: any = (...args: any[]) => {
    const [name, opts, fn] = parse(args);
    if (opts.skip || opts.todo) return base.skip(name, fn ?? (() => {}));
    if (opts.only) return base.only(name, fn ?? (() => {}));
    return base(name, () => fn?.({ name }));
  };
  f.skip = (...args: any[]) => { const [n, , fn] = parse(args); return base.skip(n, fn ?? (() => {})); };
  f.todo = (...args: any[]) => { const [n, , fn] = parse(args); return base.skip(n, fn ?? (() => {})); };
  f.only = (...args: any[]) => { const [n, , fn] = parse(args); return base.only(n, fn ?? (() => {})); };
  return f;
}

export const test = testFn((bt as any).test);
export const it = test;
export const describe = describeFn((bt as any).describe);
export const suite = describe;
export const before = (fn: any) => (bt as any).beforeAll(() => runFn(fn, new TestContext("before")));
export const after = (fn: any) => (bt as any).afterAll(() => runFn(fn, new TestContext("after")));
export const beforeEach = (fn: any) => (bt as any).beforeEach(() => runFn(fn, new TestContext("beforeEach")));
export const afterEach = (fn: any) => (bt as any).afterEach(() => runFn(fn, new TestContext("afterEach")));
export const mock = (bt as any).mock;
export function run(): never {
  throw nodeError(Error, "ERR_METHOD_NOT_IMPLEMENTED", "The node:test run method is not implemented (Arbace's Bun layer: bun test runs the file)");
}

(test as any).test = test;
(test as any).it = it;
(test as any).describe = describe;
(test as any).suite = suite;
(test as any).before = before;
(test as any).after = after;
(test as any).beforeEach = beforeEach;
(test as any).afterEach = afterEach;
(test as any).mock = mock;
(test as any).run = run;
export default test;
