/* object-sites-acts-never.c's control (doc/core/SPEC.md §15.55): the arm that the text never comes to calls a function that counts, writes or asks another unit, and gcc comes there where it knows the number: in `tallied` it does (15.2, -O2), and `tally` is another. The call of `past` is made by neither, but
   what the condition does is another run: each is left to C by name. Arbace's own, EPL-1.0. */
/* c2r-refused: tallied: an assertion c2r cannot decide: the condition of the call of past does something by an answer of __builtin_constant_p */
/* c2r-refused: written: an assertion c2r cannot decide: the condition of the call of past does something by an answer of __builtin_constant_p */
/* c2r-refused: asked: an assertion c2r cannot decide: the condition of the call of past does something by an answer of __builtin_constant_p */
/* c2r-printed: reckoned */
/* c2r-mutant: text-effect */
#define KNOWN(x) __builtin_constant_p(x)
void past(void) __attribute__((__error__("more than the barn holds")));
extern int tally;
int ask(int);
static inline __attribute__((__always_inline__)) int counted(unsigned n) { tally++; return n + n; }
int tallied(void) { unsigned n = 9; if (KNOWN(n) && (KNOWN(n + tally) ? 1 : counted(n)) > 40) past(); return n; }
int written(int *p) { unsigned n = 9; if (KNOWN(n) && (KNOWN(n + tally) ? 1 : (*p = 4)) > 40) past(); return n; }
int asked(void) { unsigned n = 9; if (KNOWN(n) && (KNOWN(n + tally) ? 1 : ask(n) & 7) > 40) past(); return n; }
int reckoned(unsigned m) { unsigned n = 9; if (KNOWN(n) && (KNOWN(n + tally) ? 1 : (m & 7)) > 40) past(); return n; }
