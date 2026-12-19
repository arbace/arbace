/* ci-run verdict: exit 0. A floating constant converted to an integer type out of range in an automatic object's initializer
   and in an expression, not folded, so the conversion runs (queue 814, review 814's H1; doc/c/SPEC.md §13.1): gcc 15.2
   folds it with -ftrapping-math on outside an initializer of static storage (gcc/c/c-typeck.cc:9304, c_fully_fold's
   in_init false), and fold_convert_const_int_from_real gives no constant for an overflow then (gcc/fold-const.cc:2274-2276),
   so -O0's code converts at run time, x86-64's table (§13.1: cvttsd2si's and fistp's integer indefinite value, its low
   bits for a narrower type). Each constant's conversion against the same conversion of a volatile operand, and against
   the value the table gives. The expected values are read from gcc's source at its pin, not measured: gcc's run of this
   program is owed to the oracle tier. Checks itself: a difference prints BAD and returns 1. */
#include <stdio.h>
static int bad;
static void row(const char *what, long long folded, long long run, long long want) {
  int ok = folded == run && run == want;
  printf("%s %lld %lld%s\n", what, folded, run, ok ? "" : " BAD");
  if (!ok) bad++;
}
int main(void) {
  volatile double one = 1.0; volatile long double lone = 1.0L; volatile float fone = 1.0f;
  int i1 = (int)1e10;
  unsigned u1 = (unsigned)-1.0;
  signed char c1 = (signed char)300.0;
  unsigned long long q1 = (unsigned long long)1e20;
  long long l1 = (long long)1e19L;
  int i2 = (int)1e10L;
  short s1 = (short)1e5f;
  int n1 = (int)__builtin_nan("");
  unsigned short us1 = (unsigned short)1e10L;
  row("(int)1e10", i1, (int)(1e10 * one), -2147483647 - 1);
  row("(unsigned)-1.0", u1, (unsigned)(-1.0 * one), 4294967295ll);
  row("(signed char)300.0", c1, (signed char)(300.0 * one), 44);
  row("(unsigned long long)1e20", (long long)q1, (long long)(unsigned long long)(1e20 * one), 0);
  row("(long long)1e19L", l1, (long long)(1e19L * lone), -9223372036854775807ll - 1);
  row("(int)1e10L", i2, (int)(1e10L * lone), -2147483647 - 1);
  row("(short)1e5f", s1, (short)(1e5f * fone), -31072);
  row("(int)nan", n1, (int)(__builtin_nan("") * one), -2147483647 - 1);
  row("(unsigned short)1e10L", us1, (unsigned short)(1e10L * lone), 0);
  row("(int)1e10 + 1", (int)1e10 + 1, (int)(1e10 * one) + 1, -2147483647);
  return bad ? 1 : 0;
}
