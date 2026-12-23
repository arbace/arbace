/* Item 481's second fix round (the re-check's r1-nanmat.c, a subset: 13 of its 25 encodings, 169 of its 625 lines):
   + - * / of long double operands at run time, each pair of quiet and signaling NaNs with and without payloads, a
   pseudo-NaN, a pseudo-infinity, an unnormal, a pseudo-denormal and the least normal of its value, 1; the six comparisons,
   !, &&, += -= ++ --. x87's rule (f80_prop, crt's qprop) and the 387's unsupported encodings (f80_cl); a pseudo-denormal
   equal to the least normal (the re-check's finding 3, f80_cmp). gcc 15.2 at -O0 prints these lines (the re-check's
   r1-nanmat.gcc, its lines of these pairs). Controls f80-prop-small (of two NaNs the smaller significand), f80-prop-quiet
   (a signaling NaN not quieted), f80-prop-pseudo (no pseudo-NaN test), f80-cmp-pden (a pseudo-denormal compared by its
   bits: pden,min and min,pden).
   c2r-run: equal */
#include <stdio.h>
#include <string.h>
typedef unsigned long long u64;
struct b { u64 m; unsigned short e; const char *n; };
static const struct b T[] = {
 {0xc000000000000000,0x7fff,"qn"},
 {0xc000000000000000,0xffff,"-qn"},
 {0xc000000000000123,0x7fff,"qp"},
 {0xc000000000000124,0xffff,"-qp"},
 {0x8000000000000001,0x7fff,"sn"},
 {0xa000000000000000,0xffff,"-sn"},
 {0xbfffffffffffffff,0x7fff,"sm"},
 {0x4000000000000001,0x7fff,"psn"},
 {0,0x7fff,"pinf"},
 {0x4000000000000000,0x3fff,"unn"},
 {0x8000000000000000,0,"pden"},
 {0x8000000000000000,1,"min"},
 {0x8000000000000000,0x3fff,"1"}};
#define N ((int)(sizeof T / sizeof *T))
static long double mk(int i) { long double x = 0; memcpy(&x, &T[i].m, 8); memcpy((char *)&x + 8, &T[i].e, 2); return x; }
static void pr(long double x) { u64 m; unsigned short e; memcpy(&m, &x, 8); memcpy(&e, (char *)&x + 8, 2); printf(" %04x:%016llx", e, m); }
int main(void) {
  for (int i = 0; i < N; i++) for (int j = 0; j < N; j++) {
    long double a = mk(i), b = mk(j), c;
    printf("%s,%s", T[i].n, T[j].n);
    pr(a + b); pr(a - b); pr(a * b); pr(a / b);
    printf(" %d%d%d%d%d%d", a == b, a != b, a < b, a <= b, a > b, a >= b);
    printf(" %d%d", !(a < b), a && b);
    c = a; c += b; pr(c); c = a; c -= b; pr(c); c = a; c++; pr(c); c = a; --c; pr(c);
    printf("\n");
  }
  return 0;
}
