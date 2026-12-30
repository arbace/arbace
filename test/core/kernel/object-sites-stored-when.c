/* A block put into a member behind a condition: gcc 15.2 has no size at the read after it, and refuses the unit, which asks for one. c2r has the block's or the unknown, and refuses what hangs on which. The mutant has the block's.
   Arbace's own, EPL-1.0. */
/* c2r-refused: f: an assertion c2r cannot decide: the call of short_of_room under a condition that asks __builtin_constant_p, where gcc inlines known */
/* c2r-printed: known */
/* c2r-gcc-refuses: call to 'short_of_room' declared with attribute error */
/* c2r-mutant: os-stored-sure */
typedef unsigned long size;
extern void short_of_room(void) __attribute__((__error__("the box is smaller than what is put into it")));
void *box(size n) __attribute__((alloc_size(1), malloc));
void fill(void *to, const void *from, size n);
void look(void);
void lend(long **);
struct jar { int id; long *notes, *more; };
#define ALWAYS static inline __attribute__((__always_inline__))
ALWAYS void known(void *to, size n) { if (__builtin_constant_p(n) && __builtin_object_size(to, 0) == (size)-1) short_of_room(); fill(to, 0, n); }
long f(struct jar *to, struct jar *from, int k) { long *w = box(1024); if (k) to->notes = w; known(to->notes, 8); return from->notes[1]; }
