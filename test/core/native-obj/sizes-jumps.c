/* Our own writing (sizes-order-0102): the bytes behind a pointer where an asm statement may jump over the store that gives it another, as gcc -O2 has them. A canal lock: the keeper lets a
 * barge through the upper gate or not (`gate`, an asm goto), and only where it went through does it get the small basin. What the jump brings to the label is the large one still. Whether a
 * count or a condition has changed by the time the sizes are written down is asked here too (`covers`, no fewer than are there): each is said to be unknown, where gcc has the number.
 * nobj-opts: -O2 -fstrict-flex-arrays=3
 * nobj-opts-arm64: -O2 -fstrict-flex-arrays=3
 * nobj-beside-arm64: gcc
 * nobj-mutant: sizes-jumps
 */
typedef unsigned long ul;
#define ALWAYS static inline __attribute__((always_inline))
#if defined(__aarch64__)
#define GATE(shut, past) asm goto("cbnz %w0, %l1" : : "r"(shut) : "memory" : past)
#else
#define GATE(shut, past) asm goto("test %0, %0; jnz %l1" : : "r"(shut) : "cc", "memory" : past)
#endif
struct barge { int tons; char name[12]; };
struct lock { long level; int barges; struct barge barge[] __attribute__((counted_by(barges))); };
extern void *basin(ul bytes) __attribute__((alloc_size(1)));
extern void see(ul bytes), covers(ul bytes, ul there), keep(void *);
extern char upper[700], lower[60]; char upper[700], lower[60];
ALWAYS void fill(const void *p, ul n) { ul b = __builtin_dynamic_object_size(p, 0); see(b); see(b < n); }
ALWAYS void fill_known(const void *p, ul n) { ul b = __builtin_object_size(p, 0); see(b); see(b < n); }
ALWAYS void room(const void *p, ul there) { covers(__builtin_dynamic_object_size(p, 0), there); }

void through(int shut) { char *p = basin(500); keep(p); GATE(shut, past); p = basin(90); keep(p); past: fill(p, 300); }
void through_known(int shut) { char *p = basin(500); keep(p); GATE(shut, past); p = basin(90); keep(p); past: fill_known(p, 300); }
void through_named(int shut) { char *p = upper; GATE(shut, past); p = lower; past: fill(p, 300); fill_known(p, 300); }
ALWAYS char *given(int shut) { char *p = basin(500); keep(p); GATE(shut, past); p = basin(90); keep(p); past: return p; }
void through_given(int shut) { room(given(shut), shut ? 500 : 90); }
void through_part(int shut, ul n) { struct lock *l = basin(sizeof *l + n * sizeof l->barge[0]); keep(l); GATE(shut, past); l = basin(sizeof *l + sizeof l->barge[0]); keep(l); past: l->barges = 2; fill(&l->level, 40); }
void twice(int shut, int late) { char *p = basin(500); keep(p); GATE(shut, past); p = basin(90); keep(p); GATE(late, past); p = basin(70); keep(p); past: fill(p, 80); }
void not_through(int shut) { char *p = basin(500); keep(p); GATE(shut, past); fill(p, 300); p = basin(90); keep(p); return; past: fill(p, 600); }

ALWAYS int sails(struct lock *l, int left) { l->barges = left; return left; }
ALWAYS void room_and(const void *p, int left, ul there) { covers(__builtin_dynamic_object_size(p, 0), there); see(left); }
void one_sails(struct lock *l) { room_and(l->barge, sails(l, 1), sizeof(struct barge)); }
ALWAYS struct barge *barges_then(struct lock *l, int left) { struct barge *b = l->barge; l->barges = left; return b; }
void counted_before(struct lock *l) { ul b = l->barges * sizeof(struct barge); room(barges_then(l, 1), b); }
ALWAYS struct barge *leaves(struct lock *l) { return &l->barge[--l->barges]; }
ALWAYS void one_stays(int **n) { **n = 1; }
ALWAYS struct barge *emptied(struct lock *l) { int *n __attribute__((cleanup(one_stays))) = &l->barges; return l->barge; }
ALWAYS struct barge *first(struct lock *l) { return l->barge; }
ALWAYS struct barge *third(struct lock *l) { return first(l) + 2; }
void last_leaves(struct lock *l) { room(leaves(l), sizeof(struct barge)); }
void all_leave(struct lock *l) { ul b = l->barges * sizeof(struct barge); const void *p = emptied(l); room(p, b); }
void third_on(struct lock *l) { room(third(l), (l->barges - 2) * sizeof(struct barge)); }
void either_basin(int wide) { ul there = wide ? 500 : 90; room(wide ? (wide = 0, basin(500)) : basin(90), there); see(wide); }
