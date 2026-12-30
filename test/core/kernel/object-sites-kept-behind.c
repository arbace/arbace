/* A size put into memory through a pointer to the place, `*at = v`, and read by the place's name, and the other way round: gcc 15.2 has it, too little room, and refuses the unit. c2r says that it
   doesn't know (a row `lost` each). The mutant looks at the places' names alone and is silent (doc/core/SPEC.md §15.83). Arbace's own, EPL-1.0. */
/* c2r-refused: by_address: an assertion c2r cannot decide: the call of short_of_room under a condition that asks __builtin_constant_p */
/* c2r-refused: at_address: an assertion c2r cannot decide: the call of short_of_room under a condition that asks __builtin_constant_p */
/* c2r-printed: put not_lent */
/* c2r-gcc-refuses: call to 'short_of_room' declared with attribute error */
/* c2r-lost: by_address at_address */
/* c2r-mutant: os-kept-behind */
typedef unsigned long size;
extern void short_of_room(void) __attribute__((__error__("the box is smaller than what is put into it")));
void *box(size n) __attribute__((alloc_size(1), malloc));
void fill(void *to, const void *from, size n);
struct jar { int id; long *notes, *more; };
#define ALWAYS static inline __attribute__((__always_inline__))
ALWAYS void put(void *to, const void *from, size n) { if (__builtin_constant_p(n) && __builtin_object_size(to, 0) < n) short_of_room(); fill(to, from, n); }
void by_address(struct jar *to, struct jar *from) { long **at = &to->notes; *at = box(1000); put(to->notes, from->notes, 1024); }
void at_address(struct jar *to, struct jar *from) { long **at = &to->notes; to->notes = box(1000); put(*at, from->notes, 1024); }
void not_lent(long **at, struct jar *to, struct jar *from) { *at = box(1000); put(to->more, from->notes, 1024); }
