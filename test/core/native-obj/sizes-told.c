/* Our own writing (guard-sizes-0101): where gcc 15.2 -O2 knows a size better than the analysis (refused-run-size.c names such functions): the unknown in front of a part or a block, where a second step led and gcc has 0
 * or, behind the part, counts on from there. `seated`, of what a call in the argument itself gives, differed too until lost-call-0102. The difference is held as it is, so that it grows no other way.
 * nobj-opts: -O2 -fstrict-flex-arrays=3
 * nobj-opts-arm64: -O2 -fstrict-flex-arrays=3
 * nobj-beside-arm64: gcc
 * nobj-differs: < backed 0 < stepped 0 0 3 > backed -1 > stepped -1 -1 0
 * nobj-mutant: size-front
 */
typedef unsigned long ul;
struct hall { long door; int seats; int row[] __attribute__((counted_by(seats))); };
struct attic { char box[24]; char dust[40]; };
extern struct hall *hall(void); extern void see(ul), use(void *); extern void *fetch(ul n) __attribute__((alloc_size(1)));
#define SIZE(p, l) see(__builtin_dynamic_object_size(p, l))
static inline __attribute__((always_inline)) void sit(int *row) { SIZE(row, 1); }
void seated(void) { sit(hall()->row); }
void backed(ul n, long k) { char *p = fetch(n); p += 20; p -= k; SIZE(p, 0); use(p); }
void stepped(ul n, long i, long k) { struct attic *a = fetch(n); char *p = a->dust + i; use(p); p -= k; SIZE(p, 1); use(a); }
