/* c-complex-1222: a complex constant's value. gcc folds the product and the quotient of two constants by MPC, each part correctly
   rounded (fold-const.cc's const_binop), where the same operation at run time rounds each step: (1.1 + 2.2i) * (3.3 + 4.7i) differs in
   both parts' last bits. ci computed every constant expression as at run time, a static object's initializer too. A product
   that overflows and a quotient by 0 are not folded: the run time's. And an imaginary constant's own value: a long double's and
   a 64-bit integer's exact (item 333; asked here). A part that is 0 has its sign (-1.0i * 1.0i is 1 - 0i).
   Status 0 when ci agrees with gcc 15.2 (x86-64, -O0 and -O2, 2026-12-22), else the first check that failed. */
#include <stdio.h>
#include <string.h>

typedef _Complex double cd;
typedef _Complex float cf;
typedef _Complex long double cl;
typedef _Complex int ci;

static int fails, n;
static const char *num(char *b, double x) { if (x != x) return "nan"; sprintf(b, "%.17g", x); return b; }
static void check(const char *s, double re, double im, const char *want) {
  char a[40], b[40], got[90];
  sprintf(got, "%s %s", num(a, re), num(b, im));
  n++;
  if (strcmp(got, want)) { printf("%d %s: %s, gcc %s\n", n, s, got, want); if (!fails) fails = n; }
}
#define C(x, want) do { __typeof__(x) v_ = (x); check(#x, (double) __real__ v_, (double) __imag__ v_, want); } while (0)
#define Z(re, im) __builtin_complex((double) (re), (double) (im))

static cd sp = (0.1 + 0.2i) * (0.3 + 0.7i), sq = (1.3 + 2.9i) / (7.1 + 0.3i);
static cl slp = (0.1L + 0.2Li) * (0.3L + 0.7Li);
static cd s1 = -1.0i * 1.0i, s2 = -1.0i / (1.0 + 0.0i);
static cl s3 = -1.0Li * 1.0Li;
static int calls;
static double side(void) { calls++; return 5; }
static const double k = 1.1;
#define L64(x) (double) ((unsigned long long) (x) >> 32) + (double) ((unsigned long long) (x) & 0xffffffff) * 1i

int main(void) {
  volatile cd a = 1.1 + 2.2i, b = 3.3 + 4.7i;
  C((1.1 + 2.2i) * (3.3 + 4.7i), "-6.7100000000000009 12.430000000000001");
  C(a * b, "-6.7100000000000017 12.43");
  C((0.1 + 0.2i) * (0.3 + 0.7i), "-0.11 0.13");
  C((1.3 + 2.9i) / (7.1 + 0.3i), "0.20000000000000001 0.40000000000000002");
  C((5.1 + 1.7i) / (3.3 + 9.9i), "0.30909090909090908 -0.41212121212121211");
  C(2.0 / (0.3 + 0.7i), "1.0344827586206897 -2.4137931034482758");
  C((0.1f + 0.2fi) * (0.3f + 0.7fi), "-0.10999999940395355 0.13000001013278961");
  C((0.1f + 0.2fi) / (0.3f + 0.7fi), "0.29310345649719238 -0.017241373658180237");
  C((cf) 0.1f * (0.3 + 0.7i), "0.030000000447034835 0.070000001043081281");
  C(sp, "-0.11 0.13");
  C(sq, "0.20000000000000001 0.40000000000000002");
  C(slp - (0.1L + 0.2Li) * (0.3L + 0.7Li), "0 0");
  C(1i * 1i, "-1 0");
  /* not folded */
  C((1e308 + 1e308i) * (1e308 + 1e308i), "nan inf");
  C((1.0 + 1.0i) / (0.0 + 0.0i), "inf inf");
  C((1.0 + 1i) * __builtin_inf(), "inf inf");
  /* read from an object: the run time's (gcc -O2 folds k's) */
  C(a * (3.3 + 4.7i), "-6.7100000000000017 12.43");
  C((k + 2.2i) * (3.3 + 4.7i), "-6.7100000000000017 12.43");
  /* an operand's effect made */
  C(({ calls = 0; cd r = (__imag__ side() + 2i) * (3.0 + 4i); __real__ r += 100 * calls; r; }), "92 6");
  /* a 0's sign: that of the sum of its two products (MPC's) */
  C(-1.0i * 1.0i, "1 -0");
  C(-1.0i * (1.0 + 0.0i), "0 -1");
  C(-(0.0 - 1.0i) * (1.0 + 0.0i), "-0 1");
  C(-1.0i / (1.0 + 0.0i), "-0 -1");
  C(-1.0i / 1.0i, "-1 0");
  C(1.0 / -1.0i, "-0 1");
  C((-1.0 - (0.0 + 0.0i)) * (1.0 + 0.0i), "-1 -0");
  C(-1.0fi * 1.0fi, "1 -0");
  C(-1.0fi / (1.0f + 0.0fi), "-0 -1");
  C(-1.0Li * 1.0Li, "1 -0");
  C(-1.0Li / (1.0L + 0.0Li), "-0 -1");
  C((1.0 + 1i) * (1.0 + 1i), "0 2");
  C((1.0 - 1i) * (-1.0 - 1i), "-2 0");
  C((1.0 + 1i) / (1.0 + 1i), "1 0");
  C(s1, "1 -0");
  C(s2, "-0 -1");
  C(s3, "1 -0");
  /* the parts given one by one */
  C(__builtin_complex(1.1, 2.2) * (3.3 + 4.7i), "-6.7100000000000009 12.430000000000001");
  C((1.3 + 2.9i) / __builtin_complex(7.1, 0.3), "0.20000000000000001 0.40000000000000002");
  C(({ calls = 0; cd r = __builtin_complex(side(), 2.0) * (3.0 + 4i); __real__ r += 100 * calls; r; }), "107 26");
  C(({ calls = 0; double r = __imag__ __builtin_complex(side(), 2.0); r + 100 * calls; }), "102 0");
  /* imaginary constants */
  C(__imag__ 0.1Li - 0.1L, "0 0");
  C(__imag__ 1e-400Li > 0, "1 0");
  C(({ _Complex long long k = 9007199254740993i; L64(__imag__ k); }), "2097152 1");
  C(({ _Complex unsigned long long k = 18446744073709551615ui; L64(__imag__ k); }), "4294967295 4294967295");
  C(({ cl l = 9007199254740993i; __imag__ l - 9007199254740992.0L; }), "1 0");
  C(({ _Complex long long k = 9007199254740993 + 0i; L64(__real__ k); }), "2097152 1");
  C(-1.0i, "-0 -1");
  C(0.0 - (1.0 + 0.0i), "-1 -0");
  C(sizeof(18446744073709551615i), "32 0");
  C(sizeof(5i), "8 0");
  C(sizeof(3000000000i), "16 0");
  printf("%d checks, first failed %d\n", n, fails);
  return fails;
}
