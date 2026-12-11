// §15.10 (tail position calls), §11.4.3: a strict call in tail position reuses its frame; 200,000 deep runs in constant
// depth, below the call-depth limit only because of that.
'use strict';
function down(n) { if (n === 0) return 'bottom'; return down(n - 1); }
print(down(200000));
function even(n) { return n === 0 ? true : odd(n - 1); }
function odd(n) { return n === 0 ? false : even(n - 1); }
print(even(100001));
function viaAnd(n) { return n === 0 || viaAnd(n - 1); }
print(viaAnd(150000));
