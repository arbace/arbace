/* ci-run verdict: exit 0. An asm label on a function gcc expands in place changes no call of it: fabs, isnan, isinf, finite and
   theirs of float and long double, isdigit, isascii, toascii and abs' are never called, at -O0 either; one it calls goes to the
   label's (floor at -O0; not here, -O2 folds it). The function's address is the label's (the review of c-left-3-1223, finding 2).
   gcc 15.2.0, -O0 and -O2: 0. */
#define F(R, N, ...) R N(__VA_ARGS__) __asm__("my_" #N); R my_##N(__VA_ARGS__) { called++; return 0; }
static int called;
F(double, fabs, double) F(float, fabsf, float) F(long double, fabsl, long double)
F(int, isnan, double) F(int, isnanf, float) F(int, isnanl, long double)
F(int, isinf, double) F(int, isinff, float) F(int, isinfl, long double)
F(int, finite, double) F(int, finitef, float) F(int, finitel, long double)
F(int, isdigit, int) F(int, isascii, int) F(int, toascii, int)
F(int, abs, int) F(long, labs, long) F(long long, llabs, long long)
int own(int) __asm__("isalpha_of_mine");
int isalpha_of_mine(int c) { return c + 1; }
int main(void) {
  volatile double d = -2.5, inf = __builtin_inf();
  volatile int x = '7', z = 'z' + 128, n = -8;
  if (fabs(d) != 2.5 || fabsf(d) != 2.5f || fabsl(d) != 2.5L) return 1;
  if (isnan(d) || isnanf(d) || isnanl(d) || !isnan(inf - inf) || isinf(d) || !isinff(inf) || !isinfl(inf)) return 2;
  if (!finite(d) || finitef(inf) || !finitel(d)) return 3;
  if (!isdigit(x) || isdigit(z) || isascii(z) || !isascii(x) || toascii(z) != 'z') return 4;
  if (abs(n) != 8 || labs(n) != 8 || llabs(n) != 8) return 5;
  if (called != 0) return 6;
  double (*volatile f)(double) = fabs;
  if (f(d) != 0 || called != 1) return 7;
  return own(4) == 5 ? 0 : 8;
}
