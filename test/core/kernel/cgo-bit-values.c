/* The value of an assignment to a bit-field wider than int, used at the field's own width, and a switch on a field of 32 bits or
   fewer of a 64-bit type, whose constants are converted to 32 bits (cgo-layouts-1224): cgo computed both at the declared type, against ci's and
   gcc's. And `x && x`, which Go's vet refuses in a plain function. Each row a function of its own, so that one the machine takes leaves
   the others plain. A volatile object's second read stays (twice). Controls
   nbit-stored, switch-bits, and-or-twice and and-or-volatile. Arbace's own, EPL-1.0. */
#include <stdio.h>
typedef unsigned long long U;
struct s { U u33 : 33; long long i40 : 40; unsigned long u32 : 32; long i32 : 32; U u20 : 20; long long i20 : 20; long i31 : 31; U u31 : 31; };
static struct s g = { 0x1ffffffffULL, -5, 0xffffffffu, -1, 0xfffff, -1, -1, 0x7fffffff };
static int calls, zero;

static U added(struct s x) { return (x.u33 += 3) - 9; }
static U taken(struct s *x) { return (x->u33 -= 0x1fffffffcULL) - 9; }
static U flipped(struct s x) { return (x.u33 ^= 0x1fffffffeULL) - 9; }
static U after(struct s x) { x.u33 = 1; return x.u33++ - 9; }
static U before(struct s *x) { x->u33 = 1; return --x->u33 - 9; }
static double stored(struct s x, U v) { return (x.u33 = v) - 9; }
static long long wide(struct s x) { return (x.i40 *= 3) - 9LL; }
static U kept(struct s x) { U v = x.u33 += 3; return v; }

static int greatest(struct s x) { switch (x.u32) { case -1: return 1; case 7: return 2; default: return 3; } }
static int least(struct s *x) { switch (x->i32) { case 0xffffffff: return 1; case 7: return 2; default: return 3; } }
static int below(struct s x) { switch (x.u20) { case -1: return 1; case 0xfffff: return 2; default: return 3; } }
static int over(struct s x) { switch (x.u33) { case -1: return 1; case 0xffffffff: return 2; default: return 3; } }
static int under(struct s x) { switch (x.i20) { case 0xffffffff: return 1; case 7: return 2; default: return 3; } }
static int longer(struct s x) { switch (x.u20) { case 0x1000fffffLL: return 1; case 7: return 2; default: return 3; } }
static int odd(struct s x) { switch (x.i31) { case 0x1ffffffffLL: return 1; default: return 3; } }
static int even(struct s x) { switch (x.u31) { case 0x17fffffffLL: return 1; default: return 3; } }

static int call(void) { return ++calls; }
static int set(int *p) { *p = 0; return 1; }
static int both(int x, int y) { return (x && x) + 2 * (x || x) + 4 * (x && y && x) + 8 * (y || x || y); }
static int between(int x) { return (call() && call()) + 2 * (x && (x = 0, 1) && x); }
static int written(int x) { return x && set(&x) && x; }
static int global(void) { zero = 1; return zero && !(zero = 0) && zero; }
static volatile int vg = 2;
static int twice(void) { volatile int x = 3; volatile struct { int a, b; } s = { 1, 0 }; return (x && x) + 2 * (x || x) + 4 * (x && x && x) + 8 * (s.a && !s.b && s.a) + 16 * (vg && vg); }

int main(void) {
  struct s x = g;
  printf("%llx %llx %llx %llx\n", added(g), taken(&x), flipped(g), after(g));
  printf("%llx %g %llx %llx\n", before(&x), stored(g, 4), (U)wide(g), kept(g));
  printf("%d %d %d %d\n", greatest(g), least(&x), below(g), over(g));
  printf("%d %d %d %d\n", under(g), longer(g), odd(g), even(g));
  x.u32 = x.i32 = 7;
  printf("%d %d\n", greatest(x), least(&x));
  printf("%d %d %d %d\n", both(1, 0), both(0, 1), both(0, 0), both(3, 4));
  printf("%d %d %d %d\n", between(5), calls, written(5), global());
  printf("%d\n", twice());
  return 0;
}
