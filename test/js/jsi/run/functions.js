// §20.2.3 Function.prototype.call, apply, bind; §10.4.1 bound functions (name "bound f", length less the bound arguments,
// [[Construct]] passing to the target); §10.2.1.2 OrdinaryCallBindThis (sloppy this the global object, strict as given).
function f(a, b, c) { return this.k + a + b + c; }
var o = { k: 'k' };
print(f.call(o, 1, 2, 3) + ' ' + f.apply(o, [4, 5, 6]));
var g = f.bind(o, 'x');
print(g('y', 'z') + ' ' + g.name + ' ' + g.length);
function P(v) { this.v = v; }
var BP = P.bind(null, 7);
var p = new BP();
print(p.v + ' ' + (p instanceof P) + ' ' + (p instanceof BP));
function sloppy() { return this; }
function strict() { 'use strict'; return this; }
print((sloppy() === globalThis) + ' ' + (strict() === undefined) + ' ' + typeof sloppy.call(5));
var arrow = () => this;
print(arrow() === globalThis);
function rest(a, ...r) { return r.length; }
print(rest(1, 2, 3) + ' ' + rest.length);
function dflt(a, b = a + 1) { return b; }
print(dflt(1) + ' ' + dflt.length);
