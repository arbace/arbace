// Constants in a program that asks for the floating exceptions: gcc 15.2 folds them in its front end and raises nothing (-O0, the
// pragma FENV_ACCESS on or off), but for an operation whose result is invalid, infinite or an overflow, or a value out of the
// integer's range, which its processor computes. consts.gcc: its output
#include <fenv.h>
#include <stdio.h>
#include <math.h>
#define T(n, ...) do { feclearexcept(FE_ALL_EXCEPT); { __VA_ARGS__; } printf("%s %x\n", n, fetestexcept(FE_ALL_EXCEPT)); } while (0)
volatile float f; volatile int i; volatile double d; volatile _Float16 h; volatile long double L; volatile unsigned long long u;
int main(void) {
  T("f=0.1", f = 0.1); T("f=0.1f", f = 0.1f); T("i=2.5", i = 2.5); T("f=16777217", f = 16777217); T("f=1e300", f = 1e300); T("f=1e-46", f = 1e-46);
  T("d=0.1L", d = 0.1L); T("h=0.1", h = 0.1); T("nan<1", i = __builtin_nan("") < 1); T("1/3", d = 1.0 / 3);
  T("1/0", d = 1.0 / 0.0); T("0/0", d = 0.0 / 0.0); T("0.1+0.2", d = 0.1 + 0.2); T("1e308*10", d = 1e308 * 10); T("(int)1e20", i = (int)1e20);
  T("u=-1.5", u = (unsigned long long)-1.5); T("(float)0.1*3", d = (float)0.1 * 3); T("L=1/3", L = 1.0L / 3); T("d=(1LL<<60)+1", d = (1LL << 60) + 1); T("-(float)0.1", f = -(float)0.1);
  T("sqrt-1", d = sqrt(-1.0)); T("nan==1", i = __builtin_nan("") == 1);
  T("local", double x = 0.1; float y = x; f = y); T("init", float y = 0.1; f = y); T("cond", d = i ? 0.1f : 0.2); T("arg", printf("%.0s", (char *)""), f = (float)(0.1 + 0));
}
