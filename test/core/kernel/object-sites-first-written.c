/* A static pointer that the unit writes, or whose address it hands on: what it holds from the start is no size that gcc 15.2 has then, and an assertion that asks for one stops the unit. c2r
   refuses what hangs on it. The mutant takes the first value for the pointer's. (doc/core/SPEC.md §15.83) Arbace's own, EPL-1.0. */
/* c2r-refused: f: an assertion c2r cannot decide: the call of short_of_room under a condition that asks __builtin_constant_p */
/* c2r-refused: g: an assertion c2r cannot decide: the call of short_of_room under a condition that asks __builtin_constant_p */
/* c2r-printed: known turn lend_it */
/* c2r-gcc-refuses: call to 'short_of_room' declared with attribute error */
/* c2r-lost: f g */
/* c2r-mutant: os-first-written */
typedef unsigned long size;
extern void short_of_room(void) __attribute__((__error__("the box is smaller than what is put into it")));
void *box(size n) __attribute__((alloc_size(1), malloc));
void fill(void *to, const void *from, size n);
void lend(long **);
#define ALWAYS static inline __attribute__((__always_inline__))
ALWAYS void known(void *to, size n) { if (__builtin_constant_p(n) && __builtin_object_size(to, 0) == (size)-1) short_of_room(); fill(to, 0, n); }
static long few[8];
static long *at = few, *lent = few;
void turn(long *p) { at = p; }
void lend_it(void) { lend(&lent); }
long f(void) { known(at, 8); return at[1]; }
long g(void) { known(lent, 8); return lent[2]; }
