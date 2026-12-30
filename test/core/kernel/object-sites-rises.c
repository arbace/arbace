/* A function that calls itself with a larger number, too large at the second call (doc/core/SPEC.md §15.55): gcc inlines the function into itself, and
   keeps the call (15.2, -O1 and -O2; the result goes on to `more`, or the function would be a loop to gcc, and the call gone). c2r refuses it by name. Arbace's own, EPL-1.0. */
/* c2r-refused: an assertion that may fail where gcc inlines rises, rises, fits: the call of too_large */
/* c2r-no-undef: too_large */
/* c2r-gcc-refuses: call to 'too_large' declared with attribute error: larger than its place */
/* c2r-mutant: sites-depend */
typedef unsigned long size;
void too_large(void) __attribute__((__error__("larger than its place")));
static inline __attribute__((__always_inline__)) void fits(size n, const size place) { if (__builtin_constant_p(n) && place < n) too_large(); }
size more(size);
static inline size rises(size n) { fits(n, 8); return n < 9 ? more(rises(n + 4)) : n; }
size risen(void) { return rises(5); }
