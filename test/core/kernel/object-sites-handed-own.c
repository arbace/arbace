/* A size that c2r alone reads, by what an object holds from the start, by a store just before, or of an array from an index the running program has, handed to a function with an assertion
   (doc/core/SPEC.md §15.55, §15.83): the number by which the assertion is judged is the one that the text hands. In `stow_first` and `stow_given` it is no less than is asked for, so the text comes to the
   call at neither; in `stow_turn` it is what is left of the array when the program runs, no constant to the text, which gcc 15.2 sees to be never too little. Judged beside gcc's own object of this file.
   Arbace's own, EPL-1.0. */
/* c2r-lost: stow_given */
/* c2r-flags: -O2 */
/* c2r-gcc-object */
/* c2r-mutant: text-handed */
#define ALWAYS static inline __attribute__((__always_inline__))
#define KNOWN(x) __builtin_constant_p(x)
typedef unsigned long size;
void spills(void) __attribute__((__error__("more than the barn holds")));
void rots(void) __attribute__((__error__("past the crate's end")));
struct barn { unsigned doors; int hands; };
struct load { long sacks[3]; };
struct cart { long wheels; struct load *top; };
struct crate { long mark; char eggs[8]; long tail; };
struct shed { struct load *at; };
int look(struct barn *);
void *fetch(size) __attribute__((__alloc_size__(1)));
void carry(void *, size);
static struct load store;
static const struct shed shed = { &store };
#define BOLTED(b) (KNOWN((b)->doors) ? ((b)->doors & 1) : look(b))
ALWAYS void weigh(size n, size room) { if (KNOWN(n) && room < n) spills(); }
ALWAYS void weigh_turn(size eggs, size room) { if (KNOWN(eggs - room) && eggs > room) rots(); }
int stow_first(struct barn *b) { if (BOLTED(b)) return -1; weigh(24, __builtin_object_size(shed.at, 0)); carry(shed.at, 24); return b->hands; }
int stow_given(struct barn *b, struct cart *c) { if (BOLTED(b)) return -2; c->top = fetch(24); weigh(24, __builtin_object_size(c->top, 0)); carry(c->top, 24); return b->hands; }
int stow_turn(struct barn *b, struct crate *p, unsigned i) { if (BOLTED(b)) return -3; weigh_turn(4, __builtin_dynamic_object_size(&p->eggs[i & 3], 1)); carry(&p->eggs[i & 3], 4); return b->hands; }
