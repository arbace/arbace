/* Our own writing (lost-call-0102): the bytes behind a pointer that a call gives and that is used in the same place, no local between, as gcc -O2 has them. A cloakroom: its pegs stand
 * in an array with its count, an inline function gives the address of one and rings the bell, and what is behind it is told to the other side (`see`); the bell rings once for each call.
 * nobj-opts: -O2 -fstrict-flex-arrays=3
 * nobj-opts-arm64: -O2 -fstrict-flex-arrays=3
 * nobj-beside-arm64: gcc
 * nobj-regs: body
 * nobj-mutant: size-counted-self
 * nobj-mutant: size-kept-stale
 * nobj-mutant: size-stale
 */
typedef unsigned long ul;
#define ALWAYS static inline __attribute__((always_inline))
extern void *chest(ul bytes) __attribute__((alloc_size(1)));
extern void see(int level, ul bytes), bell(int);
struct coat { short size; char lining[10]; };
struct peg { int number; struct coat coat; char ticket[9]; int hats[3]; };
struct cloakroom { long opened; char keeper[6]; int pegs; struct peg peg[] __attribute__((counted_by(pegs))); };
struct trunk { char lock[4]; struct peg spare[2]; };

ALWAYS void told(const void *const p) { see(0, __builtin_dynamic_object_size(p, 0)); see(1, __builtin_dynamic_object_size(p, 1)); }
ALWAYS struct peg *peg_of(struct cloakroom *c, int i) { bell(i); return &c->peg[i]; }
ALWAYS struct peg *still(struct cloakroom *c, int i) { return &c->peg[i]; }
ALWAYS struct peg *spare(ul n) { bell(7); return chest(n); }
ALWAYS struct peg *along(struct peg *p, int by) { return p + by; }

void local(struct cloakroom *c, int i) { struct peg *p = peg_of(c, i); told(p->ticket); told(&p->coat); }
void at_once(struct cloakroom *c, int i) { told(peg_of(c, i)->ticket); told(&still(c, i)->coat); told(peg_of(c, i)); }
void one_hat(struct cloakroom *c, int i) { told(&peg_of(c, i)->hats[1]); told(peg_of(c, i)->coat.lining); }
void either(struct cloakroom *c, int i, int j) { told((i < j ? peg_of(c, i) : still(c, j))->hats); }
void after_the_bell(struct cloakroom *c, int i) { told((bell(-1), peg_of(c, i))->ticket); told(({ bell(-2); peg_of(c, i); })->ticket); }
void two(struct cloakroom *c, struct cloakroom *d, int i) { told(peg_of(c, i)->ticket); told(peg_of(d, i)->ticket); }
void round_all(struct cloakroom *c, int n) { for (int i = 0; i < n; i++) told(peg_of(c, i)->ticket); }
void from_chest(ul n) { told(spare(n)->ticket); told(along(spare(n), 1)->ticket); told(along(along(spare(n), 1), 1)->hats); }
void from_trunk(ul n) { told(((struct trunk *)chest(n))->spare[1].ticket); }
void kept_too(ul n) { struct peg *p; told((p = spare(n))->ticket); told(p->hats); }
int numbers(struct cloakroom *c, int i) { return peg_of(c, i)->number + still(c, i + 1)->number; }
