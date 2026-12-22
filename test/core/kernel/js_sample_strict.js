'use strict';
// CR11's JavaScript sample, strict (doc/core/SPEC.md §29.4; queue 782): a script whose directive makes the unit strict (its
// header's :strictness :strict, its :key jsi's at strictness 1), strict tail calls and a derived constructor's return.
function even(n) { return n === 0 ? true : odd(n - 1); }
function odd(n) { return n === 0 ? false : even(n - 1); }
class Base { constructor() { this.tag = 'base'; } }
class Derived extends Base { constructor() { super(); return; } }
var d = new Derived();
var gen = (function* () { const x = yield 1; yield* [x, x + 1]; })();
gen.next();
var got = [gen.next(5).value, gen.next().value];
print(even(10001) + ' ' + d.tag + ' ' + got.join(','));
