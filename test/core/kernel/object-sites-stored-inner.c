/* A member written by an inlined function after its own store: gcc 15.2 has the size put there, and refuses the unit; c2r refuses the function by name. The mutant has the member's own store alone.
   Arbace's own, EPL-1.0. */
/* c2r-refused: f: an assertion c2r cannot decide: the call of short_of_room under a condition that asks __builtin_constant_p, where gcc inlines put */
/* c2r-printed: put set */
/* c2r-gcc-refuses: call to 'short_of_room' declared with attribute error */
/* c2r-mutant: os-stored-other */
typedef unsigned long size;
extern void short_of_room(void) __attribute__((__error__("the box is smaller than what is put into it")));
void *box(size n) __attribute__((alloc_size(1), malloc));
void fill(void *to, const void *from, size n);
void look(void);
void lend(long **);
struct jar { int id; long *notes, *more; };
#define ALWAYS static inline __attribute__((__always_inline__))
ALWAYS void put(void *to, const void *from, size n) { if (__builtin_constant_p(n) && __builtin_object_size(to, 0) < n) short_of_room(); fill(to, from, n); }
ALWAYS void set(struct jar *j, long *p) { j->notes = p; }
long f(struct jar *to, struct jar *from, int k) { to->notes = box(1024); set(to, box(1000)); put(to->notes, from->notes, 1024); return to->notes[k]; }
