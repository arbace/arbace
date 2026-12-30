/* What the C shim of an object left to it must declare though nothing asks for it: gcc reads an initializer whole, the arm a constant leaves out too
   (doc/core/SPEC.md §15.39). Functions and an object of the unit's in such an arm, in the object's type, in the type of a declaration the shim keeps, in an operand of a
   statement it holds. Judged against gcc's object of this file (object-shim-init.main.c). Arbace's own, EPL-1.0. */
/* c2r-statics: levels limit spread wide */
/* c2r-asm: shim */
/* c2r-no-undef: stamps_far */
/* c2r-mutant: shim-dead-init */
#define APART __attribute__((__section__("own,\"aw\",@progbits #")))	/* a section no attribute of Rust's says: the object is the shim's */
/* the stamps a letter of so many grams asks, one for each twenty: counted here, by hand, or at the far post */
#define STAMPS_BY(hand, grams) (__builtin_constant_p(grams) ? ((grams) + 19) / 20 : sizeof(grams) > 4 ? stamps_far(grams) : hand(grams))
#define STAMPS(grams) STAMPS_BY(stuck, grams)
#define STAMPS_IN(grams) STAMPS_BY(stuck_in, grams)
extern int stamps_far(unsigned long grams);	/* defined nowhere: an operation of it would not link */
static inline __attribute__((__always_inline__)) int stuck(unsigned grams) { int n = 0; for (; grams > 20; grams -= 20) n++; return n + (grams > 0); }
static inline __attribute__((__always_inline__)) int stuck_in(unsigned grams) { return stuck(grams + 0); }
struct far_away;
extern int weigh(struct far_away *, int);	/* types by a tag that is a function's name too, below */
static __attribute__((__noinline__)) long far_of(int v) { return v * 3l; }
static int bags[STAMPS(110)];
struct level { int depth, most; long tag; };
APART struct level levels = { .tag = sizeof(int) == 2 ? STAMPS_IN(300) : 9, .most = sizeof(bags) / sizeof(bags[0]), .depth = STAMPS_IN(40) << 3 };
APART __typeof__(far_of(1)) wide = 5;
typedef char sack[STAMPS(1000)];
enum { WIDTH = STAMPS(70) };
APART static int limit = sizeof(sack) + WIDTH;
/* as a preprocessor leaves it */
static inline __attribute__((__always_inline__)) int stuck_twice(unsigned grams) { return stuck(grams) * 2; }
APART int spread[2] = { [1] = 5 - (__builtin_constant_p(90 - 1) ? ((90 - 1) + 19) / 20 : sizeof(90 - 1) > 4 ? stamps_far(90 - 1) : stuck_twice(90 - 1)) };
int depth(int i) { return levels.depth + levels.most * i + (int)levels.tag + spread[i & 1] + stuck_twice(i); }
int raise(int by) { limit += by; wide += limit; return (int)wide; }
int far_away(int v) { return v ^ 3; }
int run_time(unsigned v) { bags[v % 6] += STAMPS(v) + STAMPS_IN(v + 1); return bags[v % 6] + (int)far_of(v); }
int told(int v) { __asm__("addl %1, %0" : "+r" (v) : "i" (STAMPS(4096))); return v; }
