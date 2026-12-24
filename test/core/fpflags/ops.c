/* The floating exceptions of float and double by operation (fp-flags-1224, doc/core/SPEC.md §12): a line an operation, the number of
   its cases and a digest of each one's operands, result and flags, for each pair of an edge list's operands and for 3000 random
   ones. ops.gcc is gcc 15.2's own executable's output, the same at -O0 -frounding-math and at -O2 -frounding-math -ftrapping-math.
   Usage: ops [LINES]: each case of the edges and of LINES random operands also printed, to find the case behind a digest. */
#include <fenv.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
typedef unsigned long u64;
typedef unsigned int u32;
static u64 seed = 0x9e3779b97f4a7c15ul;
static u64 rnd(void) { seed ^= seed << 13; seed ^= seed >> 7; seed ^= seed << 17; return seed * 0x2545f4914f6cdd1dul; }
/* a result's bits, every NaN one value: which operand's payload stays is the order gcc took them in, no flag */
static u64 bd(double d) { u64 b; if (__builtin_isnan(d)) return 0x7ff8000000000000ul; memcpy(&b, &d, 8); return b; }
static u32 bf(float d) { u32 b; if (__builtin_isnanf(d)) return 0x7fc00000; memcpy(&b, &d, 4); return b; }
static int quietly;
static struct { const char *op; u64 n, dig; } tab[64]; static int ntab;
static void tally(const char *op, u64 a, u64 b, u64 r, int fl) {
  int i = 0; while (i < ntab && strcmp(tab[i].op, op)) i++;
  if (i == ntab) { tab[ntab].op = op; tab[ntab++].dig = 0xcbf29ce484222325ul; }
  u64 v[4] = { a, b, r, fl }, h = tab[i].dig; tab[i].n++;
  for (int k = 0; k < 4; k++) { h = (h ^ v[k]) * 0x100000001b3ul; h ^= h >> 29; }
  tab[i].dig = h;
}
static void tallies(const char *what) { for (int i = 0; i < ntab; i++) printf("%s %s %lu %016lx\n", what, tab[i].op, tab[i].n, tab[i].dig); ntab = 0; memset(tab, 0, sizeof tab); }
static void put(const char *op, u64 a, u64 b, u64 r, int fl) {
  if (quietly) { tally(op, a, b, r, fl); return; }
  printf("%s %lx %lx = %lx %c%c%c%c%c\n", op, a, b, r, fl & FE_INVALID ? 'V' : '-', fl & FE_DIVBYZERO ? 'Z' : '-', fl & FE_OVERFLOW ? 'O' : '-',
    fl & FE_UNDERFLOW ? 'U' : '-', fl & FE_INEXACT ? 'I' : '-');
}
#define FL (FE_INVALID | FE_DIVBYZERO | FE_OVERFLOW | FE_UNDERFLOW | FE_INEXACT)
#define OP(nm, T, a, b, R, ex, bits) { T x, y; R r; memcpy((void *)&x, &a, sizeof x); memcpy((void *)&y, &b, sizeof y); \
  feclearexcept(FE_ALL_EXCEPT); r = ex; int fl = fetestexcept(FL); R q = r; put(nm, a, b, bits, fl); }
#define VD volatile double
#define VF volatile float
static void dd(u64 a, u64 b) {
  OP("d+", VD, a, b, VD, x + y, bd(q)) OP("d-", VD, a, b, VD, x - y, bd(q)) OP("d*", VD, a, b, VD, x * y, bd(q)) OP("d/", VD, a, b, VD, x / y, bd(q))
  OP("d<", VD, a, b, volatile int, x < y, q) OP("d<=", VD, a, b, volatile int, x <= y, q) OP("d>", VD, a, b, volatile int, x > y, q)
  OP("d>=", VD, a, b, volatile int, x >= y, q) OP("d==", VD, a, b, volatile int, x == y, q) OP("d!=", VD, a, b, volatile int, x != y, q)
}
static void ff(u32 a, u32 b) {
  OP("f+", VF, a, b, VF, x + y, bf(q)) OP("f-", VF, a, b, VF, x - y, bf(q)) OP("f*", VF, a, b, VF, x * y, bf(q)) OP("f/", VF, a, b, VF, x / y, bf(q))
  OP("f<", VF, a, b, volatile int, x < y, q) OP("f>=", VF, a, b, volatile int, x >= y, q) OP("f==", VF, a, b, volatile int, x == y, q)
}
static void d1(u64 a) {
  OP("dsqrt", VD, a, a, VD, sqrt(x), bd(q)) OP("d2f", VD, a, a, VF, (float)x, bf(q)) OP("d2i", VD, a, a, volatile int, (int)x, (u32)q)
  OP("d2l", VD, a, a, volatile long, (long)x, q) OP("d2u", VD, a, a, volatile unsigned, (unsigned)x, q) OP("d2ul", VD, a, a, volatile u64, (u64)x, q)
  OP("d2b", VD, a, a, volatile _Bool, (_Bool)x, q) OP("d!", VD, a, a, volatile int, !x, q)
  OP("d2s", VD, a, a, volatile short, (short)x, (u32)q)
}
static void f1(u32 a) {
  OP("f2d", VF, a, a, VD, (double)x, bd(q)) OP("f2i", VF, a, a, volatile int, (int)x, (u32)q) OP("f2l", VF, a, a, volatile long, (long)x, q)
  if ((a & 0x7fffffff) < 0x6b000000 || (a & 0x7fffffff) >= 0x7f800000) /* past 2^87 a named limit */
  OP("f2ul", VF, a, a, volatile u64, (u64)x, q) OP("f!", VF, a, a, volatile int, !x, q)
}
static void i1(u64 a) {
  OP("i2d", volatile int, a, a, VD, (double)x, bd(q)) OP("i2f", volatile int, a, a, VF, (float)x, bf(q)) OP("u2f", volatile unsigned, a, a, VF, (float)x, bf(q))
  OP("l2d", volatile long, a, a, VD, (double)x, bd(q)) OP("l2f", volatile long, a, a, VF, (float)x, bf(q))
  OP("ul2d", volatile u64, a, a, VD, (double)x, bd(q)) OP("ul2f", volatile u64, a, a, VF, (float)x, bf(q))
}
/* a double and the bits under it as a long double, to each integer type */
static void l1(u64 a, u64 under) {
#define OL(nm, R, ex, bits) { double q0; long double x0; memcpy(&q0, &a, 8); x0 = q0; memcpy(&under0, &x0, 8); if (under0) { under0 |= under & 2047; memcpy(&x0, &under0, 8); } \
  volatile long double x = x0; R r; feclearexcept(FE_ALL_EXCEPT); r = ex; int fl = fetestexcept(FL); R q = r; put(nm, a, under, bits, fl); }
  u64 under0;
  if ((a & 0x7ff0000000000000ul) == 0x7ff0000000000000ul && (a << 12 || under)) return; /* no signaling long double (a named limit) */
  OL("ld2i", volatile int, (int)x, (u32)q) OL("ld2l", volatile long, (long)x, q) OL("ld2u", volatile unsigned, (unsigned)x, q)
  OL("ld2ul", volatile u64, (u64)x, q) OL("ld2s", volatile short, (short)x, (u32)q) OL("ld2b", volatile _Bool, (_Bool)x, q)
  OL("ld2d", VD, (double)x, bd(q)) OL("ld2f", VF, (float)x, bf(q))
}
static const u64 de[] = { 0, 1, 2, 3, 0x000ffffffffffffful, 0x0010000000000000ul, 0x0010000000000001ul, 0x0020000000000000ul, 0x001fffffffffffff,
  0x1ff0000000000000ul, 0x1ff0000000000001ul, 0x1fefffffffffffff, 0x2000000000000000ul, 0x3fe0000000000000ul, 0x3fefffffffffffff, 0x3ff0000000000000ul,
  0x3ff0000000000001ul, 0x3ff8000000000000ul, 0x4000000000000000ul, 0x4008000000000000ul, 0x41dfffffffc00000ul, 0x41e0000000000000ul, 0x41efffffffe00000ul, 0x41f0000000000000ul,
  0x43dffffffffffffful, 0x43e0000000000000ul, 0x43efffffffffffff, 0x43f0000000000000ul, 0x5fefffffffffffff, 0x7fdffffffffffffful, 0x7fe0000000000000ul, 0x7feffffffffffffful,
  0x7ff0000000000000ul, 0x7ff8000000000000ul, 0x7ff8000000000123ul, 0x7ff4000000000001ul, 0x3690000000000000ul, 0x380fffffe0000000ul, 0x380fffffffffffff, 0x3810000000000000ul, 0x47efffffefffffff, 0x47effffff0000000ul, 0x47efffffe0000000ul,
  0x43f8000000000001ul, 0x47e0000000000000ul, 0x47e0000000000001ul, 0x47f0000000000000ul };
static const u32 fe[] = { 0, 1, 2, 3, 0x007fffff, 0x00800000, 0x00800001, 0x01000000, 0x00ffffff, 0x1f800000, 0x1f800001, 0x20000000, 0x3f000000, 0x3f7fffff, 0x3f800000,
  0x3f800001, 0x3fc00000, 0x40000000, 0x40400000, 0x4effffff, 0x4f000000, 0x4f7fffff, 0x4f800000, 0x5effffff, 0x5f000000, 0x5f7fffff, 0x7e800000, 0x7f000000, 0x7f7fffff, 0x7f800000,
  0x7fc00000, 0x7fc00123, 0x7fa00001 };
static const u64 ie[] = { 0, 1, 16777216, 16777217, 16777219, 0x7fffffff, 0x80000000ul, 0xffffffff, 0x20000000000000, 0x20000000000001, 0x20000000000003, 0x7ffffffffffffffful,
  0x8000000000000000ul, 0x8000000000000001ul, 0x8000000000000400ul, 0x8000000000000401ul, 0xfffffffffffff800ul, 0xfffffffffffffc00ul, 0xfffffffffffffffful, 0xffffffffff000000ul, 0xfffffffffeffffff, 0x7fffffc000000000ul, 0x7fffff4000000000ul };
#define N(a) (int)(sizeof(a) / sizeof *(a))
/* a random double or float: any bits, one near an edge of the exponent, one whose fraction ends in zeros (exact results), a pair close together */
static u64 rd(u64 near) { u64 r = rnd(); switch (rnd() % 6) { case 0: return r; case 1: return (r & 0x800ffffffffffffful) | ((u64)(rnd() % 60) << 52);
  case 2: return (r & 0x800ffffffffffffful) | ((u64)(0x3ff - 540 + rnd() % 70) << 52); case 3: return (r & 0xfffffff000000000ul & 0xc7fffffffffffffful) | 0x3800000000000000ul;
  case 4: return near ^ (r & 0x80f000000000000ful); } return (r & 0x800ffffffffffffful) | ((u64)(0x3ff + rnd() % 80 - 10) << 52); }
static u32 rf(u32 near) { u32 r = rnd() >> 32; switch (rnd() % 6) { case 0: return r; case 1: return (r & 0x807fffff) | ((u32)(rnd() % 40) << 23);
  case 2: return (r & 0x807fffff) | ((u32)(127 - 75 + rnd() % 30) << 23); case 3: return (r & 0xc7fff000) | 0x38000000;
  case 4: return near ^ (r & 0x8f80000f); } return (r & 0x807fffff) | ((u32)(127 + rnd() % 70 - 10) << 23); }
static void random_(int n) { for (int i = 0; i < n; i++) { u64 a = rd(0x3ff0000000000000ul), b = rd(a); dd(a, b); d1(a); l1(a, b & 3 ? b >> 8 : 0); u32 c = rf(0x3f800000), d = rf(c); ff(c, d); f1(c); i1(rnd() >> (rnd() % 64)); } }
int main(int argc, char **argv) {
  quietly = 1;
  for (int i = 0; i < N(de); i++) for (int s = 0; s < 2; s++) { u64 a = de[i] | (u64)s << 63; d1(a); l1(a, 0); l1(a, 1); l1(a, 2047);
    for (int j = 0; j < N(de); j++) for (int t = 0; t < 2; t++) dd(a, de[j] | (u64)t << 63); }
  for (int i = 0; i < N(fe); i++) for (int s = 0; s < 2; s++) { u32 a = fe[i] | (u32)s << 31; f1(a);
    for (int j = 0; j < N(fe); j++) for (int t = 0; t < 2; t++) ff(a, fe[j] | (u32)t << 31); }
  for (int i = 0; i < N(ie); i++) i1(ie[i]);
  tallies("edges");
  random_(3000);
  tallies("random");
  if (argc > 1) {
    quietly = 0;
    for (int i = 0; i < N(de); i++) { for (int j = 0; j < N(de); j++) dd(de[i], de[j]); d1(de[i]); d1(de[i] | 1ul << 63);
      for (int s = 0; s < 2; s++) { l1(de[i] | (u64)s << 63, 0); l1(de[i] | (u64)s << 63, 1); l1(de[i] | (u64)s << 63, 2047); } }
    for (int i = 0; i < N(fe); i++) { for (int j = 0; j < N(fe); j++) ff(fe[i], fe[j]); f1(fe[i]); f1(fe[i] | 1u << 31); }
    for (int i = 0; i < N(ie); i++) i1(ie[i]);
    random_(atoi(argv[1]));
  }
  return 0;
}
