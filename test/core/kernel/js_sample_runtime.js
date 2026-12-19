// CR11's JavaScript sample of code made at run time (doc/core/SPEC.md §29.15; queue 821): direct evals (sloppy, strict, in a
// function, nested, with a with), indirect evals, Function's bodies and a generator's, each unit jsi's front end makes as the run
// goes, lowered onto the core then (corejs's lowering at run time) and run by the evaluator; their try, finally, loops, labels,
// generators, awaits, classes and calls are the lowering's every path. The printed output is the verdict's: a call's arguments
// swapped or a finally dropped in that lowering prints otherwise.
var log = [];
function out(x) { log.push(String(x)); }

// a direct eval in a sloppy function: its var the function's, a closure over it, the completion value
function hoist() {
  var r = eval("var hv = 20; function hf(a, b) { return a + '-' + b; } hv + 1");
  return [r, hv, hf(1, 2), typeof hf].join(',');
}
out(hoist());

// a strict direct eval: its own variable environment
function strictEval() { "use strict"; eval("var sv = 3"); return typeof sv; }
out(strictEval());

// the caller's bindings read and written, a with around the eval
var gx = 5;
function withEval(o) { with (o) { return eval("w = w * 2; w + gx"); } }
var wo = { w: 7 };
out(withEval(wo) + ':' + wo.w);

// try, catch, finally, a label and a loop in eval's code
out(eval("var acc = []; outer: for (var i = 0; i < 4; i++) { try { if (i === 2) continue outer; if (i === 3) throw new Error('e' + i); acc.push(i); } catch (e) { acc.push(e.message); } finally { acc.push('f'); } } acc.join('')"));

// nested evals, a call's arguments in order
function args3(a, b, c) { return '' + a + b + c; }
out(eval("eval('args3(1, 2, 3)') + '/' + args3('x', 'y', 'z')"));

// indirect evals: the global scope, a global var made
var ind = eval;
ind("var gmade = 'global'; function gfun(p, q) { return q + p; }");
out(gmade + ':' + gfun('a', 'b') + ':' + (0, eval)("typeof hv"));

// Function's bodies: parameters, a closure, a generator, a class, a finally
var add = new Function("a", "b", "return a * 10 + b;");
out(add(4, 2));
var gen = new Function("return function* (n) { try { for (let i = 0; i < n; i++) yield i * i; } finally { out('gen done'); } };")();
out([...gen(4)].join(','));
var Cls = Function("return class K { constructor(v) { this.v = v; } get twice() { return this.v * 2; } static of(v) { return new K(v); } };")();
out(Cls.of(21).twice);
var tf = Function("x", "try { if (x) throw x; return 'none'; } catch (e) { return 'caught ' + e; } finally { out('tf finally'); }");
out(tf(0) + ';' + tf(9));

// for-of, destructuring, spread and template literals in code made at run time
out(eval("var s = 0; for (const [k, v] of Object.entries({ a: 1, b: 2, c: 3 })) s += v * k.charCodeAt(0); `sum ${s} ${[...'ab'].join('+')}`"));

// an async function made at run time, awaited
var af = eval("(async function (v) { var r = await Promise.resolve(v); try { await Promise.reject(new Error('no')); } catch (e) { r += e.message; } return r; })");
af('yes-').then(out);

// $262.evalScript (test262's host) when the host has it: a script's code made at run time
if (typeof $262 !== 'undefined' && $262.evalScript) { $262.evalScript("var esv = 'script'; esv"); out(esv); }

Promise.resolve().then(function () { return null; }).then(function () { print(log.join('|')); });
