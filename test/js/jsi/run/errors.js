// §13.3.2 property access on undefined, §13.3.6 a call of a non-callable, §9.4.2 an unresolvable reference, §14.3.1 the
// temporal dead zone: each the error its clause names, caught.
function name(f) { try { f(); } catch (e) { return e.constructor === TypeError ? 'TypeError' : e.constructor === ReferenceError ? 'ReferenceError' : 'other'; } return 'none'; }
print(name(function () { var u; return u.x; }));
print(name(function () { var n = 1; n(); }));
print(name(function () { return notDeclared; }));
print(name(function () { tdz; let tdz = 1; }));
print(name(function () { 'use strict'; undeclaredAssign = 1; }));
print(name(function () { const c = 1; c = 2; }));
print(name(function () { null[0] = 1; }));
throw new TypeError('uncaught at the end');
