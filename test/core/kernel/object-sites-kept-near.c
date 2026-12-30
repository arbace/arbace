/* A size put into memory by one function and asked for in another, which gcc 15.2 has together once it inlines: by a helper called before, by a caller. It knows that there is too little room and
   refuses the unit; c2r says that it doesn't know (a row `lost` each). A function that gcc keeps apart puts nothing there that it sees. The mutant looks at the function that reads alone, and is
   silent (doc/core/SPEC.md §15.83). Arbace's own, EPL-1.0. */
/* c2r-refused: by_helper: an assertion c2r cannot decide: the call of short_of_room under a condition that asks __builtin_constant_p */
/* c2r-refused: by_caller: an assertion c2r cannot decide: the call of short_of_room under a condition that asks __builtin_constant_p */
/* c2r-refused: by_both: an assertion c2r cannot decide: the call of short_of_room under a condition that asks __builtin_constant_p */
/* c2r-printed: put set apart inside set_in alone by_apart */
/* c2r-gcc-refuses: call to 'short_of_room' declared with attribute error */
/* c2r-mutant: os-kept-near */
typedef unsigned long size;
extern void short_of_room(void) __attribute__((__error__("the box is smaller than what is put into it")));
void *box(size n) __attribute__((alloc_size(1), malloc));
void fill(void *to, const void *from, size n);
struct jar { int id; long *notes, *more; };
#define ALWAYS static inline __attribute__((__always_inline__))
ALWAYS void put(void *to, const void *from, size n) { if (__builtin_constant_p(n) && __builtin_object_size(to, 0) < n) short_of_room(); fill(to, from, n); }
ALWAYS void set(struct jar *j, long *p) { j->notes = p; }
__attribute__((__noinline__)) void apart(struct jar *j) { j->more = box(1000); }
ALWAYS void inside(struct jar *j, struct jar *from) { put(j->notes, from->notes, 1024); }
static void set_in(struct jar *j) { set(j, box(1000)); }
void by_helper(struct jar *to, struct jar *from) { set(to, box(1000)); put(to->notes, from->notes, 1024); }
void by_caller(struct jar *to, struct jar *from) { to->notes = box(1000); inside(to, from); }
void by_both(struct jar *to, struct jar *from) { set_in(to); inside(to, from); }
void alone(struct jar *to, struct jar *from) { put(to->more, from->notes, 1024); }
void by_apart(struct jar *to, struct jar *from) { apart(to); put(to->more, from->notes, 1024); }
