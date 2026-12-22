// CR11's JavaScript sample of the winds (doc/core/SPEC.md §29.4; queue 782's review, M5): a sloppy script whose
// iterator-guard (an array destructuring and a for-of left by break) and dispose-scope (a using declaration in a block) lower
// to dc.wind's three regions, the before and after empty.
var log = [];
function iter(n) {
  var i = 0;
  return { [Symbol.iterator]() { return this; },
           next() { return i < n ? { value: i++, done: false } : { value: undefined, done: true }; },
           return() { log.push('closed'); return { done: true }; } };
}
var [a, b] = iter(5);
log.push(a + b);
for (var x of iter(5)) { if (x === 2) break; }
log.push(x);
{
  using r = { [Symbol.dispose]() { log.push('disposed'); } };
  log.push('in scope');
}
print(log.join(' '));
