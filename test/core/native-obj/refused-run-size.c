/* Our own writing (small-c-1231, guard-sizes-0101): sizes that gcc 15.2 has and the analysis doesn't, or has larger: with --sizes-sure the unit is refused by its functions' names; without it they are
 * named beside the object (`sizes that gcc may know better`) and in ID.sizes.tsv. In front of a block gcc says 0 after a second step too, the analysis the unknown; behind a part's end and back again gcc counts on from
 * 0. What a call in the argument itself gives is known since lost-call-0102: `seated` isn't named, `sit` is, as with a local between.
 * nobj-with: --sizes-sure
 * nobj-mutant: sizes-loose
 * nobj-refused: sizes that gcc may know better: backed sit stepped
 */
typedef unsigned long ul;
struct hall { long door; int seats; int row[] __attribute__((counted_by(seats))); };
struct attic { char box[24]; char dust[40]; };
extern struct hall *hall(void); extern void stop(void), use(void *); extern void *fetch(ul n) __attribute__((alloc_size(1)));
#define CHECK(p, l, n) do { if (__builtin_dynamic_object_size(p, l) < (n)) stop(); } while (0)
static inline __attribute__((always_inline)) void sit(int *row, ul n) { CHECK(row, 1, n); }
void seated(ul n) { sit(hall()->row, n); }
void backed(ul n, long k, ul len) { char *p = fetch(n); p += 20; p -= k; CHECK(p, 0, len); use(p); }
void stepped(ul n, long i, long k, ul len) { struct attic *a = fetch(n); char *p = a->dust + i; use(p); p -= k; CHECK(p, 1, len); use(a); }
/* (and one that it has) */
void plain(ul n, ul len) { char *p = fetch(n); CHECK(p, 0, len); use(p); }
