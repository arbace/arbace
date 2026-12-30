/* An object's size handed on as a number, and its constancy asked in the function that it came to (doc/core/SPEC.md §15.56). A size that c2r lost is told to be the constant one of an unknown object there, where gcc 15.2 knows it and takes the other arm:
   the row `arm` names who hands it. One whose question c2r answers 0, for the function has a symbol or may not be inlined, has the row `zero` in the function that asks. A size that no call gives, of a pointer that is moved on by one function and asked by
   the next, is `lost` and not `run`. A pier's planks, written from that idea alone; judged with object-size-told.main.c. Arbace's own, EPL-1.0. */
/* c2r-flags: -O2 */
/* c2r-gcc-object */
/* c2r-lost: carried weathered */
/* c2r-rows: arm weathered */
/* c2r-zero: count_only */
/* c2r-mutant: cp-size-handed */
/* c2r-mutant: run-one-of */
typedef unsigned long size;
#define ALWAYS static inline __attribute__((__always_inline__))
#define PLANKS(p, t) __builtin_dynamic_object_size(p, t)
struct pier { char post[16]; char deck[8]; char rail[40]; };
struct cart { char *load; };
void *moored(size n) __attribute__((__alloc_size__(1)));
void measured(int who, size planks), unmeasured(int who), tally(int who, int known);
ALWAYS void lay(int who, const size planks) { if (__builtin_constant_p(planks) && planks == ~(size)0) unmeasured(who); else measured(who, planks != 0); }
ALWAYS void asked(int who, char *p) { lay(who, PLANKS(p, 0)); }
void known(void) { char *p = moored(12); asked(1, p); }
void stranger(char *p) { asked(2, p); }
/* (lost to c2r: the pointer was put into the cart through another) */
void weathered(void) { struct pier *o = moored(sizeof *o); struct cart c, *q = &c; q->load = o->post; char *p = c.load; asked(3, p); }
int piles; long marks[4];
static __attribute__((__noinline__)) void count_only(int who, char *p, size n, long planks) {
  if (__builtin_constant_p(planks) && planks == -1) { piles += 100; tally(who, n); return; }
  marks[0] = 5; tally(who, 0);
}
static inline __attribute__((__always_inline__)) void count_through(int who, char *p, size n) { count_only(who, p, n, PLANKS(p, 0)); }
void counted(char *p, int k) { count_through(4, p + (k & 1), 3); }
/* moved on by one, asked by the next */
ALWAYS void stop_at(char *p, size n) { if (n > PLANKS(p, 1)) measured(5, n); }
ALWAYS void carried(char *p, int k, size n) { stop_at(p + (k & 1), n); }
void hauled(int k, size n) { struct pier *o = moored(sizeof *o); carried(o->deck, k, n); }
