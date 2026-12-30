/* An assertion past a label or a case (doc/core/SPEC.md §15.55): the text before it leaves where the number is large, but a jump comes
   there without that. gcc refuses the unit, and c2r the function by name. The mutant keeps what the text before a label says. Arbace's own, EPL-1.0. */
/* c2r-refused: an assertion c2r cannot decide */
/* c2r-no-undef: too_large */
/* c2r-mutant: sites-jump */
/* c2r-gcc-refuses: declared with attribute error: larger than its place */
typedef unsigned long size;
void too_large(void) __attribute__((__error__("larger than its place")));
#define ALWAYS static inline __attribute__((__always_inline__))
#define SMALL(n) do { if (__builtin_constant_p(n) && (n) > 8) too_large(); } while (0)
int seen(int);
ALWAYS int cased(const size n, int c) { switch (c) { case 1: if (n > 8) break; seen(1); case 2: SMALL(n); seen(2); } return c; }
ALWAYS int labelled(const size n) { if (n > 8) goto out; return seen(1); out: SMALL(n); return seen(2); }
int right(int c) { return cased(8, c) + labelled(8); }
int wrong_case(int c) { return cased(9, c); }
int wrong_label(void) { return labelled(9); }
