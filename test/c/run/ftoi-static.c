/* ci-run verdict: exit 0. A floating constant converted to an integer type in a static initializer, folded as gcc 15.2
   folds it (queue 814, review 814's H1; doc/c/SPEC.md §13.1): gcc/c/c-typeck.cc:8899-8901 and 9304 fold an initializer of
   static storage with c_fully_fold's in_init, gcc/c/c-fold.cc:502-504 through fold_build1_initializer_loc, which runs under
   gcc/fold-const.cc:14085-14095's START_FOLD_INIT (trapping math off), so fold_convert_const_int_from_real
   (gcc/fold-const.cc:2201-2276) saturates: a value past the type's range its bound, a NaN 0, a value in range truncated.
   An explicit cast and an implicit conversion alike, at file scope and in a block's static object. The expected values are
   read from gcc's source at its pin (gcc-15.2.0.tar.xz, test/c/corpora.edn's :gcc-15.2.0), not measured: gcc's run of this
   program is owed to the oracle tier. Checks itself: a difference prints BAD and returns 1. */
#include <stdio.h>
static int bad;
static void row(const char *what, long long got, long long want) {
  printf("%s %lld%s\n", what, got, got == want ? "" : " BAD");
  if (got != want) bad++;
}
static void urow(const char *what, unsigned long long got, unsigned long long want) {
  printf("%s %llu%s\n", what, got, got == want ? "" : " BAD");
  if (got != want) bad++;
}
static int s_i_big = (int)1e10;
static int s_i_neg = (int)-1e10;
static int s_i_inf = (int)__builtin_inf();
static int s_i_ninf = (int)-__builtin_inf();
static int s_i_nan = (int)__builtin_nan("");
static unsigned s_u_neg = (unsigned)-1.0;
static unsigned s_u_big = (unsigned)5e9;
static signed char s_sc = (signed char)300.0;
static unsigned char s_uc = (unsigned char)-1.0;
static short s_s = (short)1e5f;
static long long s_ll = (long long)1e19;
static unsigned long long s_ull = (unsigned long long)1e20;
static unsigned long long s_ull_neg = (unsigned long long)-1.0;
static long long s_ll_ld = (long long)1e19L;
static long long s_ll_ldn = (long long)-1e19L;
static int s_i_ld = (int)1e10L;
static long long s_ll_exact = (long long)9223372036854775807.0L;
static int s_i_in = (int)-2.9;
static unsigned s_u_in = (unsigned)4294967295.5;
static int s_impl = 1e10;
static unsigned char s_impl_uc = 1000.0;
static long long s_impl_ld = -1e19L;
int main(void) {
  static int b_i = (int)1e10;
  static unsigned short b_us = 70000.0L;
  row("(int)1e10", s_i_big, 2147483647);
  row("(int)-1e10", s_i_neg, -2147483647 - 1);
  row("(int)inf", s_i_inf, 2147483647);
  row("(int)-inf", s_i_ninf, -2147483647 - 1);
  row("(int)nan", s_i_nan, 0);
  urow("(unsigned)-1.0", s_u_neg, 0);
  urow("(unsigned)5e9", s_u_big, 4294967295u);
  row("(signed char)300.0", s_sc, 127);
  row("(unsigned char)-1.0", s_uc, 0);
  row("(short)1e5f", s_s, 32767);
  row("(long long)1e19", s_ll, 9223372036854775807ll);
  urow("(unsigned long long)1e20", s_ull, 18446744073709551615ull);
  urow("(unsigned long long)-1.0", s_ull_neg, 0);
  row("(long long)1e19L", s_ll_ld, 9223372036854775807ll);
  row("(long long)-1e19L", s_ll_ldn, -9223372036854775807ll - 1);
  row("(int)1e10L", s_i_ld, 2147483647);
  row("(long long)9223372036854775807.0L", s_ll_exact, 9223372036854775807ll);
  row("(int)-2.9", s_i_in, -2);
  urow("(unsigned)4294967295.5", s_u_in, 4294967295u);
  row("int = 1e10", s_impl, 2147483647);
  row("unsigned char = 1000.0", s_impl_uc, 255);
  row("long long = -1e19L", s_impl_ld, -9223372036854775807ll - 1);
  row("block static (int)1e10", b_i, 2147483647);
  row("block static unsigned short = 70000.0L", b_us, 65535);
  return bad ? 1 : 0;
}
