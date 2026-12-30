/* A number in a caller's local that an inline function reads through its pointer (doc/core/SPEC.md §15.55): the initializer's, which gcc finds there. c2r
   refuses the assertion's function by name, as where the local is the function's own. Arbace's own, EPL-1.0. */
/* c2r-refused: an assertion c2r cannot decide */
/* c2r-no-undef: too_large */
/* c2r-mutant: sites-drop */
/* c2r-gcc-refuses: declared with attribute error: larger than its place */
typedef unsigned long size;
void too_large(void) __attribute__((__error__("larger than its place")));
struct part { size n; int kind; };
static inline __attribute__((__always_inline__)) size fits(const struct part *p) { if (__builtin_constant_p(p->n) && p->n > 8) too_large(); return p->n; }
size lent(void) { struct part p = { 9, 1 }; return fits(&p); }
