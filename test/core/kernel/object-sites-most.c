/* A number with more than one value, one of which makes the assertion (doc/core/SPEC.md §15.55): gcc makes a path of its own for the known 9 in `split` and
   `picked` and stops the build, though the number may be the running program's too (gcc 16.2, -O1 and -O2); in `least9` it does not. c2r cannot say which, and
   refuses each by name. The mutant judges the running program's value alone. Arbace's own, EPL-1.0. */
/* c2r-refused: split: an assertion c2r cannot decide: the call of past under a condition that asks __builtin_constant_p, where gcc inlines bound */
/* c2r-refused: picked: an assertion c2r cannot decide: the call of past under a condition that asks __builtin_constant_p, where gcc inlines bound */
/* c2r-refused: least9: an assertion c2r cannot decide: the call of past under a condition that asks __builtin_constant_p, where gcc inlines bound */
/* c2r-printed: bound right */
/* c2r-gcc-refuses: call to 'past' declared with attribute error: past the end */
/* c2r-mutant: sites-value */
typedef unsigned long size;
void past(void) __attribute__((__error__("past the end")));
int ask(void);
static inline __attribute__((__always_inline__)) void bound(size n) { if (__builtin_constant_p(n) && n > 8) past(); }
int split(int k) { size n = ask(); if (k) n = 9; if (k) bound(n); return ask() + n; }
int picked(int k) { size n = ask(); if (k > 1) n = 9; switch (k) { case 4: bound(n); } return n; }
int least9(size n) { n = n < 9 ? n : 9; bound(n); return n; }
int right(size n) { n = n < 8 ? n : 8; bound(n); return n; }
