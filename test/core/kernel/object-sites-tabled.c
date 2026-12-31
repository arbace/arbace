/* An assertion whose function is reached through a constant table with numbers that fit, and through a pointer nobody knows, or a static not const, with any
   (doc/core/SPEC.md §15.55): none of these calls is kept. Apart from object-sites.c, since a call through a pointer names core's panic.
   `most` is left to C: gcc 15.2 has no number there either, but without its object c2r has to show that ("0 only where it is shown"), and does not for a number that has chosen the row of the table as well. `tabled` and `unfollowed` are printed and call it. Arbace's own, EPL-1.0. */
/* c2r-switch: C2R_LEAVE */
/* c2r-refused: an assertion c2r cannot decide */
/* c2r-left: most */
/* c2r-no-undef: too_large */
typedef unsigned long size;
void too_large(void) __attribute__((__error__("larger than its place")));
static inline __attribute__((__always_inline__)) size most(const int n) { if (__builtin_constant_p(n) && n < 5) too_large(); return n; }
static size (*const through[])(int) = { most, 0 };
size tabled(int n, size (*f)(int)) { return through[0](7) + through[n & 1 ? 0 : 0](n) + f(1); }
/* a table and a structure that are not const: gcc does not follow them (fortify-questions-5) */
static size (*plain[])(int) = { 0, most };
static struct { int kind; size (*check)(int); } held = { 1, most };
size unfollowed(void) { return plain[1](3) + held.check(4); }
