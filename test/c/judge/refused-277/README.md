# After-tag 277 (879's review 5): two attributes ci did not apply, refused by name (queue 870's rule)

From the queue's data/879/review/ and the review's text; gcc 15.2's answers are main's (2026-12-20):

- al7.c: `int (__attribute__((alias("g"))) f(void));`, the alias in the parentheses around a function's declarator and its
  parameter list; gcc 0, ci faulted (139). Refused: "the attribute alias in the parentheses around a function's declarator".
- mode-type-name.c: `sizeof (int __attribute__ ((mode (DI))))`, gcc 8, ci 4. Refused: "the attribute mode in a type name".

`c.judge-test/refused-277` requires both refusals, and param-mode.c (a nameless parameter's `mode` in its specifiers, which
counts by queue 873's rule) not refused; gcc's run of param-mode.c is owed. The places ci does apply (an alias in parentheses around the name alone, `mode`
in a declarator's parentheses, on a declaration, on a nameless parameter) are test/c/judge/paren-attrs/'s fixtures, gcc's runs.
