// §14.7.4.2 CreatePerIterationEnvironment: each iteration of a for with let has its own binding; §10.2 closures capture
// bindings, not values.
var fs = [];
for (let i = 0; i < 3; i++) { fs[i] = function () { return i; }; }
print('' + fs[0]() + fs[1]() + fs[2]());
var gs = [];
for (var j = 0; j < 3; j++) { gs[j] = function () { return j; }; }
print('' + gs[0]() + gs[1]() + gs[2]());
function counter() { var c = 0; return { inc: function () { return ++c; }, get: () => c }; }
var k = counter(); k.inc(); k.inc();
print(k.get());
let hs = [];
for (let x in { a: 1, b: 2 }) hs.length = hs.length, hs[hs.length] = () => x;
print(hs[0]() + hs[1]());
