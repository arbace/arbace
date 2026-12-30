/* Two blocks of different sizes put into a member: gcc 15.2 has at each read the one that it finds, and refuses the first; c2r has both, and refuses the function by name. The mutant has the
   text's last alone.
   Arbace's own, EPL-1.0. */
/* c2r-refused: f: an assertion c2r cannot decide: the call of short_of_room under a condition that asks __builtin_constant_p, where gcc inlines put */
/* c2r-printed: put */
/* c2r-gcc-refuses: call to 'short_of_room' declared with attribute error */
/* c2r-mutant: os-stored-last */
typedef unsigned long size;
extern void short_of_room(void) __attribute__((__error__("the box is smaller than what is put into it")));
void *box(size n) __attribute__((alloc_size(1), malloc));
void fill(void *to, const void *from, size n);
void look(void);
void lend(long **);
struct jar { int id; long *notes, *more; };
#define ALWAYS static inline __attribute__((__always_inline__))
ALWAYS void put(void *to, const void *from, size n) { if (__builtin_constant_p(n) && __builtin_object_size(to, 0) < n) short_of_room(); fill(to, from, n); }
long f(struct jar *to, struct jar *from, int k) { if (k) { to->notes = box(1000); put(to->notes, from->notes, 1024); } else { to->notes = box(1024); put(to->notes, from->notes, 1024); } return to->notes[1]; }
