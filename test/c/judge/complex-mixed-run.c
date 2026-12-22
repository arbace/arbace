/* c-complex-1222: an operation of a real and a complex operand, as gcc 15.2 computes it (gcc/c/c-typeck.cc's build_binary_op): the
   real operand is converted to the part type and stays real. z + r, r + z and z - r change the real part alone, r - z negates the
   imaginary one, z * r, r * z and z / r take each part by itself; r / z alone gives r an imaginary 0. ci converted the real operand
   to complex first: an imaginary -0 became +0, an infinity times 2 a NaN beside it. ++ and -- of a complex step the real part alone.
   Status 0 when ci agrees with gcc 15.2 (x86-64, -O0 and -O2, 2026-12-22), else the first check that failed. */
#include <stdio.h>
#include <string.h>

typedef _Complex double cd;
typedef _Complex float cf;
typedef _Complex long double cl;
typedef _Complex int ci;
typedef _Complex _Float16 ch;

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

static double inf(void) { return __builtin_inf(); }
static double minus0(void) { return -0.0; }

int main(void) {
  double I = inf(), O = minus0(), r = 2.0;
  cd z = Z(1, O), w = Z(I, 1), q = Z(1, 2);
  C(z + r, "3 -0");
  C(r + z, "3 -0");
  C(z - r, "-1 -0");
  C(r - z, "1 0");
  C(z * r, "2 -0");
  C(r * z, "2 -0");
  C(z / r, "0.5 -0");
  C(r / z, "2 0");
  C(z * -r, "-2 0");
  C(Z(O, O) / r, "-0 -0");
  C(Z(O, O) / -r, "0 0");
  C(w + r, "inf 1");
  C(w * r, "inf 2");
  C(r * w, "inf 2");
  C(w / r, "inf 0.5");
  C(r / w, "0 0");
  C(w / 0.0, "inf inf");
  C(q / 0.0, "inf inf");
  C(q / I, "0 0");
  C(q * I, "inf inf");
  C(I * q, "inf inf");
  C(q / Z(0, 0), "inf inf");
  /* the real operand of another type: an integer, a float, a long double */
  C(w * 2, "inf 2");
  C(2 * w, "inf 2");
  C(w / 2, "inf 0.5");
  C(w * 2.0f, "inf 2");
  C(q + 7, "8 2");
  C(7 - q, "6 -2");
  C(z - 1u, "0 -0");
  C(q * (char) 3, "3 6");
  C(z + 2.0L, "3 -0");
  C(w / 2.0L, "inf 0.5");
  C(q + 9007199254740993LL, "9007199254740992 2");
  /* parts of the other formats; an integer beside _Float16 parts goes to float, in which gcc computes them */
  C(({ ch h = 1.0f16; __imag__ h = -0.0f16; h + 2049; }), "2050 -0");
  C(({ ch h = 1.5f16 + 0.5f16 * 1i; 4097 - h; }), "4096 -0.5");
  C(({ ch h = 1.5f16 + 0.5f16 * 1i; h * 2049; }), "3074 1024");
  C(({ ch h = 1.5f16 + 0.5f16 * 1i; h / 2049; }), "0.00073194503784179688 0.00024402141571044922");
  C(({ ch h = 1.5f16 + 0.5f16 * 1i; 2049 / h; }), "1229 -409.75");
  C(({ ch h = 1.5f16; h += 2049; h; }), "2050 0");
  C(({ cf f = 1.5f; __imag__ f = -0.0f; f + 1.0f; }), "2.5 -0");
  C(({ cf f = 1.5f; __imag__ f = -0.0f; f + 1.0; }), "2.5 -0");
  C(({ cf f = 0.1f + 0.7fi; f * 0.1; }), "0.010000000149011612 0.06999999880790711");
  C(({ cf f = 0.1f + 0.7fi; 0.1 / f; }), "0.020000000953674341 -0.1400000022053719");
  C(({ cf f = 0.1f + 0.7fi; f / 3; }), "0.033333335071802139 0.23333333432674408");
  C(({ cl l = 1.0L; __imag__ l = -0.0L; l + 1; }), "2 -0");
  C(({ cl l = 1.0L; __imag__ l = -0.0L; 1 - l; }), "0 0");
  C(({ cl l = I; __imag__ l = 1; l * 2.0L; }), "inf 2");
  C(({ cl l = I; __imag__ l = 1; l / 2.0L; }), "inf 0.5");
  /* integer parts */
  C(({ ci k = 250 + 13i; k / 3; }), "83 4");
  C(({ ci k = 250 + 13i; 7000 / k; }), "28 0");
  C(({ ci k = 250 + 13i; 7 - k; }), "-243 -13");
  C(({ ci k = 250 + 13i; k * 3 + 1; }), "751 39");
  /* compound assignments */
  C(({ cd a = z; a += r; a; }), "3 -0");
  C(({ cd a = z; a -= r; a; }), "-1 -0");
  C(({ cd a = w; a *= r; a; }), "inf 2");
  C(({ cd a = w; a /= r; a; }), "inf 0.5");
  C(({ cd a = z; a += 1; a -= 1; a; }), "1 -0");
  C(({ cf f = 0.1f + 0.7fi; f *= 0.1; f; }), "0.0099999997764825821 0.070000000298023224");
  /* a complex one: every operand has two parts */
  C(z + (cd) r, "3 0");
  C((cd) r - z, "1 0");
  C(z * (cd) r, "2 0");
  C(w + z, "inf 1");
  C(z - z, "0 0");
  /* ++ and --: the real part */
  C(({ cd a = z; a++; a; }), "2 -0");
  C(({ cd a = z; a++; }), "1 -0");
  C(({ cd a = z; ++a; }), "2 -0");
  C(({ cd a = z; --a; }), "0 -0");
  C(({ cd a = z; a--; a; }), "0 -0");
  C(({ cd a = Z(-1, O); a++; a; }), "0 -0");
  C(({ cd a = Z(1, O); a--; a; }), "0 -0");
  C(({ cf f = 0; __imag__ f = -0.0f; f++; f; }), "1 -0");
  C(({ cl l = 0; __imag__ l = -0.0L; --l; l; }), "-1 -0");
  C(({ cd a[2] = { z, z }, *p = a; (*p++)++; a[0] + *p; }), "3 -0");
  C(({ cd a = Z(I, 1); a++; a; }), "inf 1");
  printf("%d checks, first failed %d\n", n, fails);
  return fails;
}
