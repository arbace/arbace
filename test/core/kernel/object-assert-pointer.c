/* kernel-survey-2-1226 (doc/core/SPEC.md §15.60): a compile-time assertion, a call of a function gcc's `error` attribute names under a condition that asks
   __builtin_constant_p, that reads a local whose type names a structure: a pointer to one, one qualified, a pointer to a union. c2r decoded the
   type to see whether the local is volatile, met the structure's record and stopped at the whole unit, in an exception of its own.
   Arbace's own, EPL-1.0. */
/* c2r-mutant: assert-fold-volatile */
/* c2r-same-undef */
struct node { struct node *next; int v; };
union word { int i; struct node *n; };
extern void broken(void) __attribute__((error("the assertion does not hold")));
extern int seen(void *);
/* false whatever gcc knows of the pointer */
#define SIZED(p, n) do { if ((__builtin_constant_p((p) == 0) ? 1 : 2) > 2 || sizeof(*(p)) != (n)) broken(); } while (0)
#define NEVER(c) do { if (__builtin_constant_p(c) && (c)) broken(); } while (0)
int through(struct node *p) { struct node *q = p; SIZED(q, 16); return q->v; }
int own(int v) { struct node n = { 0, v }, *q = &n; SIZED(q, 16); return seen(q) + q->v; }
int qualified(const struct node *p) { const struct node *const q = p; SIZED(q, 16); return q->v + 1; }
int united(union word *w) { union word *q = w; SIZED(q, 8); return q->i; }
int fast(struct node *p) { struct node *volatile q = p; return q == p; }
int plain(int k) { int n = 4; NEVER(n != 4); return k * n; }
/* a volatile local: gcc has no number of it */
int unsure(int v) { volatile int k = 5; NEVER(k == 5); return k + v; }
