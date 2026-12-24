/* ci-run verdict: exit 0. The classification builtins called through a declaration of their symbol, the way the composed path
   lowers clang's call of a builtin it does not know (x87-inf-1224; torture-execute/pr39228.c's IR: `call i32 (x86_fp80, ...)
   @__builtin_isinfl`, declared `unsigned g(...) __asm__("__builtin_isinfl")`), given a wide operand: a long double, a _Float128
   and each decimal type, through `...` (which keeps them as they are) and, for a long double, a parameter of its own type. ci's
   natives read a double, which a wide argument does not have: every operand answered as 0.0 (isinfl 0 for an infinity, finitel 1
   for a NaN). Each must answer as the builtin called directly answers of the value as passed (gcc 15.2's, x86-64), the float and
   long double spellings (isinff, finitef, signbitf, ...) as their generic builtin: ci's natives are of the generic one. The
   program checks itself, a difference printed and its status 1. gcc links no __builtin_ symbol: compiled with -DDIRECT_ONLY it
   prints the direct calls' answers alone, which are the lines below. Its output:
     q80 isnan 001100000 isinf 110000000 sign +-0000000 finite 000011111 normal 000011000 signbit 010101001 class 110022344 unord 001100000
     f128 isnan 001100000 isinf 110000000 sign +-0000000 finite 000011111 normal 000011000 signbit 010101001 class 110022344 unord 001100000
     d32 isnan 001100000 isinf 110000000 sign +-0000000 finite 000011111 normal 000011000 signbit 010101001 class 110022344
     d64 isnan 001100000 isinf 110000000 sign +-0000000 finite 000011111 normal 000011000 signbit 010101001 class 110022344
     d128 isnan 001100000 isinf 110000000 sign +-0000000 finite 000011111 normal 000011000 signbit 010101001 class 110022344 */
#include <stdio.h>

#ifndef DIRECT_ONLY
unsigned n_isnan(...) __asm__("__builtin_isnan");
unsigned n_isnanf(...) __asm__("__builtin_isnanf");
unsigned n_isnanl(...) __asm__("__builtin_isnanl");
unsigned n_isinf(...) __asm__("__builtin_isinf");
unsigned n_isinff(...) __asm__("__builtin_isinff");
unsigned n_isinfl(...) __asm__("__builtin_isinfl");
unsigned n_isinf_sign(...) __asm__("__builtin_isinf_sign");
unsigned n_isfinite(...) __asm__("__builtin_isfinite");
unsigned n_finite(...) __asm__("__builtin_finite");
unsigned n_finitef(...) __asm__("__builtin_finitef");
unsigned n_finitel(...) __asm__("__builtin_finitel");
unsigned n_isnormal(...) __asm__("__builtin_isnormal");
unsigned n_signbit(...) __asm__("__builtin_signbit");
unsigned n_signbitf(...) __asm__("__builtin_signbitf");
unsigned n_signbitl(...) __asm__("__builtin_signbitl");
unsigned n_fpclassify(...) __asm__("__builtin_fpclassify");
unsigned n_isunordered(...) __asm__("__builtin_isunordered");
int p_isinfl(long double) __asm__("__builtin_isinfl");
int p_isnanl(long double) __asm__("__builtin_isnanl");
int p_finitel(long double) __asm__("__builtin_finitel");
int p_signbitl(long double) __asm__("__builtin_signbitl");
#endif

static int bad;

static void same(const char *kind, const char *what, int i, int got, int want) {
  if (got != want) { printf("FAIL %s %s of value %d: %d, the direct call's %d\n", kind, what, i, got, want); bad = 1; }
}

static void line(const char *name, const int *r, int sign) {
  printf(" %s ", name);
  for (int i = 0; i < 9; i++) putchar(sign ? (r[i] > 0 ? '+' : r[i] < 0 ? '-' : '0') : '0' + r[i]);
}

/* the values: +inf, -inf, NaN, -NaN, 1, -max, a subnormal (min / 2), 0, -0 */
#define DIRECT(T, x, i)                                                                                          \
  isnan_[i] = __builtin_isnan(x); isinf_[i] = __builtin_isinf(x); sign_[i] = __builtin_isinf_sign(x);           \
  finite_[i] = __builtin_isfinite(x); normal_[i] = __builtin_isnormal(x); signbit_[i] = __builtin_signbit(x) != 0; \
  class_[i] = __builtin_fpclassify(0, 1, 2, 3, 4, x)

#define NATIVE(K, T, x, i)                                                                                       \
  same(K, "isnan(...)", i, n_isnan(x), isnan_[i]); same(K, "isnanf(...)", i, n_isnanf(x), isnan_[i]);           \
  same(K, "isnanl(...)", i, n_isnanl(x), isnan_[i]);                                                             \
  same(K, "isinf(...)", i, n_isinf(x), isinf_[i]); same(K, "isinff(...)", i, n_isinff(x), isinf_[i]);           \
  same(K, "isinfl(...)", i, n_isinfl(x), isinf_[i]); same(K, "isinf_sign(...)", i, (int)n_isinf_sign(x), sign_[i]); \
  same(K, "isfinite(...)", i, n_isfinite(x), finite_[i]); same(K, "finite(...)", i, n_finite(x), finite_[i]);   \
  same(K, "finitef(...)", i, n_finitef(x), finite_[i]); same(K, "finitel(...)", i, n_finitel(x), finite_[i]);   \
  same(K, "isnormal(...)", i, n_isnormal(x), normal_[i]);                                                        \
  same(K, "signbit(...)", i, n_signbit(x) != 0, signbit_[i]); same(K, "signbitf(...)", i, n_signbitf(x) != 0, signbit_[i]); \
  same(K, "signbitl(...)", i, n_signbitl(x) != 0, signbit_[i]);                                                  \
  same(K, "fpclassify(...)", i, n_fpclassify(0, 1, 2, 3, 4, x), class_[i])

#define KIND(K, T, V)                                                                                            \
  static void kind_##T(void) {                                                                                   \
    volatile T v[9] = V;                                                                                         \
    int isnan_[9], isinf_[9], sign_[9], finite_[9], normal_[9], signbit_[9], class_[9], unord_[9];               \
    for (int i = 0; i < 9; i++) { T x = v[i]; DIRECT(T, x, i); }                                                 \
    printf("%s", K);                                                                                             \
    line("isnan", isnan_, 0); line("isinf", isinf_, 0); line("sign", sign_, 1); line("finite", finite_, 0);      \
    line("normal", normal_, 0); line("signbit", signbit_, 0); line("class", class_, 0);                         \
    UNORD_##T                                                                                              \
    printf("\n");                                                                                                \
    NATIVES(K, T)                                                                                                \
  }

#ifdef DIRECT_ONLY
#define NATIVES(K, T)
#else
#define NATIVES(K, T) for (int i = 0; i < 9; i++) { T x = v[i]; NATIVE(K, T, x, i); NATIVE_UNORD(K, T, x, i); }
#endif
#define UNORD_LOOP(T) for (int i = 0; i < 9; i++) { T x = v[i]; unord_[i] = __builtin_isunordered(x, (T)1) | __builtin_isunordered((T)1, x); } line("unord", unord_, 0);
#define UNORD_q80 UNORD_LOOP(q80)
#define UNORD_f128 UNORD_LOOP(f128)
#define UNORD_d32
#define UNORD_d64
#define UNORD_d128

typedef long double q80;
typedef _Float128 f128;
typedef _Decimal32 d32;
typedef _Decimal64 d64;
typedef _Decimal128 d128;

#define BINARY_UNORD(K, T, x, i)                                                                                 \
  same(K, "isunordered(x, 1)", i, n_isunordered(x, (T)1), __builtin_isunordered(x, (T)1));                     \
  same(K, "isunordered(1, x)", i, n_isunordered((T)1, x), __builtin_isunordered((T)1, x));                     \
  same(K, "isunordered(x, 1.0)", i, n_isunordered(x, 1.0), __builtin_isunordered(x, 1.0))

#define NATIVE_UNORD(K, T, x, i) NATIVE_UNORD_##T(K, T, x, i)
#define NATIVE_UNORD_q80(K, T, x, i) BINARY_UNORD(K, T, x, i);                                                  \
  same(K, "isinfl(long double)", i, p_isinfl(x), isinf_[i]); same(K, "isnanl(long double)", i, p_isnanl(x), isnan_[i]); \
  same(K, "finitel(long double)", i, p_finitel(x), finite_[i]); same(K, "signbitl(long double)", i, p_signbitl(x) != 0, signbit_[i])
#define NATIVE_UNORD_f128(K, T, x, i) BINARY_UNORD(K, T, x, i)
#define NATIVE_UNORD_d32(K, T, x, i)
#define NATIVE_UNORD_d64(K, T, x, i)
#define NATIVE_UNORD_d128(K, T, x, i)

#define VALS(I, N, S, MAX, MIN) {I, -I, N, -N, 1.0##S, -MAX, MIN / 2, 0.0##S, -0.0##S}
KIND("q80", q80, VALS(__builtin_infl(), __builtin_nanl(""), L, __LDBL_MAX__, __LDBL_MIN__))
KIND("f128", f128, VALS(__builtin_inff128(), __builtin_nanf128(""), F128, __FLT128_MAX__, __FLT128_MIN__))
KIND("d32", d32, VALS(__builtin_infd32(), __builtin_nand32(""), DF, __DEC32_MAX__, __DEC32_MIN__))
KIND("d64", d64, VALS(__builtin_infd64(), __builtin_nand64(""), DD, __DEC64_MAX__, __DEC64_MIN__))
KIND("d128", d128, VALS(__builtin_infd128(), __builtin_nand128(""), DL, __DEC128_MAX__, __DEC128_MIN__))

int main(void) {
  kind_q80();
  kind_f128();
  kind_d32();
  kind_d64();
  kind_d128();
  return bad;
}
