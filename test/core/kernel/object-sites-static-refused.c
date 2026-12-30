/* A file's own scalar where gcc may know its number (doc/core/SPEC.md §15.55), beside object-sites-static.c: nothing writes it (`never`), the function itself does (`here`), or one that it
   calls and gcc inlines (`through`). gcc 15.2 makes all three calls at -O1 and -O2. Refused by name. Arbace's own, EPL-1.0. */
/* c2r-refused: never: an assertion c2r cannot decide */
/* c2r-refused: here: an assertion c2r cannot decide */
/* c2r-refused: through: an assertion c2r cannot decide */
/* c2r-printed: set limit other */
/* c2r-gcc-refuses: call to 'past' declared with attribute error: past the end */
/* c2r-mutant: sites-drop */
void past(void) __attribute__((__error__("past the end")));
static int seven = 7, cap, top;
static inline __attribute__((__always_inline__)) void set(int n) { top = n; }
void limit(int n) { cap = n; }
void other(int n) { set(n); }
int never(int n) { if (__builtin_constant_p(seven)) past(); return n + seven; }
int here(int n) { cap = 9; if (__builtin_constant_p(cap)) past(); return n; }
int through(int n) { set(9); if (__builtin_constant_p(top)) past(); return n; }
