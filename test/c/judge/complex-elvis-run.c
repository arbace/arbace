/* c-complex-1222: GNU's `a ?: b` of an operand that is no integer: a complex, a floating and a wide (long double, __int128) one, evaluated
   once, its own truth asked (a complex's either part, 6.3.1.2), converted to the result's type. ci refused it by name ("GNU ?: of a
   non-integer").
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

static int calls;
static cd count(cd x) { calls++; return x; }
static double dcount(double x) { calls++; return x; }

int main(void) {
  double O = 0, N = O / O;
  cd z = Z(0, 0), w = Z(3, 4), q = Z(1, 2);
  C(w ?: q, "3 4");
  C(z ?: q, "1 2");
  C(Z(0, 5) ?: q, "0 5");
  C(Z(5, 0) ?: q, "5 0");
  C(Z(-0.0, -0.0) ?: q, "1 2");
  C(Z(0, N) ?: q, "0 nan");
  /* evaluated once */
  C(({ cd r = count(w) ?: count(q); r + calls; }), "4 4");
  C(({ cd r = count(z) ?: count(q); r + calls; }), "4 2");
  C(({ double r = dcount(2) ?: dcount(7); r + calls; }), "6 0");
  C(({ cd a[3] = { z, w, q }, *p = a; cd r = *p++ ?: *p++; r + (p - a); }), "5 4");
  /* the result's type: the other operand's */
  C(({ cf f = 1.5f; __imag__ f = -0.0f; f ?: q; }), "1.5 -0");
  C(({ cf f = 0; f ?: q; }), "1 2");
  C(w ?: 7, "3 4");
  C(z ?: 7, "7 0");
  C(z ?: 2.5, "2.5 0");
  C(O ?: q, "1 2");
  C(2.5 ?: q, "2.5 0");
  C(O ?: O ?: 3.5, "3.5 0");
  C((int) O ?: q, "1 2");
  C(5 ?: q, "5 0");
  C(5 ?: 0.5, "5 0");
  C(0.5f ?: 9, "0.5 0");
  C(sizeof(1.5f ?: q), "16 0");
  C(sizeof(1.0L ?: 1), "16 0");
  C(sizeof((cf) q ?: 1.0), "16 0");
  /* real operands of the other kinds */
  C(N ?: 5, "nan 0");
  C(1e-320 ?: 5.0, "9.9998886718268301e-321 0");
  C(1e-4000L ?: 5, "0 0");
  C((1e-4000L ?: 5) > 0, "1 0");
  C(0.0L ?: 5, "5 0");
  C(2.5L ?: 5, "2.5 0");
  C(((__int128) 1 << 100 ?: 5) >> 99, "2 0");
  C((__int128) O ?: 6, "6 0");
  C(({ cl l = 0; __imag__ l = 1e-4000L; __imag__ (l ?: 1) > 0; }), "1 0");
  C(({ ci k = 0; k ?: 3 + 4i; }), "3 4");
  C(({ ci k = 3i; k ?: 5; }), "0 3");
  C(({ int i = 0; double d = 0; (d ?: (i++, 4.0)) + i; }), "5 0");
  C(({ int i = 0; double d = 3; (d ?: (i++, 4.0)) + i; }), "3 0");
  C(({ double d = 0; d ?: 0 ? 1 : 2; }), "2 0");
  printf("%d checks, first failed %d\n", n, fails);
  return fails;
}
