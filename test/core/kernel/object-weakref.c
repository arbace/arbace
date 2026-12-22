/* K3 (doc/core/SPEC.md §15.20): a weak reference to a name no unit defines, whose address is 0 in C and never null to rustc: refused by
   name, with the function that uses it. Arbace's own, EPL-1.0. */
/* c2r-refused: ask: a weak reference to absent_fn */
/* c2r-mutant: weak-ref */
extern int absent_fn(int v) __attribute__((weak));
int ask(int v) { return absent_fn ? absent_fn(v) : v + 1; }
