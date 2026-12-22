/* ci-run verdict: exit 0. A float, double or long double converted to each integer type as gcc 15.2's -O0 code does it on
   x86-64 (queue 814, review 805's P2; doc/c/SPEC.md §13.1's table): gcc/optabs.cc's expand_fix over i386.md's patterns
   picks, for each target, the narrowest signed conversion the source's unit has (SSE: cvttss2si and cvttsd2si, to 32 or 64
   bits; x87: fistp, to 16, 32 or 64 bits), the target's value its low bits; an unsigned 64-bit target takes the two-step
   sequence (x >= 2^63 ? the conversion of x - 2^63 xor 2^63 : the conversion of x; an unordered compare takes the second).
   A NaN, an infinity or a value whose truncation is out of the conversion's range gives its integer indefinite value
   -2^(w-1) (Intel's SDM, CVTTSD2SI and FIST/FISTP with the invalid exception masked). A row a source type and a target type:
   each of the values below converted at run time against the table's model (which converts in range only), then a few
   results worked out by hand. Checks itself: a difference prints BAD and returns 1. */
#include <stdio.h>
enum { F, D, L };                         /* the source: float, double (SSE), long double (x87) */
enum { I8, U8, I16, U16, I32, U32, I64, U64 };
static const char *sn[] = { "float", "double", "long double" };
static const char *tn[] = { "signed char", "unsigned char", "short", "unsigned short", "int", "unsigned", "long long",
                            "unsigned long long" };
/* the signed conversion's width, 0 the unsigned 64-bit sequence (doc/c/SPEC.md §13.1) */
static int width(int s, int t) {
  switch (t) {
  case U64: return 0;
  case I64: case U32: return 64;
  case I32: case U16: return 32;
  default: return s == L ? 16 : 32;       /* i16, i8, u8: x87 has fistp to 16 bits, SSE converts to 32 */
  }
}
/* the signed conversion of x to w bits: x truncated when it fits, else -2^(w-1) */
static long long cvt(long double x, int w) {
  long double lim = w == 16 ? 0x1p15L : w == 32 ? 0x1p31L : 0x1p63L;
  if (x > -lim - 1 && x < lim) return (long long)x;
  return w == 64 ? -0x7fffffffffffffffLL - 1 : -(1LL << (w - 1));
}
static unsigned long long model(int s, int t, long double x) {
  int w = width(s, t);
  if (w) return (unsigned long long)cvt(x, w);
  return x >= 0x1p63L ? (unsigned long long)cvt(x - 0x1p63L, 64) ^ 0x8000000000000000ULL : (unsigned long long)cvt(x, 64);
}
static unsigned long long low(int t, unsigned long long v) {
  switch (t) {
  case I8: return (unsigned long long)(long long)(signed char)v;
  case U8: return (unsigned char)v;
  case I16: return (unsigned long long)(long long)(short)v;
  case U16: return (unsigned short)v;
  case I32: return (unsigned long long)(long long)(int)v;
  case U32: return (unsigned)v;
  default: return v;
  }
}
static unsigned long long conv(int t, long double y, int s) {
  /* y holds a value of source type s exactly; the conversion is made from a volatile object of type s */
  volatile float f = (float)y; volatile double d = (double)y; volatile long double l = y;
#define C(T) (s == F ? (unsigned long long)(long long)(T)f : s == D ? (unsigned long long)(long long)(T)d : (unsigned long long)(long long)(T)l)
#define CU(T) (s == F ? (unsigned long long)(T)f : s == D ? (unsigned long long)(T)d : (unsigned long long)(T)l)
  switch (t) {
  case I8: return C(signed char);
  case U8: return CU(unsigned char);
  case I16: return C(short);
  case U16: return CU(unsigned short);
  case I32: return C(int);
  case U32: return CU(unsigned);
  case I64: return C(long long);
  default: return CU(unsigned long long);
  }
}
int main(void) {
  volatile long double z = 0.0L;
  long double nan = z / z, inf = 1.0L / z;
  long double vals[] = { nan, -nan, inf, -inf, 1e30L, -1e30L, 3e19L, 1e19L, -1e19L, 0x1p64L, 0x1p63L, -0x1p63L,
    -0x1p63L - 1, 0x1p63L - 1, 9223372036854774784.0L, 5e9L, -5e9L, 3e9L, -3e9L, 0x1p32L, 0x1p31L, -0x1p31L,
    -0x1p31L - 1, 2147483647.5L, -2147483648.5L, 70000.0L, -70000.0L, 40000.0L, -40000.0L, 32767.9L, -32768.9L,
    32768.0L, -32769.0L, 300.0L, 255.5L, 200.5L, -200.5L, 128.0L, -129.0L, -1.0L, -0.5L, 2.5L, 0.0L, -0.0L };
  int nv = sizeof vals / sizeof vals[0], bad = 0;
  for (int s = F; s <= L; s++)
    for (int t = I8; t <= U64; t++) {
      int rb = 0;
      for (int i = 0; i < nv; i++) {
        long double y = s == F ? (long double)(float)vals[i] : s == D ? (long double)(double)vals[i] : vals[i];
        unsigned long long got = conv(t, y, s), want = low(t, model(s, t, y));
        if (got != want) { rb++; printf("BAD %s to %s: %Lg gives %llx, the table %llx\n", sn[s], tn[t], y, got, want); }
      }
      printf("%s to %s: %d values, %s\n", sn[s], tn[t], nv, rb ? "BAD" : "ok");
      bad += rb;
    }
  /* by hand: x87's 16-bit fistp against SSE's 32-bit conversion; the review's long double cases */
  volatile long double l40k = 40000.0L, l200 = 200.5L, l3e9 = 3e9L, l5e9 = 5e9L, l1e19 = 1e19L, l3e19 = 3e19L, lm1 = -1.0L,
    lneg = -9223372036854775809.0L, lnear = 9223372036854774784.0L, lhuge = 1e4000L, l70k = 70000.0L, l300 = 300.0L;
  volatile double d40k = 40000.0;
  struct { const char *what; long long got, want; } hand[] = {
    { "(short)40000.0L", (short)l40k, -32768 }, { "(short)40000.0", (short)d40k, -25536 },
    { "(signed char)40000.0L", (signed char)l40k, 0 }, { "(signed char)40000.0", (signed char)d40k, 64 },
    { "(signed char)200.5L", (signed char)l200, -56 }, { "(unsigned char)300.0L", (unsigned char)l300, 44 },
    { "(unsigned short)70000.0L", (unsigned short)l70k, 4464 },
    { "(int)3e9L", (int)l3e9, -2147483647LL - 1 }, { "(unsigned)3e9L", (unsigned)l3e9, 3000000000LL },
    { "(unsigned)5e9L", (unsigned)l5e9, 705032704 },
    { "(long long)-9223372036854775809.0L", (long long)lneg, -0x7fffffffffffffffLL - 1 },
    { "(int)-9223372036854775809.0L", (int)lneg, -2147483647LL - 1 },
    { "(int)9223372036854774784.0L", (int)lnear, -2147483647LL - 1 },
    { "(long long)1e4000L", (long long)lhuge, -0x7fffffffffffffffLL - 1 },
    { "(unsigned long long)1e19L", (long long)(unsigned long long)l1e19, (long long)10000000000000000000ULL },
    { "(unsigned long long)3e19L", (long long)(unsigned long long)l3e19, 0 },
    { "(unsigned long long)-1.0L", (long long)(unsigned long long)lm1, -1 },
    { "(unsigned long long)NaN L", (long long)(unsigned long long)(z / z), -0x7fffffffffffffffLL - 1 } };
  for (unsigned i = 0; i < sizeof hand / sizeof hand[0]; i++) {
    int ok = hand[i].got == hand[i].want;
    printf("%s %lld%s\n", hand[i].what, hand[i].got, ok ? "" : " BAD");
    bad += !ok;
  }
  return bad ? 1 : 0;
}
