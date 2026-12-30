/* A lamp is given a large jug of oil and a small one for its wick, 1200 bytes and 700, and the assertion after them asks 950 of the small one: gcc 15.2 refuses the unit, and c2r the function by name (doc/core/SPEC.md §15.83; object-sites-stored.c has the ones that are decided). The mutant says that gcc knows nothing of it, and prints it.
   The task is this file's own. Arbace's own, EPL-1.0. */
/* c2r-refused: fuel: an assertion c2r cannot decide: the call of dry under a condition that asks __builtin_constant_p, where gcc inlines lasts */
/* c2r-printed: lasts */
/* c2r-gcc-refuses: call to 'dry' declared with attribute error */
/* c2r-mutant: os-lost */
typedef unsigned long size;
extern void dry(void) __attribute__((__error__("the oil is gone before the night is")));
char *jug(size n) __attribute__((alloc_size(1), malloc));
struct lamp { int nights; char *oil, *wick; };
#define ALWAYS static inline __attribute__((__always_inline__))
ALWAYS int lasts(const void *oil, size night) { if (__builtin_constant_p(night) && night > __builtin_object_size(oil, 0)) dry(); return night / 50; }
int fuel(struct lamp *l, int hours) { char *large = jug(1200), *small = jug(700); l->nights++; l->oil = large; l->wick = small; int left = lasts(l->wick, 950); l->oil[hours] = 'o'; return left + l->nights; }
