/* A place that the function called reads itself, its number fixed by a condition over the call (doc/core/SPEC.md §15.55): `if (level == 4) check ();` where check asks level,
   `if (p->n == 4) held (p);` where held asks its own q->n, two calls deep in `deep`. gcc takes the number along (15.2, -O1 and -O2) and makes the assertion's call; c2r took
   none and dropped it without a word. Refused by name. `other` asks another member.
   `v4` is refused too: gcc 15.2 has no number there either, but without its object c2r has to show that ("0 only where it is shown"), and does not where the other member may be the one that was asked, under another pointer's name. Arbace's own, EPL-1.0. */
/* c2r-refused: v1: an assertion c2r cannot decide: the call of past under a condition that asks __builtin_constant_p, where gcc inlines check */
/* c2r-refused: v2: an assertion c2r cannot decide: the call of past under a condition that asks __builtin_constant_p, where gcc inlines held */
/* c2r-refused: v3: an assertion c2r cannot decide: the call of past under a condition that asks __builtin_constant_p, where gcc inlines deep */
/* c2r-refused: v4: an assertion c2r cannot decide */
/* c2r-printed: check held deep over other */
/* c2r-gcc-refuses: call to 'past' declared with attribute error: past the end */
/* c2r-mutant: sites-path */
#define ALWAYS static inline __attribute__((__always_inline__))
#define KNOWN(x) __builtin_constant_p(x)
struct note { int n, m; };
int level;
void past(void) __attribute__((__error__("past the end")));
ALWAYS int check(int a) { if (KNOWN(level) && level == 4) past(); return a + level; }
ALWAYS int held(struct note *q) { if (KNOWN(q->n) && q->n == 4) past(); return q->m; }
ALWAYS int deep(struct note *q) { if (KNOWN(q->n) && q->n == 4) past(); return q->n; }
ALWAYS int over(struct note *r, int k) { return k + deep(r); }
ALWAYS int other(struct note *q) { if (KNOWN(q->m) && q->m == 4) past(); return q->m; }
int v1(int a) { if (level == 4) return check(a); return 0; }
int v2(struct note *p) { if (p->n == 4) return held(p); return 0; }
int v3(struct note *p) { if (p->n == 4) return over(p, 2); return 0; }
int v4(struct note *p) { if (p->n == 4) return other(p); return 0; }
