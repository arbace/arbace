/* ci-run verdict: exit 0. A NaN of an invalid operation has gcc -O0's sign at each stage, on every host (queue 854,
   after-tag 126): ci's checker folded it through the host's doubles, so its sign was the host's default NaN's (x86's
   negative, arm64's positive). gcc 15.2 (gcc/fold-const.cc const_binop, gcc/c/c-fold.cc, gcc/real.cc):
   - in the initializer of an object of static storage (c-parser.cc's start_init: TREE_STATIC or constexpr, in_init)
     gcc folds with flag_trapping_math off (START_FOLD_INIT): real.cc's canonical NaN, positive for inf - inf (do_add),
     the operands' signs' xor for 0 * inf, 0 / 0 and inf / inf (do_multiply, do_divide); a negation of it flips it;
   - elsewhere (an automatic's initializer, an expression statement) const_binop folds no operation whose result is a
     NaN of no NaN operand (flag_trapping_math): gcc -O0's divsd, subsd, mulsd (divss for float) and x87's fdiv compute
     it, giving x86's default NaN, negative: 0xfff8000000000000, 0xffc00000, x87's 0xc000000000000000 0xffff;
   - a NaN operand is the result, quieted, its sign kept (const_binop returns it before real_arithmetic; at run time
     SSE's and x87's rule), at both stages; __builtin_nan ("") is positive.
   gcc 15.2's run is owed to the oracle tier (bin/ci record-ref --corpus ci-run --only nan-fold-sign.c). The program checks
   itself (abort on a difference), its output flushed before abort keeps every FAIL line. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static int fails;

static void dbits(const char *what, double x, unsigned long long want) {
  unsigned long long b;
  memcpy(&b, &x, 8);
  printf("%-22s %016llx\n", what, b);
  if (b != want) { printf("FAIL %s: want %016llx\n", what, want); fails++; }
}
static void fbits(const char *what, float x, unsigned want) {
  unsigned b;
  memcpy(&b, &x, 4);
  printf("%-22s %08x\n", what, b);
  if (b != want) { printf("FAIL %s: want %08x\n", what, want); fails++; }
}
static void lbits(const char *what, long double x, unsigned long long wm, unsigned wse) {
  unsigned long long w[2] = {0, 0};
  memcpy(w, &x, 10);
  unsigned se = (unsigned)(w[1] & 0xffff);
  printf("%-22s %016llx %04x\n", what, w[0], se);
  if (w[0] != wm || se != wse) { printf("FAIL %s: want %016llx %04x\n", what, wm, wse); fails++; }
}

/* folded: static storage */
static double s_zz = 0.0 / 0.0, s_ii = __builtin_inf () - __builtin_inf (), s_neg = -(0.0 / 0.0),
              s_nz = -0.0 / 0.0, s_zi = 0.0 * -__builtin_inf (), s_in = __builtin_inf () / -__builtin_inf ();
static float sf_zz = 0.0f / 0.0f;
static long double sl_zz = 0.0L / 0.0L, sl_nz = -0.0L / 0.0L;
/* 854's fix round (its review's F1): a NaN operand of a folded operation is const_binop's (fold-const.cc: d1 if a NaN, else
   d2, quieted, its own sign, before real_arithmetic), long double as double; the inner 0 / 0 is real.cc's +NaN */
static long double sl_nm = (0.0L / 0.0L) * -2.0L, sl_mn = -2.0L / (0.0L / 0.0L), sl_np = (0.0L / 0.0L) + -(0.0L / 0.0L),
                   sl_mp = -(0.0L / 0.0L) - (0.0L / 0.0L);
/* its small round (F8): d2's own sign under a subtraction, not flipped by it (a fold that takes a - b as a + -b flips it) */
static long double sl_sn = 1.0L - (0.0L / 0.0L), sl_sm = 1.0L - -(0.0L / 0.0L);
static _Float128 sq_sn = 1.0f128 - (0.0f128 / 0.0f128);
static double s_nm = (0.0 / 0.0) * -2.0, s_np = (0.0 / 0.0) + -(0.0 / 0.0);
/* its F5: a compound literal at file scope is in_init (c-parser.cc's compound literal: global_bindings_p ()), folded; one
   in a function is not (below) */
static double *s_cl = &(double){0.0 / 0.0};

/* its F5: two NaN operands at run time: gcc -O0 loads the left operand into the destination (movsd a, %xmm0; OPsd b, %xmm0)
   and SSE's rule (Intel SDM vol. 1, Table 4-7) gives the first source operand, quieted */
static double add2 (double a, double b) { return a + b; }
static double sub2 (double a, double b) { return a - b; }
static double mul2 (double a, double b) { return a * b; }
static double div2 (double a, double b) { return a / b; }
static double dnan (unsigned long long b) { double x; memcpy(&x, &b, 8); return x; }

int
main (void)
{
  static double b_zz = 0.0 / 0.0;
  dbits("static 0/0", s_zz, 0x7ff8000000000000ULL);
  dbits("static inf-inf", s_ii, 0x7ff8000000000000ULL);
  dbits("static -(0/0)", s_neg, 0xfff8000000000000ULL);
  dbits("static -0/0", s_nz, 0xfff8000000000000ULL);
  dbits("static 0*-inf", s_zi, 0xfff8000000000000ULL);
  dbits("static inf/-inf", s_in, 0xfff8000000000000ULL);
  dbits("block static 0/0", b_zz, 0x7ff8000000000000ULL);
  fbits("static 0f/0f", sf_zz, 0x7fc00000U);
  lbits("static 0L/0L", sl_zz, 0xc000000000000000ULL, 0x7fff);
  lbits("static -0L/0L", sl_nz, 0xc000000000000000ULL, 0xffff);
  lbits("static (0L/0L)*-2", sl_nm, 0xc000000000000000ULL, 0x7fff);
  lbits("static -2/(0L/0L)", sl_mn, 0xc000000000000000ULL, 0x7fff);
  lbits("static 0L/0L+-(0L/0L)", sl_np, 0xc000000000000000ULL, 0x7fff);
  lbits("static -(0L/0L)-0L/0L", sl_mp, 0xc000000000000000ULL, 0xffff);
  lbits("static 1-(0L/0L)", sl_sn, 0xc000000000000000ULL, 0x7fff);
  lbits("static 1--(0L/0L)", sl_sm, 0xc000000000000000ULL, 0xffff);
  { unsigned long long w[2]; memcpy(w, &sq_sn, 16); /* binary128's quiet NaN, positive: its sign and top bits */
    printf("%-22s %016llx\n", "static q 1-(0/0)", w[1]);
    if (w[1] != 0x7fff800000000000ULL || w[0] != 0) { printf("FAIL static q 1-(0/0): want 7fff800000000000\n"); fails++; } }
  dbits("static (0/0)*-2", s_nm, 0x7ff8000000000000ULL);
  dbits("static 0/0+-(0/0)", s_np, 0x7ff8000000000000ULL);
  dbits("static (double){0/0}", *s_cl, 0x7ff8000000000000ULL);

  /* left to run time by gcc -O0 */
  double a_zz = 0.0 / 0.0, a_ii = __builtin_inf () - __builtin_inf (), a_neg = -(0.0 / 0.0), a_nz = -0.0 / 0.0;
  float af_zz = 0.0f / 0.0f;
  long double al_zz = 0.0L / 0.0L;
  dbits("auto 0/0", a_zz, 0xfff8000000000000ULL);
  dbits("auto inf-inf", a_ii, 0xfff8000000000000ULL);
  dbits("auto -(0/0)", a_neg, 0x7ff8000000000000ULL);
  dbits("auto -0/0", a_nz, 0xfff8000000000000ULL);
  fbits("auto 0f/0f", af_zz, 0xffc00000U);
  lbits("auto 0L/0L", al_zz, 0xc000000000000000ULL, 0xffff);
  volatile double v;
  v = 0.0 / 0.0;
  dbits("stmt 0/0", v, 0xfff8000000000000ULL);
  v = (0.0 / 0.0) + 1.0;
  dbits("stmt 0/0+1", v, 0xfff8000000000000ULL);
  dbits("auto (double){0/0}", *&(double){0.0 / 0.0}, 0xfff8000000000000ULL);

  /* two NaN operands at run time: the left one, quieted */
  double pa = dnan(0x7ff8000000000001ULL), nb = dnan(0xfff8000000000002ULL), sa = dnan(0x7ff0000000000003ULL);
  dbits("pnan+nnan", add2(pa, nb), 0x7ff8000000000001ULL);
  dbits("nnan+pnan", add2(nb, pa), 0xfff8000000000002ULL);
  dbits("pnan-nnan", sub2(pa, nb), 0x7ff8000000000001ULL);
  dbits("nnan*pnan", mul2(nb, pa), 0xfff8000000000002ULL);
  dbits("pnan/nnan", div2(pa, nb), 0x7ff8000000000001ULL);
  dbits("snan+nnan", add2(sa, nb), 0x7ff8000000000003ULL);

  /* a NaN operand: folded at both stages, its sign kept */
  double n1 = __builtin_nan ("") + 1.0, n2 = -__builtin_nan (""), n3 = __builtin_nan ("") * -2.0,
         n4 = 1.0 - __builtin_nan ("");
  dbits("nan+1", n1, 0x7ff8000000000000ULL);
  dbits("-nan", n2, 0xfff8000000000000ULL);
  dbits("nan*-2", n3, 0x7ff8000000000000ULL);
  dbits("1-nan", n4, 0x7ff8000000000000ULL);
  dbits("-nan-1", -__builtin_nan ("") - 1.0, 0xfff8000000000000ULL);

  printf("nan-fold-sign: %d failing\n", fails);
  fflush(stdout);
  if (fails) abort();
  return 0;
}
