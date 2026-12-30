/* An assertion that fails where gcc inlines its function through a pointer it knows (doc/core/SPEC.md §15.55): `(*f) (9)`, `(&f) (9)`, a
   local's of one write. gcc refuses the unit, and c2r by name. The mutant reads the calls that name the function alone. Arbace's own, EPL-1.0. */
/* c2r-refused: an assertion that fails where gcc inlines fits: the call of too_large */
/* c2r-no-undef: too_large */
/* c2r-mutant: sites-named */
/* c2r-gcc-refuses: declared with attribute error: larger than its place */
typedef unsigned long size;
void too_large(void) __attribute__((__error__("larger than its place")));
static inline size fits(size n) { if (__builtin_constant_p(n) && n > 8) too_large(); return n; }
size right(size n) { return fits(n) + (*fits)(8); }
size pointed(void) { return (*fits)(9); }
size addressed(void) { return (&fits)(10); }
size held(void) { size (*const f)(size) = fits; return f(11); }
