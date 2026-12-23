/* ci-run verdict: exit 0. The order a plain scalar variable is read in against its operation's other operand, as gcc 15.2
   reads it (the user's ruling of 2026-12-22, 21:31 UTC: C's plain scalar operands follow gcc's order; c-order-1222).
   fold_binary swaps the operands of a commutative operation (+, *, &, |, ^, ==, !=) and of a comparison (its code swapped)
   when fold-const.cc's tree_swap_operands_p puts a variable last (a DECL after STRIP_NOPS, which keeps a conversion that
   changes the machine mode), so in `g + f ()` g is read after f's call: 103, not 10. Not swapped: -, /, a pointer's +, a
   variable converted to another mode (a char, a short or a _Bool promoted to int, a float to a double, an int to a long), a
   member or an element, and a right operand that is itself a variable. The complex case keeps c-complex's rule with the left
   operand's type alone (`z + gf ()`, gf a float complex: review-c2r-481-1222's finding 6, gcc's 44 9). Checks itself against
   values worked out from gcc-15.2.0's fold-const.cc (gcc's run on x86-64 to confirm them, the queue's for-main). */
#include <stdio.h>
static int bad;
static void want(const char *what, long long got, long long exp) {
  if (got != exp) { printf("BAD %s: %lld, want %lld\n", what, got, exp); bad = 1; } else printf("%s: %lld\n", what, got);
}
int g; static int f(void) { g = 100; return 3; }
unsigned u; static int fu(void) { u = 100; return 3; }
char c; static int fc(void) { c = 100; return 3; }
float fl; static double ffl(void) { fl = 100; return 3; }
double d; static int fd(void) { d = 100; return 3; }
long double ld; static int fld(void) { ld = 100; return 3; }
long gl; static int fgl(void) { gl = 100; return 3; }
int gi; static long fgi(void) { gi = 100; return 3; }
int ga[2]; static int fa(void) { ga[0] = 100; return 3; }
int *p, *q0, q1; static int *fp(void) { p = &q1; return &q1; }
static int set(int *x) { *x = 100; return 3; }
double _Complex z; static float _Complex gf(void) { z = 40 + 5i; return 4 + 4i; }
static double _Complex gz(void) { z = 100; return 3; }
static double gd(void) { z = 100; return 3; }
_Complex int zi; static _Complex int gci(void) { zi = 100; return 3; }
int parr[2], *pp, *pq; static int fpp(void) { pp = parr + 1; return 0; }
int main(void) {
  g = 3; want("g + f()", g + f(), 103);
  g = 3; want("g * f()", g * f(), 300);
  g = 3; want("g & f()", g & f(), 100 & 3);
  g = 3; want("g | f()", g | f(), 100 | 3);
  g = 3; want("g ^ f()", g ^ f(), 100 ^ 3);
  g = 3; want("g == f()", g == f(), 0);
  g = 3; want("g != f()", g != f(), 1);
  g = 3; want("g < f()", g < f(), 0);
  g = 3; want("g > f()", g > f(), 1);
  g = 3; want("g <= f()", g <= f(), 0);
  g = 3; want("g >= f()", g >= f(), 1);
  g = 3; want("g - f()", g - f(), 0);                 /* not commutative: g first */
  g = 3; want("g / f()", g / f(), 1);
  g = 3; want("f() + g", f() + g, 103);               /* already in that order */
  g = 3; want("g + (f() + 1)", g + (f() + 1), 104);
  g = 3; want("g + f() + g", g + f() + g, 203);       /* (f() + g) + g */
  u = 3; want("u + f()", u + fu(), 103);              /* int to unsigned: one mode */
  c = 3; want("c + f()", c + fc(), 6);                /* promoted: read first */
  fl = 3; want("fl + ffl()", fl + ffl(), 6);          /* float to double: read first */
  d = 3; want("d + fd()", d + fd(), 103);
  ld = 3; want("ld + fld()", (long long)(ld + fld()), 103);
  gl = 3; want("gl + fgl()", gl + fgl(), 103);
  gi = 3; want("gi + fgi()", gi + fgi(), 6);          /* int to long: read first */
  ga[0] = 3; want("ga[0] + fa()", ga[0] + fa(), 6);   /* an element: read first */
  { int l = 3; want("l + set(&l)", l + set(&l), 103); }
  p = q0 = 0; want("p == fp()", p == fp(), 1);
  z = 1 + 2i; { double _Complex r = z + gf(); want("z + gf() re", (long long)__real__ r, 44); want("z + gf() im", (long long)__imag__ r, 9); }
  z = 1 + 2i; { double _Complex r = z * gf(); want("z * gf() re", (long long)__real__ r, 140); want("z * gf() im", (long long)__imag__ r, 180); }
  /* c-order-core-1222's review: gcc 15.2's answers (its data/rv-c-order-core/regroup.gcc152.txt). A real operand added to a
     complex variable is evaluated last: gd() + z reads z first (4; build.ae's reads-before?) */
  z = 1; want("z + gz()", (long long)__real__(z + gz()), 103);
  z = 1; want("z + gd()", (long long)__real__(z + gd()), 4);
  z = 1; want("gd() + z", (long long)__real__(gd() + z), 4);
  z = 1; want("gd() - z", (long long)__real__(gd() - z), 2);           /* the cure round's answers (order-ask.gcc152.txt) */
  z = 1; want("gd() * z", (long long)__real__(gd() * z), 300);
  z = 1; want("gd() == z", gd() == z, 0);
  z = 1; want("z * gz()", (long long)__real__(z * gz()), 300);
  z = 1; want("z * gd()", (long long)__real__(z * gd()), 3);
  z = 1; want("z - gz()", (long long)__real__(z - gz()), -2);
  zi = 1; want("zi + gci()", __real__(zi + gci()), 103);
  zi = 1; want("zi * gci()", __real__(zi * gci()), 300);
  { double _Complex r; z = 1; r = z + gz(); want("r = z + gz()", (long long)__real__ r, 103);
    z = 1; r = z; r += gz(); want("r += gz()", (long long)__real__ r, 4); }
  /* an operand that is itself an operation: where gcc's fold does not regroup it, the source's order (the regrouped ones are
     doc/c/SPEC.md's named limit, §13.3) */
  g = 1; want("g + 2 + f()", g + 2 + f(), 6);
  g = 1; want("(g + 1) * f()", (g + 1) * f(), 6);
  g = 1; want("(g << 1) + f()", (g << 1) + f(), 5);
  g = 1; want("g * 2 + f()", g * 2 + f(), 5);
  u = 1; want("(u ^ 1u) + fu()", (u ^ 1u) + fu(), 3);
  u = 1; want("(u & 6u) & fu()", (u & 6u) & fu(), 0);
  /* a comma expression's left part hoisted before the other operand, for every operator (fold_binary's COMPOUND_EXPR) */
  g = 1; want("g + (f(), 0L)", g + (f(), 0L), 100);
  g = 1; want("g - (f(), 0)", g - (f(), 0), 100);
  g = 1; want("g / (f(), 1)", g / (f(), 1), 100);
  g = 1; want("g << (f(), 1)", g << (f(), 1), 200);               /* order-ask2.gcc152.txt's agreeing lines */
  g = 1; want("g < (f(), 50)", g < (f(), 50), 0);
  g = 1; want("g == (f(), 100)", g == (f(), 100), 1);
  g = 1; want("g + -(f(), 1)", g + -(f(), 1), 99);
  g = 1; want("g - ({ f(); 0; })", g - ({ f(); 0; }), 1);
  /* pointers compared with a comma: read after it, by the swap and by the hoisting (c6eb9e3c21's review) */
  pp = parr; pq = parr + 1; want("pp == (fpp(), pq)", pp == (fpp(), pq), 1);
  pp = parr; pq = parr + 1; want("pp != (fpp(), pq)", pp != (fpp(), pq), 0);
  pp = parr; pq = parr + 1; want("pp < (fpp(), pq)", pp < (fpp(), pq), 0);
  return bad;
}
