// Arbace's own JS1 case (doc/js/SPEC.md §8): an await using declaration directly in a case clause's statement list is an early error.
/*---
description: await using directly in a case clause, after a nested block
negative:
  phase: parse
  type: SyntaxError
flags: [module]
---*/
switch (x) {
  default:
    { await using a = b; }
    await using c = d;
}
