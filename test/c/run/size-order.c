/* ci-run verdict: exit 0. A variably modified type's size as an operand (c-order-core-1222's review, LOW 1; gcc 15.2's
   answers, -O0 and -O2 alike, in the review's data/rv-c-order-core/for-main/rvco-vla.gcc152.O0.txt and rvco-ops'): its
   evaluation is an effect (ci's builder's effects?, the one rule cstruct asks too), and gcc evaluates it before the other
   operand even across a conversion that changes the mode: the size's C_MAYBE_CONST_EXPR folds to a COMPOUND_EXPR, which
   fold_binary hoists before the operation, whatever the operator (`g + sizeof (int[f ()])`, g an int: 112, not 13; `g -`
   88; build.ae's reads-after?, hoist?, and hoisted-form?).
   cgo refuses a VLA's sizeof and c2r prints it not yet: ci's alone. Checks itself against gcc's lines. */
#include <stdio.h>
static int bad;
static void want(const char *what, long long got, long long exp) {
  if (got != exp) { printf("BAD %s: %lld, want %lld\n", what, got, exp); bad = 1; } else printf("%s: %lld\n", what, got);
}
long gl; static long fl(void) { gl = 100; return 3; }
int g; static int f(void) { g = 100; return 3; }
int main(void) {
  gl = 1; want("gl + sizeof(int[fl()])", gl + (long)sizeof(int[fl()]), 112);
  gl = 1; want("gl == sizeof(char[fl() * 25 + 25])", gl == (long)(sizeof(char[fl() * 25 + 25])), 1);
  g = 1; want("g + sizeof(int[f()])", g + (long)sizeof(int[f()]), 112);
  g = 1; want("g - sizeof(int[f()])", (long)(g - (long)sizeof(int[f()])), 88);   /* every operator (the cure round's answers) */
  g = 1; want("g * sizeof(int[f()])", (long)(g * (long)sizeof(int[f()])), 1200);
  return bad;
}
