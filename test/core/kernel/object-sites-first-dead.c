/* A static pointer that nothing but dead code writes: gcc 15.2 has what it holds from the start, too little room, and refuses the unit. c2r can't say that a write is dead, so it doesn't know the
   size, says so (a row `lost`) and refuses what hangs on it. The mutant is silent. (doc/core/SPEC.md §15.83) Arbace's own, EPL-1.0. */
/* c2r-refused: f: an assertion c2r cannot decide: the call of short_of_room under a condition that asks __builtin_constant_p */
/* c2r-refused: g: an assertion c2r cannot decide: the call of short_of_room under a condition that asks __builtin_constant_p */
/* c2r-printed: put turned off */
/* c2r-gcc-refuses: call to 'short_of_room' declared with attribute error */
/* c2r-lost: f g */
/* c2r-mutant: os-first-said */
typedef unsigned long size;
extern void short_of_room(void) __attribute__((__error__("the box is smaller than what is put into it")));
void *box(size n) __attribute__((alloc_size(1), malloc));
void fill(void *to, const void *from, size n);
#define ALWAYS static inline __attribute__((__always_inline__))
ALWAYS void put(void *to, const void *from, size n) { if (__builtin_constant_p(n) && __builtin_object_size(to, 0) < n) short_of_room(); fill(to, from, n); }
static long few[8];
static long *at = few;
static struct { int id; long *notes; } still = { 1, few };
ALWAYS void turned(int on) { if (on) { at = 0; still.notes = 0; } }
void off(void) { turned(0); }
long f(const long *from) { put(at, from, 128); return at[1]; }
long g(const long *from) { put(still.notes, from, 128); return still.notes[2]; }
