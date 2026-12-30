/* gnu89's inline in an object (-fgnu89-inline): the word alone decides nothing, the option does (doc/core/SPEC.md §15.37): `extern inline` makes no symbol,
   `inline` makes one. The second unit is object-inline89.main.c. Arbace's own, EPL-1.0. */
/* c2r-flags: -fgnu89-inline */
/* c2r-same-undef */
/* c2r-mutant: inline-export */
extern inline __attribute__((__always_inline__)) int outside(int a) { return a + 1; }
int outside_called(int a) { return outside(a); }
int (*outside_address(void))(int) { return outside; }
inline int inside(int a) { return a + 2; }
int inside_called(int a) { return inside(a); }
extern inline int again(int a) { return a + 100; }
int again(int a) { return a + 3; }
