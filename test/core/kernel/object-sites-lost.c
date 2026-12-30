/* A number that gcc knows beside one the running program writes (doc/core/SPEC.md §15.55): the running one may be anything, so a condition that reads it is not
   decided by the known one. gcc 16.2 makes each call here, at -O1 and -O2; c2r took the known number for the only one and dropped them without a word.
   Refused by name. The mutant takes it so again. Arbace's own, EPL-1.0. */
/* c2r-refused: one: an assertion c2r cannot decide: the call of past under a condition that asks __builtin_constant_p, where gcc inlines strict */
/* c2r-refused: two: an assertion c2r cannot decide: the call of past under a condition that asks __builtin_constant_p, where gcc inlines few */
/* c2r-refused: twice: an assertion c2r cannot decide */
/* c2r-refused: held: an assertion c2r cannot decide */
/* c2r-refused: put: an assertion c2r cannot decide */
/* c2r-refused: kept: an assertion c2r cannot decide */
/* c2r-refused: aimed: an assertion c2r cannot decide */
/* c2r-printed: strict few set right */
/* c2r-gcc-refuses: call to 'past' declared with attribute error: past the end */
/* c2r-mutant: sites-lost */
typedef unsigned long size;
void past(void) __attribute__((__error__("past the end")));
int ask(void);
struct note { int on; };
#define KNOWN(x) __builtin_constant_p(x)
static inline __attribute__((__always_inline__)) void strict(size n, int on) { if (KNOWN(n) && on) past(); }
static inline __attribute__((__always_inline__)) void few(size n, size least) { if (KNOWN(n) && least < 4) past(); }
int one(int k) { int on = 0; if (k) on = ask(); strict(4, on); return k; }
int two(size n) { few(4, n < 8 ? n : 8); return ask(); }
int twice(int c, int n) { int x = 8; if (c) x = n; if (x < 4 && KNOWN(sizeof(x) + (c, 0))) past(); return x; }
int held(int k) { int n = 4, m; m = n; if (k) n = ask(); if (KNOWN(m) && n > 16) past(); return k; }
static void set(size *p) { *p = 9; }
int put(int k) { size n; set(&n); if (KNOWN(n) && n > 8) past(); return ask() + n + k; }
int kept(struct note *p, int k) { if (k) p->on = 0; if (KNOWN(sizeof(*p)) && p->on) past(); return ask() + p->on; }
int aimed(int k) { size n, *p = &n; *p = 9; if (KNOWN(n) && n > 8) past(); return ask() + n + k; }
int right(int k) { int on = 0; strict(4, on); few(k, 1); few(4, 5); return k; }
