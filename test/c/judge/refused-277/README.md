# After-tag 277 (879's review 5): two attributes ci did not apply, refused by name (queue 870's rule)

From the queue's data/879/review/ and the review's text; gcc 15.2's answers are main's (2026-12-20):

- al7.c: `int (__attribute__((alias("g"))) f(void));`, the alias in the parentheses around a function's declarator and its
  parameter list; gcc 0, ci faulted (139). Refused: "the attribute alias in the parentheses around a function's declarator".
- mode-type-name.c: `sizeof (int __attribute__ ((mode (DI))))`, gcc 8, ci 4. Refused: "the attribute mode in a type name".

`c.judge-test/refused-277` requires both refusals, and param-mode.c (a nameless parameter's `mode` in its specifiers, which
counts by queue 873's rule) not refused and its status gcc's, 0.

gcc 15.2's runs (queue 884: data/880/for-gcc/277, the main host's of 2026-12-20, `gcc -std=gnu23 -O0 -w`, linked and run; clang
23.1.5's beside): al7.c 0 (clang 0), mode-type-name.c 0 (clang 1), the review's al6.c 0 (clang 0; al7's declaration after an
object alias), its m.c 68 (clang 48: `mode`, `vector_size` and `aligned` on type names summed), param-mode.c (p3.c there) 0
(clang 0). The four ci refuses stay refused by name, on purpose (queue 870's rule: an attribute ci does not apply is refused
by name, never taken and ignored): they run with gcc's answers only once ci applies `alias` in a function declarator's
parentheses and `mode` in a type name, which is not this queue's. The places ci does apply (an alias in parentheses around the name alone, `mode`
in a declarator's parentheses, on a declaration, on a nameless parameter) are test/c/judge/paren-attrs/'s fixtures, gcc's runs.
