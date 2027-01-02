/* Our own writing (guard-sizes-0101): the bytes behind a pointer that only the running program knows, __builtin_dynamic_object_size and __builtin_object_size at the levels 0 to 3.
 * Every answer is told to the other side (`see`), and gcc -O2 has the same ones. What gcc knows and the analysis doesn't: refused-run-size.c.
 * nobj-opts: -O2 -fstrict-flex-arrays=3
 * nobj-opts-arm64: -O2 -fstrict-flex-arrays=3
 * nobj-beside-arm64: gcc
 * nobj-regs: body
 * nobj-mutant: size-offset
 * nobj-mutant: size-counted
 * nobj-mutant: size-ahead
 * nobj-mutant: size-least
 * nobj-mutant: size-back
 * nobj-mutant: size-stale
 */
typedef unsigned long ul;
#define ALWAYS static inline __attribute__((always_inline))
extern void *fetch(ul bytes) __attribute__((alloc_size(1)));
extern void *rack(unsigned rows, unsigned each) __attribute__((alloc_size(1, 2)));
extern void see(int level, ul bytes), use(void *);
struct bunk { short beds; char tag[6]; int berth[]; };
struct hall { long door; int seats; char sign[20]; long key; int row[] __attribute__((counted_by(seats))); };
struct attic { char box[24]; int lamps[4]; char dust[40]; };
extern struct attic attic; extern struct hall *hall(void);
#define RUNS(p) do { see(0, __builtin_dynamic_object_size(p, 0)); see(1, __builtin_dynamic_object_size(p, 1)); see(2, __builtin_dynamic_object_size(p, 2)); see(3, __builtin_dynamic_object_size(p, 3)); } while (0)
#define ASK(p) do { see(0, __builtin_dynamic_object_size(p, 0)); see(1, __builtin_dynamic_object_size(p, 1)); see(2, __builtin_dynamic_object_size(p, 2)); see(3, __builtin_dynamic_object_size(p, 3)); \
	see(4, __builtin_object_size(p, 0)); see(5, __builtin_object_size(p, 1)); see(6, __builtin_object_size(p, 2)); see(7, __builtin_object_size(p, 3)); } while (0)
void counted(void) { struct hall *h = hall(); ASK(h->row); }
void counted_on(ul i) { struct hall *h = hall(); ASK(&h->row[i]); }
void given(ul n) { char *p = fetch(n); ASK(p); use(p); }
void given_two(unsigned n, unsigned m) { char *p = rack(n, m); ASK(p); use(p); }
void given_int(int n) { char *p = fetch(n + 1); ASK(p); use(p); }
void flexible(ul n) { struct bunk *b = fetch(sizeof *b + n * sizeof b->berth[0]); ASK(b->berth); use(b); }
void member(ul n) { struct attic *a = fetch(n); ASK(a->lamps); use(a); }
void member_first(ul n) { struct attic *a = fetch(n); ASK(a->box); use(a); }
void moved(ul n, ul i) { char *p = fetch(n); p += i; ASK(p); use(p); }
void moved_named(ul i) { ASK(attic.dust + i); }
void moved_back(ul n, int i) { char *p = fetch(n); p += 16; p -= i; ASK(p); use(p); }
void looped(ul n, int k) { char *p = fetch(n); for (int i = 0; i < k; i++) p += 3; ASK(p); use(p); }
void chosen(int k, ul n) { char *p; if (k) p = fetch(n); else p = attic.box; ASK(p); use(p); }
void chosen_blocks(int k, ul n, ul m) { char *p; if (k) p = fetch(n); else p = fetch(m); ASK(p); use(p); }
void either(int k) { char *p = k ? attic.box : attic.dust; RUNS(k ? attic.box : attic.dust); see(4, __builtin_object_size(p, 0)); see(5, __builtin_object_size(p, 1)); }
void unknown(char *p) { ASK(p); }
ALWAYS void inlined(char *p) { ASK(p); }
ALWAYS void inlined_run(char *p) { RUNS(p); }
ALWAYS void inlined_on(char *p, ul i) { inlined(p + i); }
ALWAYS void inlined_part(struct attic *a) { ASK(a->lamps); }
void handed(ul n) { char *p = fetch(n); inlined(p); use(p); }
void handed_on(ul n, ul i) { char *p = fetch(n); inlined_on(p, i); use(p); }
void handed_part(ul n) { struct attic *a = fetch(n); inlined_part(a); use(a); }
void handed_counted(void) { struct hall *h = hall(); inlined((char *)h->row); }
void handed_known(void) { inlined(attic.box); }
void handed_unknown(char *p) { inlined(p); }
__attribute__((noinline)) static void apart(char *p) { ASK(p); }
void not_inlined(ul n) { char *p = fetch(n); apart(p); use(p); apart(attic.dust); }
void stored_twice(ul n, ul m) { char *p = fetch(n); use(p); p = fetch(m); ASK(p); use(p); }
extern void stop(void);
void copy(ul n, const char *from, ul len) { char *p = fetch(n); if (__builtin_dynamic_object_size(p, 0) < len) stop(); __builtin_memcpy(p, from, len); use(p); }
/* parts, in front of them, and a block that ends within one */
void part_on(ul n, long i) { struct attic *a = fetch(n); RUNS(a->dust + i); use(a); }
void part_twice(ul n, long i, long k) { struct attic *a = fetch(n); char *p = a->dust + i; use(p); p -= k; RUNS(p); use(a); }
void handed_part_on(ul n, long i) { struct attic *a = fetch(n); inlined_run(a->dust + i); use(a); }
void handed_named(long i) { inlined_run(attic.dust + i); }
ALWAYS void back_again(char *p, long k) { inlined_run(p - k); }
void handed_back(ul n, long k) { char *p = fetch(n); p += 20; back_again(p, k); use(p); }
/* blocks that inline functions reckon */
ALWAYS void *rows(ul n, ul each) { ul b; if (__builtin_mul_overflow(n, each, &b)) return 0; return fetch(b); }
ALWAYS struct bunk *bunk(ul n) { return fetch(sizeof(struct bunk) + n * sizeof(int)); }
void by_rows(unsigned n, unsigned each) { int *p = rows(n, each); if (!p) return; ASK(p); inlined((char *)(p + 1)); use(p); }
void by_sum(ul n) { struct bunk *b = bunk(n); ASK(b->berth); inlined_on((char *)b, 6); use(b); }
/* a size behind more arguments than registers take, beside a structure by value, and beside an argument that writes */
struct pair { long a, b; };
ALWAYS void crowd(int a, int b, int c, int d, int e, int f, char *p, int g) { see(0, a + b * 2 + c * 3 + d * 4 + e * 5 + f * 6 + g * 7); inlined(p); }
ALWAYS void beside(struct pair s, char *p) { see(0, s.a - s.b); ASK(p); }
extern int count(void);
ALWAYS void after(char *p, int k) { see(0, k); inlined(p); }
void handed_crowd(ul n) { char *p = fetch(n); crowd(count(), 2, 3, 4, 5, 6, p + 1, 8); use(p); }
void handed_beside(ul n) { struct pair s = { 9, n }; char *p = fetch(n); beside(s, p); use(p); }
void handed_after(ul n) { char *p = fetch(n); after(p, count()); use(p); }
ALWAYS void deep(char *p, int k) { after(p + 2, k); }
void handed_deep(ul n, int k) { char *p; if (k) p = fetch(n); else p = fetch(n + 40); deep(p, k); use(p); }
/* a pointer given in an expression, and one given in a member */
struct shelf { char *jar; ul tins; };
extern struct shelf *shelf(void);
void in_place(ul n) { char *p; if ((p = fetch(n))) ASK(p + 1); use(p); }
void in_member(ul n) { struct shelf *s = shelf(); s->jar = fetch(n); ASK(s->jar); use(s->jar); }
