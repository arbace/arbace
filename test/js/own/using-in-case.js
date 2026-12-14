// Arbace's own JS1 case (doc/js/SPEC.md §8): a using declaration directly in a case clause's statement list is an early error.
/*---
description: using directly in a case clause
negative:
  phase: parse
  type: SyntaxError
flags: [module]
---*/
switch (x) {
  case 1: {
  }
  using a = b;
}
