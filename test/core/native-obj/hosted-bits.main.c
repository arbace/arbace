/* Our own writing: the caller of hosted-bits.c. */
#include <stdio.h>
#include <string.h>
int seven(double); int sevenf(float); int sevenl(long double); double mag(double); float magf(float); long double magl(long double), magdl(double);
double as(double, double); float asf(float, float); long double asl(long double, long double); double plain(double); double calls(double, char *); void out(int); int once(double);
extern long steps;
static unsigned long d(double x) { unsigned long r; memcpy(&r, &x, 8); return r; }
static unsigned f(float x) { unsigned r; memcpy(&r, &x, 4); return r; }
#ifdef __aarch64__
static void l(long double x) { unsigned long r[2]; memcpy(r, &x, 16); printf(" %lx:%lx", r[0], r[1]); }
#else
static void l(long double x) { unsigned long r = 0; unsigned short e; memcpy(&r, &x, 8); memcpy(&e, (char *) &x + 8, 2); printf(" %lx:%x", r, e); }
#endif
int main(void) {
  static const unsigned long ds[] = { 0, 1, 0xfffffffffffff, 0x10000000000000, 0x3ff8000000000000, 0x7fefffffffffffff, 0x7ff0000000000000, 0x7ff0000000000001, 0x7ff8000000000000, 0x36a0000000000000, 0x380fffffffffffff };
  static const unsigned fs[] = { 0, 1, 0x7fffff, 0x800000, 0x3fc00000, 0x7f7fffff, 0x7f800000, 0x7f800001, 0x7fc00000 };
  static const double ls[] = { 0, 1.5, 1e300, 4e-320 };
  char to[64];
  for (int i = 0; i < 2 * (int) (sizeof ds / sizeof *ds); i++) {
    unsigned long u = ds[i / 2] | (unsigned long) (i & 1) << 63; double x; memcpy(&x, &u, 8);
    printf("%d %lx %lx %lx", seven(x), d(mag(x)), d(as(1.5, x)), d(as(x, -2.0))); l(magdl(x)); printf(" %d\n", once(x));
  }
  for (int i = 0; i < 2 * (int) (sizeof fs / sizeof *fs); i++) { unsigned u = fs[i / 2] | (unsigned) (i & 1) << 31; float x; memcpy(&x, &u, 4); printf("%d %x %x %x\n", sevenf(x), f(magf(x)), f(asf(1.5f, x)), f(asf(x, -2.0f))); }
  for (int i = 0; i < 8; i++) { long double x = ls[i / 2]; if (i & 1) x = -x; printf("%d", sevenl(x)); l(magl(x)); l(asl(2.5L, x)); l(asl(x, -1.0L)); printf("\n"); }
  printf("%d %d %d\n", sevenl(__builtin_infl()), sevenl(-__builtin_nanl("")), sevenl(1e-4940L)); printf("%g %g\n", plain(-2.5), calls(6.25, to)); puts(to); out(2); printf("%ld\n", steps); return 0;
}
