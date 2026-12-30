/* An assertion that hangs on what the third caller up gives (doc/core/SPEC.md §15.55): the call before it hands a number that fits through the same
   three, and gcc refuses the unit for the second. c2r refuses by name the function that holds it. The mutant asks nothing of
   the callers, takes the first reading for all, and prints it. Arbace's own, EPL-1.0. */
/* c2r-refused: an assertion that fails where gcc inlines first, second, fits: the call of too_large */
/* c2r-no-undef: too_large */
/* c2r-gcc-refuses: call to 'too_large' declared with attribute error: larger than its place */
/* c2r-mutant: sites-depend */
typedef unsigned long size;
void too_large(void) __attribute__((__error__("larger than its place")));
#define ALWAYS inline __attribute__((__always_inline__))
static ALWAYS void fits(size n, const size place) { if (__builtin_constant_p(n) && place < n) too_large(); }
static ALWAYS size second(int k, size n) { fits(n, 8); return n + k; }
static ALWAYS size first(int k, size n) { return second(k + 1, n); }
size right(int k) { return first(k, 8); }
size wrong(int k) { return first(k, 9); }
