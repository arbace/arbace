/* What a64-whole.c's rule does not take (doc/core/SPEC.md §15.70): a structure or a union in a general register that gcc 15.2.0 takes all the same. Parcels at a counter, each with one
   thing about it that no integer of its size stands for here, or that another operand may lie in too. Good C for that gcc (compiled, never run). Arbace's own, EPL-1.0. */
/* c2r-printed: plain sums sum_up */
/* c2r-refuses: tally c2r-asm: the operand s of constraint =r, its type in no one general register (a structure or union: a _Bool in it) */
/* c2r-refuses: stamp_only (a structure or union: 2 bytes) */
/* c2r-refuses: long_box (a structure or union: 16 bytes) */
/* c2r-refuses: addressed (a structure or union: a pointer in it) */
/* c2r-refuses: watched_part (a structure or union: volatile) */
/* c2r-refuses: watched_whole (a structure or union: volatile) */
/* c2r-refuses: shared_whole (a structure or union: _Atomic) */
/* c2r-refuses: measured (a structure or union: a _Bool in it) */
/* c2r-refuses: odd_width (a structure or union: a member that is no plain integer) */
/* c2r-refuses: two_in_one (a structure or union: a member that is no plain integer) */
/* c2r-refuses: hollow (a structure or union: a member of 0 bytes) */
/* c2r-refuses: either_way (a structure or union: beside another letter) */
/* c2r-refuses: kept_in (a structure or union: a register variable) */
/* c2r-refuses: handed_over (a structure or union: no object of a name nor behind a pointer) */
/* c2r-refuses: tied in a register, tied to an input */
/* c2r-refuses: tied_whole tied to an output, its type in no general register */
/* c2r-refuses: twice may lie in */
/* c2r-refuses: part_of may lie in */
/* c2r-refuses: read_there may lie in */
/* c2r-refuses: opened a structure or union in a register, which the operand (-> p zone) may lie in */
/* c2r-refuses: next_to a structure or union in a register, which the operand q may lie in */
/* c2r-refuses: two_shelves which may be in the same object */
/* c2r-mutant: asm-whole-any */
/* c2r-mutant: asm-whole-twice */
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned long u64;
struct parcel { u32 grams; u16 zone, stamps; };
struct label { u16 zone; };
struct box { u64 a, b; };
struct sent { struct parcel *to; };
struct seen { volatile u32 at; u32 by; };
struct scale { _Bool level; u32 n; };
struct narrow { _BitInt(24) of; u32 n; };
struct pair { _Complex char of; u16 n; };
struct wrap { u32 n; struct { } lining; };

void plain(struct parcel *p) { asm("ror %0, %0, #16" : "+r" (*p)); }
u16 stamp_only(u16 v) { struct label l; asm("mov %w0, %w1" : "=r" (l) : "r" (v)); return l.zone; }
u64 long_box(void) { struct box b; asm("mov %0, #1\n\tmov %H0, #2" : "=r" (b)); return b.a + b.b; }
struct parcel *addressed(struct parcel *p) { struct sent s; asm("mov %0, %1" : "=r" (s) : "r" (p)); return s.to; }
void watched_part(struct seen *s) { asm("mov %0, #5" : "=r" (*s)); }
void watched_whole(volatile struct parcel *p) { asm("mov %0, #6" : "=r" (*p)); }
void shared_whole(_Atomic struct parcel *p) { asm("mov %0, #6" : "=r" (*p)); }
u32 measured(void) { struct scale s; asm("mov %0, #7" : "=r" (s)); return s.n; }
void odd_width(struct narrow *k) { asm("mov %0, #7" : "=r" (*k)); }
void two_in_one(struct pair *k) { asm("mov %w0, #7" : "=r" (*k)); }
void hollow(struct wrap *k) { asm("mov %w0, #7" : "=r" (*k)); }
u64 either_way(struct parcel p) { u64 v; asm("mov %0, %1" : "=r" (v) : "rZ" (p)); return v; }
u32 kept_in(void) { register struct parcel p asm("x9"); asm("mov %0, #8" : "=r" (p)); return p.grams; }
u64 handed_over(struct parcel *p, int n) { u64 v; asm("mov %0, %1" : "=r" (v) : "r" (n ? p[0] : p[1])); return v; }
u32 tied(u64 v) { struct parcel q; asm("add %0, %0, #1" : "=r" (q) : "0" (v)); return q.grams; }
u32 tied_whole(struct parcel p) { struct parcel q; asm("add %0, %0, #1" : "=r" (q) : "0" (p)); return q.grams; }
u32 twice(struct parcel p) { asm("add %0, %0, %1" : "+&r" (p) : "r" (p)); return p.grams; }
u32 part_of(struct parcel p) { asm("add %0, %0, #1\n\tmov %w1, #2" : "+&r" (p), "=&r" (p.grams)); return p.grams; }
u32 read_there(struct parcel p) { asm("ldr %w0, %1" : "=&r" (p) : "Q" (p.zone)); return p.grams; }
/* (behind a pointer: another operand starts from the same one; so does one that is the pointer) */
void opened(struct parcel *p) { asm("ldrh %w0, %1" : "=&r" (*p) : "Q" (p->zone)); }
void next_to(struct parcel *q) { asm("add %0, %0, %1" : "+&r" (*q) : "r" (q)); }
void two_shelves(struct parcel *p, struct parcel *q) { asm("mov %0, #1\n\tmov %1, #2" : "=&r" (*p), "=&r" (*q)); }
/* one the shim cannot hold either: it calls a function that is the Rust's alone */
static u32 total;
static __attribute__((noinline)) u32 sums(u32 *of, u32 n) { u32 v = *of; asm("add %w0, %w0, %w1" : "+r" (v) : "r" (n)); return v; }
static u32 sum_up(const u32 n) { return sums(&total, n); }
u32 tally(void) { struct scale s; asm("mov %0, #9" : "=r" (s)); total += sum_up(s.n); return total; }
