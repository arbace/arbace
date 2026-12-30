/* seg-gs-1225 (doc/core/SPEC.md §15.35): gcc's named address spaces on x86-64: an object declared in one lies
   at its address from the segment's base, and so does each part of it and all a pointer into it reaches; each processor's own copy
   of a variable is kept so. Rust has no such pointer: an access is one asm! of its size. The harness lays two copies of the unit's
   section elsewhere and points gs at one, then at the other: an access that loses the space reads the first contents, which no copy
   holds. Arbace's own, EPL-1.0. */
/* c2r-text: gs:[{p}] */
/* c2r-text: options(pure, readonly, nostack, preserves_flags) */
/* c2r-text: options(readonly, nostack, preserves_flags) */
/* c2r-text: gs_vload32( */
/* c2r-no-text: read_volatile */
/* c2r-one-access: get_twice movl */
/* c2r-one-access: vget movl */
/* c2r-one-access: put movl */
/* c2r-many-access: vget_twice */
/* c2r-text: %gs:({ */
/* c2r-text: }(%rip) */
/* c2r-text: c2r_stmt_ */
/* c2r-mutant: seg-plain */
/* c2r-mutant: seg-asm */
/* c2r-mutant: seg-offset */
/* c2r-mutant: seg-volatile */
typedef unsigned long ul;
#define AREA __attribute__((section("seg_area")))
struct pt { int x; short y; signed char z; _Bool on; };
struct box { ul id; struct pt at[3]; struct { int in; float f; }; double d; struct box *next; struct box __seg_gs *peer; int (*fn)(int); ul pad[3]; int tail[]; };

AREA __seg_gs unsigned char c1 = 1;
AREA __seg_gs short c2 = -2;
AREA __seg_gs int c4 = 4;
AREA __seg_gs ul c8 = 8;
AREA __seg_gs struct box own = { .id = 9 };
AREA static __seg_gs int counts[4] = { 1, 1, 1, 1 };
extern __seg_gs int outside;            /* the harness's */

/* the objects by name */
int sum(void) { return c1 + c2 + c4 + (int) c8 + outside; }
void bump(void) { c1++; c2 -= 3; c4 = c4 * 2 + 1; --c8; counts[1] += c1; }
int used(int v) { int a = (c4 = v), b = c4++; return a * 10000 + b * 100 + ++c2; }
int count(int i) { return counts[i] * 100 + counts[1]; }
int *__seg_gs *slot(void) { static AREA int *__seg_gs kept; return &kept; }

/* through a pointer: a member, an element, an anonymous member's, a float, a pointer loaded and followed */
int part(struct box __seg_gs *b, int i) { return b->at[i].x + b->at[1].y * 10 + b->at[2].z + b->at[0].on * 1000; }
void part_put(struct box __seg_gs *b, int i, int v) { b->at[i].x = v; b->at[1].y = v; b->at[2].z = v; b->at[0].on = v; b->in = v; }
double real(struct box __seg_gs *b) { b->f = b->f + 0.5f; return b->f + b->d; }
ul flat(struct box __seg_gs *b) { return b->next->id; }                 /* the pointer in the space, what it points at not */
ul peer(struct box __seg_gs *b) { return b->peer->peer->id; }           /* both */
int call(struct box __seg_gs *b, int v) { return b->fn(v); }
int last(struct box __seg_gs *b, long i) { return b->tail[i]; }
int walk(int __seg_gs *p, int n) { int s = 0; while (n--) s = s * 10 + *p++; return s; }

/* the number of an object, of its part, and an address of another kind made of it (this copy's, as a kernel makes it) */
ul where(void) { return (ul) &own.at[2].y - (ul) &own; }
ul here(ul base) { __typeof_unqual__(own) *p = (__typeof_unqual__(own) *) ((ul) &own + base); return p->id; }
int tested(int bit) { return (((ul __seg_gs *) &c8)[bit / 64] >> bit % 64) & 1; }

/* plain reads may be one; volatile ones are each done */
int get_twice(int __seg_gs *p) { int a = *p; return a + *p; }
int vget(volatile int __seg_gs *p) { return *p; }
int vget_twice(volatile int __seg_gs *p) { int a = *p; return a + *p; }
void put(int __seg_gs *p, int v) { *p = v; }
/* a wait on what the harness's handler writes: the word read each time */
int wait_here(void) { int n = 1; while (!*(volatile int __seg_gs *) &c4) n |= 1; return n; }

/* an operand of an asm statement in the space, in memory; an output there in a register, by name and through a pointer; and a statement
   outlined into the C shim, whose register no rule gives Rust's asm! */
static inline __attribute__((__always_inline__)) ul xadd(ul by) { asm("xaddq %0, %1" : "+r" (by), "+m" (c8) : : "cc"); return by; }
ul xadd_of(ul by) { ul was = xadd(by); return was * 1000 + c8; }
static int calls;
static void note(void) { calls++; }
int locked(int __seg_gs *p, int by) {
  int old = by;
  __typeof__(&c4) q = &c4;
  note();
  asm("xaddl %0, %1" : "+r" (old), "+m" (*p) : : "cc");
  note();
  asm("addl %1, %0" : "+m" (*q) : "ir" (by) : "cc");
  asm("negw %0" : "+m" (c2) : : "cc");
  return old * 100 + calls;
}
int lea(struct box __seg_gs *b, int i, int by) {
  asm("leal 5(%q1), %k0" : "=r" (c4) : "r" (by));
  int __seg_gs *p = &b->at[i].x; /* "+r" (b->at[i].x) itself, read back after, makes gcc 15.2.0 crash at -O1 and up (forwprop) */
  asm("addl %1, %0" : "+r" (*p) : "r" (by) : "cc");
  return c4 * 100 + *p;
}
float loaded(struct box __seg_gs *b) { float f; note(); asm("movss %1, %0" : "=x" (f) : "m" (b->f)); return f; }
