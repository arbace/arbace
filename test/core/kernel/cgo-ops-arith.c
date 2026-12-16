/* CR4b's operation coverage, values (doc/core/SPEC.md §11.3, §14; queue task 669), a program of bin/core-kernel cgo-sample: its
   run must equal ci's. Each function is meant for the plain tier and prints every value it computes, so a wrong translation of
   an operation changes the output: num.arith at every operator and type (int, unsigned, long, unsigned long, float, double),
   division and remainder by every sign, shifts by constants and by variables, num.unary, num.cmp at every type (NaN and
   pointers included), num.conv between every pair of scalar types (bool, the eight integer widths, float, double) and between
   pointers and integers, mixed-width promotions, and wrap: unsigned wrap, and signed wrap where the structured dialect defines
   it (num.arith wraps, CRS9 (b), CR4b-Q2; a conversion to a narrower signed type is modular, gcc's and ci's). Floats print as
   %a; no float converts to an integer it does not fit. */
#include <stdio.h>

/* every operator at one integer type T (printf format F); shifts of the non-negative part only */
#define ARITH(NAME, T, F, M)                                                                                               \
  static T NAME(T a, T b) {                                                                                                \
    T m = a & M;                                                                                                           \
    printf(#NAME " " F " " F ": + " F " - " F " * " F " / " F " %% " F "\n", a, b, a + b, a - b, a * b, a / b, a % b);   \
    printf(#NAME " bits: & " F " | " F " ^ " F " <<3 " F " >>3 " F "\n", a & b, a | b, a ^ b, m << 3, a >> 3);            \
    printf(#NAME " var shifts: " F " " F " " F "\n", m << (b & 7), a >> (b & 7), m << ((b & 3) + 4));                      \
    return a * 3 + b / 2 - (a ^ b);                                                                                         \
  }

ARITH(ar_int, int, "%d", 0xffff)
ARITH(ar_uint, unsigned, "%u", 0xffffu)
ARITH(ar_long, long, "%ld", 0xffffffffffL)
ARITH(ar_ulong, unsigned long, "%lu", 0xffffffffffUL)

#define FARITH(NAME, T)                                                                                                     \
  static T NAME(T a, T b) {                                                                                                \
    T r = a * b + a / b - (a - b);                                                                                         \
    printf(#NAME " %a %a: + %a - %a * %a / %a r %a\n", (double)a, (double)b, (double)(a + b), (double)(a - b),            \
           (double)(a * b), (double)(a / b), (double)r);                                                                   \
    return r;                                                                                                              \
  }

FARITH(ar_float, float)
FARITH(ar_double, double)

static void unary(int i, unsigned u, long l, unsigned long ul, float f, double d) {
  printf("unary int %d %d %d\n", -i, +i, ~i);
  printf("unary uint %u %u %u\n", -u, +u, ~u);
  printf("unary long %ld %ld %ld\n", -l, +l, ~l);
  printf("unary ulong %lu %lu %lu\n", -ul, +ul, ~ul);
  printf("unary float %a %a double %a %a\n", (double)-f, (double)+f, -d, +d);
  printf("not %d %d %d %d %d %d\n", !i, !u, !l, !ul, !f, !d);
}

#define CMP(NAME, T)                                                                                                        \
  static int NAME(T a, T b) {                                                                                              \
    printf(#NAME " == %d != %d < %d <= %d > %d >= %d\n", a == b, a != b, a < b, a <= b, a > b, a >= b);                    \
    return (a < b) + 2 * (a == b);                                                                                         \
  }

CMP(cmp_int, int)
CMP(cmp_uint, unsigned)
CMP(cmp_long, long)
CMP(cmp_ulong, unsigned long)
CMP(cmp_float, float)
CMP(cmp_double, double)
CMP(cmp_ptr, const char *)

/* every conversion from an integer type T to every scalar type */
#define CONV(NAME, T)                                                                                                       \
  static void NAME(T x) {                                                                                                  \
    printf(#NAME " %d %d %d %d %d %u %ld %lu", (signed char)x, (unsigned char)x, (short)x, (unsigned short)x, (int)x,      \
           (unsigned)x, (long)x, (unsigned long)x);                                                                        \
    printf(" %a %a %d\n", (double)(float)x, (double)x, (_Bool)x);                                                          \
  }

CONV(conv_bool, _Bool)
CONV(conv_schar, signed char)
CONV(conv_uchar, unsigned char)
CONV(conv_short, short)
CONV(conv_ushort, unsigned short)
CONV(conv_int, int)
CONV(conv_uint, unsigned)
CONV(conv_long, long)
CONV(conv_ulong, unsigned long)

/* a float in range of every target: positive below 128 */
static void conv_float(float x) {
  printf("conv_float %d %d %d %d %d %u %ld %lu %a %d\n", (signed char)x, (unsigned char)x, (short)x, (unsigned short)x, (int)x,
         (unsigned)x, (long)x, (unsigned long)x, (double)x, (_Bool)x);
}

static void conv_double(double x) {
  printf("conv_double %d %d %d %d %d %u %ld %lu %a %d\n", (signed char)x, (unsigned char)x, (short)x, (unsigned short)x,
         (int)x, (unsigned)x, (long)x, (unsigned long)x, (double)(float)x, (_Bool)x);
}

/* negative floats to the signed types, truncation toward zero */
static long conv_negative(double d, float f) {
  signed char c = d; short s = f; int i = d; long l = f;
  printf("conv_negative %d %d %d %ld %d %ld\n", c, s, i, l, (int)f, (long)d);
  return c + s + i + l;
}

static char table[16];
static long ltable[4];

static void conv_ptr(int k) {
  char *p = table + k;
  long a = (long)p, b = (long)table;
  unsigned long ua = (unsigned long)p;
  char *q = (char *)(a + 2);
  long *lp = (long *)(ua - (unsigned long)k);
  _Bool nz = p, z = (char *)0;
  (void)k;
  (void)(a + 1);
  printf("conv_ptr %ld %lu %ld %d %d %d %d\n", a - b, ua - (unsigned long)b, (long)(q - table), (int)((char *)lp - table), nz, z,
         !p);
  printf("cmp_ptr %d\n", cmp_ptr(p, table + 3));
  printf("ltable %d\n", (int)((char *)(ltable + 2) - (char *)ltable));
}

/* promotions of mixed widths and signs: the usual arithmetic conversions */
static long mixed(signed char c, unsigned char uc, short s, unsigned short us, int i, unsigned u, long l, unsigned long ul) {
  printf("mixed %d %d %d %u %u %ld %lu %ld\n", c + uc, s * us, c - us, u + c, i + u, l + u, ul + c, l * c);
  printf("mixed cmp %d %d %d %d %d\n", c < uc, i < u, l < u, c < ul, s == us);
  printf("mixed shift %d %u %ld %lu\n", uc << 4, us << 20, (long)s << 40, ul >> c);
  printf("mixed float %a %a %a\n", c * 0.5, (float)u / 4.0f, l + 0.25);
  return c + uc + s + us + i + u + l + (long)ul;
}

/* the edges of wrap */
static void wrap(int imax, unsigned umax, long lmax, unsigned long ulmax) {
  unsigned u = umax + 1u;
  unsigned long ul = ulmax + 1;
  int i = imax + 1;   /* the dialect's wrap (CR4b-Q2) */
  long l = lmax + 1;
  signed char c = (signed char)(imax & 0xff);
  unsigned char uc = (unsigned char)(imax + 0);
  short s = (short)umax;
  unsigned short us = (unsigned short)(umax - 70000u);
  printf("wrap %u %lu %d %ld %d %d %d %d\n", u, ul, i, l, c, uc, s, us);
  printf("wrap mul %d %u %ld %lu\n", imax * 3, umax * umax, lmax * 5, ulmax * 7);
  printf("wrap div %d %d %ld %ld\n", (imax + 1) / 7, (imax + 1) % 7, (lmax + 1) / 3, (lmax + 1) % -5);
}

enum color { RED = 2, GREEN = -1, BLUE = 300 };

/* machine today: an enumerator in an expression is raised as a place.ref of no entry (cstruct), which the raiser refuses */
static int enums(enum color c) {
  int k = c * 2 + BLUE;
  printf("enum %d %d %u %d\n", c, k, (unsigned)GREEN, (int)sizeof(enum color));
  return k;
}

int main(void) {
  static const int as[] = { 7, -7, 7, -7, 1000000, -1 };
  static const int bs[] = { 2, 2, -2, -2, 3, 5 };
  long acc = 0;
  for (int i = 0; i < 6; i++) {
    acc += ar_int(as[i], bs[i]);
    acc += ar_uint((unsigned)as[i], (unsigned)bs[i]);
    acc += ar_long((long)as[i] * 100000, bs[i]);
    acc += (long)ar_ulong((unsigned long)as[i], (unsigned long)bs[i]);
  }
  printf("acc %ld\n", acc);
  printf("float r %a %a\n", (double)ar_float(1.5f, 0.1f), (double)ar_float(-3.0f, 7.0f));
  printf("double r %a %a\n", ar_double(1.5, 0.1), ar_double(1e300, 1e-10));
  unary(5, 5u, -9L, 9UL, 2.5f, -0.0);
  unary(-2147483647 - 1, 0u, 0L, 0UL, 0.0f, 1e-310);
  cmp_int(-1, 1); cmp_int(3, 3);
  cmp_uint((unsigned)-1, 1u);
  cmp_long(-5L, 4L); cmp_ulong((unsigned long)-5L, 4UL);
  cmp_float(1.5f, 1.25f); cmp_double(2.0, 2.0);
  double zero = 0.0;
  double nan = zero / zero;
  cmp_double(nan, nan); cmp_double(nan, 1.0); cmp_float((float)nan, 1.0f);
  conv_bool(1); conv_bool(0);
  conv_schar(-128); conv_schar(100);
  conv_uchar(200); conv_short(-30000); conv_ushort(65000);
  conv_int(-1); conv_int(0x12345678); conv_uint(0xfedcba98u);
  conv_long(0x123456789abcdef0L); conv_long(-2);
  conv_ulong(0xfedcba9876543210UL); conv_ulong(1UL << 63);
  conv_float(100.75f); conv_float(0.1f);
  conv_double(127.999); conv_double(0.1);
  printf("neg %ld\n", conv_negative(-3.75, -100.5f));
  conv_ptr(5);
  printf("mixed r %ld\n", mixed(-3, 250, -2, 65535, -7, 3u, -8L, 2UL));
  wrap(2147483647, 4294967295u, 9223372036854775807L, 18446744073709551615UL);
  printf("enums %d %d\n", enums((enum color)2), enums((enum color)-1));
  printf("sizes %d %d %d %d\n", (int)sizeof(long), (int)sizeof acc, (int)_Alignof(double), (int)sizeof(table));
  return 0;
}
