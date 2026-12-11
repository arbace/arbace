// Arbace's own JS1 case (doc/js/SPEC.md §8): a using declaration directly in a case clause is an early error, one in a
// block, a function or a class static block nested in the clause is not (queue 662's review: the reader rejected them).
/*---
description: using and await using in a block, a function and a static block inside a case clause
flags: [module]
---*/
switch (x) {
  case 1: {
    using a = b;
  }
  case 2:
    if (c) { using d = e; }
    { await using f = g; }
  default:
    (function () { using h = i; })();
    (async () => { await using j = k; })();
    class C { static { using l = m; } }
}
