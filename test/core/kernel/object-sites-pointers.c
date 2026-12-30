/* Two calls that differ only in what a pointer names (doc/core/SPEC.md §15.55): the running program's in the first, a function of the unit in the
   second, which gcc follows into the assertion. c2r refuses it by name; before, it took the two for one call and dropped the assertion
   without a word. Arbace's own, EPL-1.0. */
/* c2r-refused: an assertion that may fail where gcc inlines apply, fits through a pointer: the call of too_large */
/* c2r-no-undef: too_large */
/* c2r-gcc-refuses: call to 'too_large' declared with attribute error: larger than its place */
/* c2r-mutant: sites-pointer */
/* c2r-mutant: sites-known */
typedef unsigned long size;
void too_large(void) __attribute__((__error__("larger than its place")));
typedef size sized(size);
static inline size fits(size n) { if (__builtin_constant_p(n) && n > 8) too_large(); return n; }
static inline __attribute__((__always_inline__)) size apply(sized *f, size n) { return f(n); }
extern sized *slot;
size handed(void) { return apply(slot, 13); }
size chosen(int c) { return apply(fits, 13) + c; }
