/* kernel-survey-2-1226 (doc/core/SPEC.md §15.60): a unit with nothing of its own, what a file under an option that is off leaves: types,
   declarations and inline functions nobody calls. gcc makes an object without a symbol; so is c2r's crate empty, and no C shim is written.
   Arbace's own, EPL-1.0. */
/* c2r-mutant: empty-unit */
/* c2r-same-undef */
struct pair { int a, b; };
extern int elsewhere(struct pair *p);
extern struct pair table[];
static inline int first(struct pair *p) { return elsewhere(p) + p->a; }
_Static_assert(sizeof(struct pair) == 8, "two ints");
