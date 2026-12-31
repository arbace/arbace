/* Our own writing: the caller of hosted-floats.c. */
#include <fenv.h>
#include <stdio.h>
void ours(void);
double sums(const double *a, int n); float narrow(float a, float b); long double wide(long double a, double b); double deep(int n, double x);
long double third(long double x); unsigned long wide_ulong(long double x); int whole(long double x); double of_ulong(unsigned long x); int order(double a, double b); long to_long(double x);
void out(const char *what, unsigned long bits) { printf("%s %lx\n", what, bits); }
double theirs(double x) { return x * 0.75 + 1; }
float mix(float a, float b) { return a * 2 - b; }
void smudge(void) {
#ifdef __aarch64__
  __asm__ volatile("mvni v0.4s, #0; mov v1.16b, v0.16b; mov v7.16b, v0.16b; mov v16.16b, v0.16b; mov v17.16b, v0.16b; mov v23.16b, v0.16b; mov v31.16b, v0.16b" ::: "v0", "v1", "v7", "v16", "v17", "v23", "v31");
#else
  __asm__ volatile("pcmpeqd %%xmm15, %%xmm15; movaps %%xmm15, %%xmm8; movaps %%xmm15, %%xmm0; movaps %%xmm15, %%xmm7" ::: "xmm0", "xmm7", "xmm8", "xmm15");
#endif
}
int main(void) {
  static const int modes[] = { FE_TONEAREST, FE_DOWNWARD, FE_UPWARD, FE_TOWARDZERO };
  double a[] = { 0.1, 0.2, 0.3, 1e17, -7 };
  ours();
  for (int i = 0; i < 4; i++) {
    fesetround(modes[i]);
    printf("%d %a %a %La %a %La %a\n", i, sums(a, 5), narrow(0.1f, 0.7f), wide(0.1L, 0.3), deep(4, 0.1), third(1), of_ulong(0x8000000000000401UL));
  }
  fesetround(FE_TONEAREST);
  feclearexcept(FE_ALL_EXCEPT); volatile double zero = 0; volatile long double lz = 0, ly = 1 / lz; /* (the x87's flags alone) */
  printf("before %x\n", fetestexcept(FE_ALL_EXCEPT)); printf("%d", whole(3)); printf(" after %x\n", fetestexcept(FE_ALL_EXCEPT));
  printf("%lx", wide_ulong(1e19L)); printf(" still %x\n", fetestexcept(FE_ALL_EXCEPT) & ~FE_INVALID);
  feclearexcept(FE_ALL_EXCEPT); third(1); printf("inexact %x\n", fetestexcept(FE_ALL_EXCEPT));
  feclearexcept(FE_ALL_EXCEPT); printf("%d", order(1, zero / zero)); printf(" invalid %x\n", fetestexcept(FE_ALL_EXCEPT));
  return 0;
}
