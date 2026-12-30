/* The bytes behind an address that a step of the running program's led to before the start of the part it was in: none to gcc 15.2, by an int or a long, of an array's element where it stands or of a pointer kept and moved, so a check stops what would
   write in front of it (doc/core/SPEC.md §15.83). Where the step is a number, gcc has the whole part's bytes there, which c2r says is lost, and where it goes round, what is left of the round's before: the unknown, and a row `wide`. A piano's keys, counted from
   any key downwards; written from that idea alone, judged with object-bytes-under.main.c, against gcc 15.2's object. Arbace's own, EPL-1.0. */
/* c2r-flags: -O2 -fstrict-flex-arrays=3 */
/* c2r-gcc-object */
/* c2r-rows: wide moved_twice walked_down */
/* c2r-lost: lower_by_four rest */
/* c2r-mutant: run-under */
/* c2r-mutant: run-one-of */
#define PART(p) (long)__builtin_dynamic_object_size(p, 1)
#define ALL(p) (long)__builtin_dynamic_object_size(p, 0)
typedef unsigned long size;
struct piano { short pedals[4]; char keys[88]; int here; long tuned; };
static struct piano grand;
void *built(size n) __attribute__((__alloc_size__(1)));
void look(void *);
long from_key(struct piano *p, int down) { return PART(&p->keys[down]); }
long from_first(struct piano *p, long down) { return PART(p->keys + down); }
long from_here(struct piano *p) { return PART(&p->keys[p->here]); }
long moved(struct piano *p, int down) { char *k = p->keys; k += down; return PART(k); }
long moved_twice(struct piano *p, int one, int two) { char *k = p->keys + one; k += two; return PART(k); }
long known_piano(int down) { look(&grand); return PART(&grand.keys[down]) * 1000 + ALL(&grand.keys[down]); }
long known_first(int down) { return PART(grand.keys + down); }
long built_piano(size n, int down) { struct piano *p = built(n); return PART(p->keys + down); }
/* an array that a member counts, where a number leads out of it as well */
struct song { int notes; char at[] __attribute__((__counted_by__(notes))); };
long from_note(struct song *s, int down) { return PART(s->at + down) * 1000 + PART(&s->at[down]); }
long two_before(struct song *s) { return PART(s->at - 2); }
/* handed to an inline function that asks and moves on: neither the piano's bytes nor the keys' come with it here, which the row `lost` says */
static inline __attribute__((__always_inline__)) long rest(char *k, int on) { return PART(k + on); }
long handed(struct piano *p, int down, int on) { return (size)rest(&p->keys[down], on) >= 60; }
/* what isn't one step of the running program's */
long lower_by_four(struct piano *p) { return (size)PART(p->keys - 4) >= 88; }
long walked_down(struct piano *p, int n) { char *k = p->keys; while (n--) k--; return PART(k) > 0; }
long walked_up(struct piano *p, int n) { char *k = p->keys; while (n--) k++; return PART(k); }
