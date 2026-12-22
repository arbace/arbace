/* ci-run verdict: exit 0. _Float16's signaling and quiet NaNs through ci's storage, conversions and arithmetic, and long
   double's subnormals through ldexpl, as gcc 15.2 -O0 makes them on x86-64 (queue 678: crt's F64ToF16 quieted every NaN,
   so __builtin_nansf16 ("") was 7f00, not 7d00, and a signaling _Float16 lost its signal through every store, argument and
   return; and the C front folded long double and _Float128 constant arithmetic in double, so musl's scalbnl, whose
   x *= 0x1p-16382L * 0x1p113L folded to x *= 0, gave 0 for every result in x87's subnormal range). The expected bits
   were derived by hand: _Float16's from IEEE binary16's layout, real.cc's encode_ieee_half (4780-4797: a NaN's fraction
   the payload's top bits, a signaling one's left zero given the bit below the quiet bit) and fold-const.cc's const_binop
   for the folded constants, libgcc's soft-fp for the run-time ones (op-common.h's _FP_EXTEND_CNAN and FP_TRUNC with
   _FP_KEEPNANFRACP: a NaN quieted, its payload kept at the top) with SSE's first operand (the SDM's Table 4-7); the x87
   rows from musl's scalbnl (src/math/scalbnl.c: the result rounded once, by its last multiply, to nearest, ties to even)
   and x87's 80-bit layout (the integer bit explicit, clear in a subnormal); the constants by rounding the exact value
   once. The pinned RISC-V gcc 16.2.0 folds each IEEE row's constant form (a static initializer, -std=gnu23 -O0
   -march=rv64gc -mabi=lp64d -S) to the same bits; the x87 rows are confirmed by gcc 15.2's run on x86-64 (bin/ci
   record-ref --corpus ci-run --only, the main host). Not tested: a signaling NaN converted to or from _Float16, at run
   time or folded, which gcc quiets (real.cc's real_convert 2849-2853, soft-fp's __truncdfhf2 and __extendhfdf2) and ci
   keeps signaling, as it does for float since queue 522. Checks itself against those bits; a difference returns 1.
   After-tag 451 (gcc 15.2's run on x86-64, main 2026-12-22T07:49Z, the queue's data/ciself/answers-amd64.txt): the row
   h 7d01 + h 7e02, two NaN operands, gives 7e02 at -O0 and 7f01 at -O2: which operand's NaN survives follows the order gcc gives
   the operands, and C leaves it open, so the row takes either operand's NaN quieted (7f01 or 7e02) and
   still refuses any other bits, the default NaN 7e00 among them. ci's 7f01 is the first operand's, as its output shows. Its
   output:
     nansf16("")                7d00
     nanf16("")                 7e00
     -nansf16("")               fd00
     s nansf16("")              7d00
     s -nansf16("")             fd00
     v nansf16("")              7d00
     mem 7c01                   7c01
     mem 7dff                   7dff
     mem fc01                   fc01
     mem 7e01                   7e01
     arg ret 7c01               7c01
     arg ret fd55               fd55
     (h)nan("")                 7e00
     (h)d 7ff8040000000000      7e01
     (h)d 7ff8000000000001      7e00
     (h)d fff8000000000000      fe00
     (h)d 7fffffffffffffff      7fff
     (h)f 7fc02000              7e01
     (h)f ffc00001              fe00
     (d)h 7e01                  7ff8040000000000
     (d)h fe01                  fff8040000000000
     (f)h 7e01                  7fc02000
     h 7d01 + 1                 7f01
     1 + h 7d01                 7f01
     h fd01 * 2                 ff01
     h 7e05 - 1                 7e05
     h 7d01 + h 7e02            7f01
     h 7d01 / h 7d02            7f01
     ldexpl(1,-16382)           00018000000000000000
     ldexpl(1-2^-63,-16382)     00007fffffffffffffff
     ldexpl(1,-16383)           00004000000000000000
     ldexpl(1,-16445)           00000000000000000001
     ldexpl(1.5,-16446)         00000000000000000001
     ldexpl(1,-16446)           00000000000000000000
     ldexpl(1,-20000)           00000000000000000000
     ldexpl(-1,-16382)          80018000000000000000
     ldexpl(-(1-2^-63),-16382)  80007fffffffffffffff
     ldexpl(-1,-16445)          80000000000000000001
     ldexpl(-1,-16446)          80000000000000000000
     ldexpl(2^-16445,16445)     3fff8000000000000000
     ldexpl(1,16383)            7ffe8000000000000000
     0x1p-16382L*0x1p113L       00728000000000000000
     s same                     00728000000000000000
     0x1p-16382L*0x1p-63L       00000000000000000001
     -0x1p-16382L*0x1p-64L      80000000000000000000
     1.0L/3.0L                  3ffdaaaaaaaaaaaaaaab
     0x1p1000L*0x1p1000L        47cf8000000000000000
     0x1p-16382*0x1p113 Q       00720000000000000000000000000000
     0x1p-16382*0x1p-100 Q      00000000000000000000000000001000
     1/3 Q                      3ffd5555555555555555555555555555 */
#include <math.h>
#include <stdio.h>
#include <string.h>

static int bad;

static void d(const char *what, double v, unsigned long want) {
  unsigned long u;
  memcpy(&u, &v, 8);
  printf("%-26s %016lx\n", what, u);
  if (u != want) bad = 1;
}

static void f(const char *what, float v, unsigned want) {
  unsigned u;
  memcpy(&u, &v, 4);
  printf("%-26s %08x\n", what, u);
  if (u != want) bad = 1;
}

static void h(const char *what, _Float16 v, unsigned want) {
  unsigned short u;
  memcpy(&u, &v, 2);
  printf("%-26s %04x\n", what, u);
  if (u != want) bad = 1;
}

/* either of two bits: a result whose NaN operand gcc's order chooses (after-tag 451) */
static void h2(const char *what, _Float16 v, unsigned want, unsigned alt) {
  unsigned short u;
  memcpy(&u, &v, 2);
  printf("%-26s %04x\n", what, u);
  if (u != want && u != alt) bad = 1;
}

/* long double: x87's sign and exponent (16 bits), then its 64-bit significand */
static void l(const char *what, long double v, unsigned se, unsigned long m) {
  unsigned char b[16];
  unsigned long vm;
  unsigned short vse;
  memset(b, 0, sizeof b);
  memcpy(b, &v, 10);
  memcpy(&vm, b, 8);
  memcpy(&vse, b + 8, 2);
  printf("%-26s %04x%016lx\n", what, vse, vm);
  if (vse != se || vm != m) bad = 1;
}

/* _Float128: its high and low 64 bits */
static void q(const char *what, _Float128 v, unsigned long hi, unsigned long lo) {
  unsigned long u[2];
  memcpy(u, &v, 16);
  printf("%-26s %016lx%016lx\n", what, u[1], u[0]);
  if (u[1] != hi || u[0] != lo) bad = 1;
}

/* a value of its bits */
static _Float16 hb(unsigned short u) {
  _Float16 x;
  memcpy(&x, &u, 2);
  return x;
}

static double db(unsigned long u) {
  double x;
  memcpy(&x, &u, 8);
  return x;
}

static float fb(unsigned u) {
  float x;
  memcpy(&x, &u, 4);
  return x;
}

/* through memory, and through an argument and a return */
static _Float16 cp(_Float16 x) {
  volatile _Float16 v = x;
  return v;
}

static _Float16 idh(_Float16 x) { return x; }

/* static storage: folded */
static _Float16 sh = __builtin_nansf16("");
static _Float16 shn = -__builtin_nansf16("");
static long double sl = 0x1p-16382L * 0x1p113L;

int main(void) {
  volatile _Float16 vh = __builtin_nansf16("");
  volatile long double one = 1.0L, z = 0.0L;
  volatile int e0 = 0;
  h("nansf16(\"\")", __builtin_nansf16(""), 0x7d00);
  h("nanf16(\"\")", __builtin_nanf16(""), 0x7e00);
  h("-nansf16(\"\")", -__builtin_nansf16(""), 0xfd00);
  h("s nansf16(\"\")", sh, 0x7d00);
  h("s -nansf16(\"\")", shn, 0xfd00);
  h("v nansf16(\"\")", vh, 0x7d00);
  h("mem 7c01", cp(hb(0x7c01)), 0x7c01);
  h("mem 7dff", cp(hb(0x7dff)), 0x7dff);
  h("mem fc01", cp(hb(0xfc01)), 0xfc01);
  h("mem 7e01", cp(hb(0x7e01)), 0x7e01);
  h("arg ret 7c01", idh(hb(0x7c01)), 0x7c01);
  h("arg ret fd55", idh(hb(0xfd55)), 0xfd55);
  h("(h)nan(\"\")", (_Float16)__builtin_nan(""), 0x7e00);
  h("(h)d 7ff8040000000000", (_Float16)db(0x7ff8040000000000ul), 0x7e01);
  h("(h)d 7ff8000000000001", (_Float16)db(0x7ff8000000000001ul), 0x7e00);
  h("(h)d fff8000000000000", (_Float16)db(0xfff8000000000000ul), 0xfe00);
  h("(h)d 7fffffffffffffff", (_Float16)db(0x7ffffffffffffffful), 0x7fff);
  h("(h)f 7fc02000", (_Float16)fb(0x7fc02000u), 0x7e01);
  h("(h)f ffc00001", (_Float16)fb(0xffc00001u), 0xfe00);
  d("(d)h 7e01", (double)hb(0x7e01), 0x7ff8040000000000ul);
  d("(d)h fe01", (double)hb(0xfe01), 0xfff8040000000000ul);
  f("(f)h 7e01", (float)hb(0x7e01), 0x7fc02000u);
  h("h 7d01 + 1", hb(0x7d01) + (_Float16)1, 0x7f01);
  h("1 + h 7d01", (_Float16)1 + hb(0x7d01), 0x7f01);
  h("h fd01 * 2", hb(0xfd01) * (_Float16)2, 0xff01);
  h("h 7e05 - 1", hb(0x7e05) - (_Float16)1, 0x7e05);
  h2("h 7d01 + h 7e02", hb(0x7d01) + hb(0x7e02), 0x7f01, 0x7e02);
  h("h 7d01 / h 7d02", hb(0x7d01) / hb(0x7d02), 0x7f01);
  l("ldexpl(1,-16382)", ldexpl(one, -16382 + e0), 0x0001, 0x8000000000000000ul);
  l("ldexpl(1-2^-63,-16382)", ldexpl(0x1.fffffffffffffffcp-1L + z, -16382 + e0), 0x0000, 0x7ffffffffffffffful);
  l("ldexpl(1,-16383)", ldexpl(one, -16383 + e0), 0x0000, 0x4000000000000000ul);
  l("ldexpl(1,-16445)", ldexpl(one, -16445 + e0), 0x0000, 0x0000000000000001ul);
  l("ldexpl(1.5,-16446)", ldexpl(1.5L + z, -16446 + e0), 0x0000, 0x0000000000000001ul);
  l("ldexpl(1,-16446)", ldexpl(one, -16446 + e0), 0x0000, 0x0000000000000000ul);
  l("ldexpl(1,-20000)", ldexpl(one, -20000 + e0), 0x0000, 0x0000000000000000ul);
  l("ldexpl(-1,-16382)", ldexpl(-one, -16382 + e0), 0x8001, 0x8000000000000000ul);
  l("ldexpl(-(1-2^-63),-16382)", ldexpl(-0x1.fffffffffffffffcp-1L - z, -16382 + e0), 0x8000, 0x7ffffffffffffffful);
  l("ldexpl(-1,-16445)", ldexpl(-one, -16445 + e0), 0x8000, 0x0000000000000001ul);
  l("ldexpl(-1,-16446)", ldexpl(-one, -16446 + e0), 0x8000, 0x0000000000000000ul);
  l("ldexpl(2^-16445,16445)", ldexpl(ldexpl(one, -16445 + e0), 16445 + e0), 0x3fff, 0x8000000000000000ul);
  l("ldexpl(1,16383)", ldexpl(one, 16383 + e0), 0x7ffe, 0x8000000000000000ul);
  l("0x1p-16382L*0x1p113L", 0x1p-16382L * 0x1p113L, 0x0072, 0x8000000000000000ul);
  l("s same", sl, 0x0072, 0x8000000000000000ul);
  l("0x1p-16382L*0x1p-63L", 0x1p-16382L * 0x1p-63L, 0x0000, 0x0000000000000001ul);
  l("-0x1p-16382L*0x1p-64L", -0x1p-16382L * 0x1p-64L, 0x8000, 0x0000000000000000ul);
  l("1.0L/3.0L", 1.0L / 3.0L, 0x3ffd, 0xaaaaaaaaaaaaaaabul);
  l("0x1p1000L*0x1p1000L", 0x1p1000L * 0x1p1000L, 0x47cf, 0x8000000000000000ul);
  q("0x1p-16382*0x1p113 Q", (_Float128)0x1p-16382L * (_Float128)0x1p113L, 0x0072000000000000ul, 0);
  q("0x1p-16382*0x1p-100 Q", (_Float128)0x1p-16382L * (_Float128)0x1p-100L, 0, 0x1000);
  q("1/3 Q", (_Float128)1 / (_Float128)3, 0x3ffd555555555555ul, 0x5555555555555555ul);
  return bad;
}
