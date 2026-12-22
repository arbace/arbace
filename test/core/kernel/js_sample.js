// CR11's JavaScript sample (doc/core/SPEC.md §29.4; queue 782): a sloppy script, its IR (jsi lower) test/core/kernel/js_sample.ir
// and its unit test/core/kernel/js_sample.core. Most of the js dialect's families once: bindings, cells and captures, the global
// record and the records of run time (with, a direct eval), operators, properties, classes, iteration, the control ops,
// exceptions, generators and async functions.
var log = [];
function out(x) { log.push(String(x)); }

function counter(start) {
  let n = start;
  return { inc: () => ++n, get value() { return n; } };
}
var c = counter(1); c.inc(); out(c.value === 2);

function pick(o, k, d) { return o?.[k] ?? d; }
out(pick({ a: 1 }, 'a', 0) + pick(null, 'b', 5));

class Shape {
  #id = 0;
  static count = 0;
  constructor(name) { this.name = name; Shape.count++; this.#id = Shape.count; }
  get id() { return this.#id; }
  describe() { return `${this.name}#${this.id}`; }
}
class Square extends Shape {
  constructor(side) { super('square'); this.side = side; }
  describe() { return super.describe() + ':' + this.side * this.side; }
}
out(new Square(3).describe());

function* range(a, b) { for (let i = a; i < b; i++) yield i; }
var sum = 0;
outer: for (const x of range(0, 10)) {
  if (x === 7) break outer;
  if (x % 2) continue;
  sum += x;
}
out(sum);

for (var key in { p: 1, q: 2 }) out(key);

function classify(v) {
  switch (typeof v) {
    case 'number': return v > 0 ? 'pos' : 'nonpos';
    case 'string': return 'str';
    default: return 'other';
  }
}
out([1, -1, 'x', {}].map(classify).join(','));

function guarded(f) {
  try { return f(); }
  catch (e) { return 'caught ' + e.message; }
  finally { out('finally'); }
}
out(guarded(function () { throw new Error('boom'); }));

function onlyFinally() { try { return 1; } finally { out('cleanup'); } }
out(onlyFinally());

var scope = { w: 4 };
with (scope) { out(w * 2); }
out(eval('sum + 1'));

function args() { return arguments.length + [...arguments].reduce((a, b) => a + b, 0); }
out(args(1, 2, 3));

var { p, ...restObj } = { p: 1, q: 2, r: 3 };
out(p + Object.keys(restObj).length);
out(10n ** 3n);
out(/a+b/g.test('aaab'));
out(delete scope.w);

async function later(v) { var r = await Promise.resolve(v); return r * 2; }
later(21).then(out);
Promise.resolve().then(function () { print(log.join('|')); });
