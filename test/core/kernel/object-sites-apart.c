/* An assertion in a function gcc does not inline, or need not, whose call gives a number too large (doc/core/SPEC.md §15.55): gcc 15.2 at -O2
   carries it in (fortify-questions-5, `param_apart`). c2r refuses by name each function that calls so. The mutant drops the assertion, as c2r did, and
   prints the unit, which gcc refuses.
   Arbace's own, EPL-1.0. */
/* c2r-refused: an assertion that may fail where gcc carries what a call gives into apart: the call of too_large */
/* c2r-no-undef: too_large */
/* c2r-flags: -O2 */
/* c2r-gcc-refuses: call to 'too_large' declared with attribute error: larger than its place */
/* c2r-mutant: sites-apart */
typedef unsigned long size;
#define APART static __attribute__((__noinline__))
void too_large(void) __attribute__((__error__("larger than its place")));
#define SMALL(n) do { if (__builtin_constant_p(n) && (n) > 8) too_large(); } while (0)
APART size apart(size n) { SMALL(n); return n + 1; }
APART size through(size (*f)(size), size n) { return f(n) + 1; }
APART size below(size n) { SMALL(n); return n + 2; }
APART size above(size n) { return below(n + 1); }
size outside(size n) { SMALL(n); return n + 3; }
size once(void) { return apart(9); }
size pointed(void) { return through(apart, 10); }
size two(void) { return above(8); }
size external(void) { return outside(11); }
size right(size n) { return apart(8) + apart(n) + above(7) + outside(n); }
