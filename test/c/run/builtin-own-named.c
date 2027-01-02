/* ci-run verdict: exit 0. A program that defines the library's functions itself, each by the builtin of its name: gcc computes these builtins in place at every level, so none is a call of the
   program's function: neither in the function itself, which would have no end, nor in another, where the function's own count of its calls tells (builtin-args-0102; found with C to Rust's
   object-builtin-own.c). A ticket machine's sums. gcc 15.2.0, -O0 and -O2: 0. */
typedef _Complex double cd; typedef _Complex float cf; typedef _Complex long double cl;
static int rung;
int abs(int x) { rung++; return __builtin_abs(x); }
long labs(long x) { rung++; return __builtin_labs(x); }
long long llabs(long long x) { rung++; return __builtin_llabs(x); }
double fabs(double x) { rung++; return __builtin_fabs(x); }
float fabsf(float x) { rung++; return __builtin_fabsf(x); }
long double fabsl(long double x) { rung++; return __builtin_fabsl(x); }
double copysign(double x, double y) { rung++; return __builtin_copysign(x, y); }
float copysignf(float x, float y) { rung++; return __builtin_copysignf(x, y); }
long double copysignl(long double x, long double y) { rung++; return __builtin_copysignl(x, y); }
int isdigit(int c) { rung++; return __builtin_isdigit(c); }
int isascii(int c) { rung++; return __builtin_isascii(c); }
int toascii(int c) { rung++; return __builtin_toascii(c); }
double creal(cd z) { rung++; return __builtin_creal(z); }
float cimagf(cf z) { rung++; return __builtin_cimagf(z); }
long double cimagl(cl z) { rung++; return __builtin_cimagl(z); }
cd conj(cd z) { rung++; return __builtin_conj(z); }
int main(void) {
  volatile int n = -70, digit = '7', high = 200; volatile long w = -5000000000; volatile double d = -2.5, zero = 0.0; volatile float f = -0.25f; volatile long double l = -1e4000L;
  volatile cd z = __builtin_complex(1.5, -4.0); volatile cf y = __builtin_complex(2.0f, 3.0f); volatile cl v = __builtin_complex(1.0L, 0x1p-70L);
  /* the functions, by their addresses */
  int (*volatile whole)(int) = abs, (*volatile figure)(int) = isdigit, (*volatile plain)(int) = isascii, (*volatile low)(int) = toascii;
  long (*volatile wide)(long) = labs; long long (*volatile wider)(long long) = llabs;
  double (*volatile real)(double) = fabs, (*volatile sign)(double, double) = copysign, (*volatile first)(cd) = creal;
  float (*volatile less)(float) = fabsf, (*volatile lesser)(float, float) = copysignf, (*volatile second)(cf) = cimagf;
  long double (*volatile more)(long double) = fabsl, (*volatile most)(long double, long double) = copysignl, (*volatile third)(cl) = cimagl;
  cd (*volatile other)(cd) = conj;
  if (whole(n) != 70 || wide(w) != 5000000000 || wider(w) != 5000000000) return 1;
  if (real(d) != 2.5 || less(f) != 0.25f || more(l) != 1e4000L || 1 / real(-zero) < 0) return 2;
  if (sign(3, d) != -3 || lesser(3, f) != -3 || most(3, l) != -3 || 1 / sign(zero, d) > 0) return 3;
  if (!figure(digit) || figure(high) || plain(high) || !plain(digit) || low(high) != 72) return 4;
  if (first(z) != 1.5 || second(y) != 3 || third(v) != 0x1p-70L || __imag__ other(z) != 4 || __real__ other(z) != 1.5) return 5;
  if (rung != 21) return 6;
  /* the builtins elsewhere in the unit, their arguments of other types too, one with an effect: the count stays */
  if (__builtin_abs(n) != 70 || __builtin_abs(d) != 2 || __builtin_labs(n) != 70 || __builtin_llabs(w) != 5000000000 || __builtin_imaxabs(w) != 5000000000) return 7;
  if (__builtin_fabs(n) != 70 || __builtin_fabsf(d) != 2.5f || __builtin_fabsl(n) != 70 || __builtin_copysign(n, d) != -70 || __builtin_copysignf(1, d) != -1 || __builtin_copysignl(1, n) != -1) return 8;
  if (__builtin_isdigit('7' + 0.5) != 1 || __builtin_isascii(high) != 0 || __builtin_toascii(high + 0.5) != 72) return 9;
  if (__builtin_creal(d) != -2.5 || __builtin_cimag(d) != 0 || __builtin_cimagf(z) != -4 || __imag__ __builtin_conj(y) != -3 || __builtin_creall(v) != 1) return 10;
  int step = -3; int once = __builtin_abs(step++); if (once != 3 || step != -2) return 11;
  return rung == 21 ? 0 : 12;
}
