/* ci-run verdict: exit 0. The bits of the NaN that double and float arithmetic make, as x86-64's SSE makes them (queue
   672: on an arm64 host ci gave the host's default NaN, positive, and its preference for a signaling operand). The rule is
   Intel's SDM vol. 1, §4.8.3.5 and Table 4-7, the SSE/AVX column: one source a NaN, the result is that NaN quieted (the
   quiet bit set, sign and payload kept); both NaNs, the first source operand quieted (two QNaNs, two SNaNs, an SNaN and
   a QNaN in either order); neither (an invalid operation), the default QNaN, sign set, payload zero. gcc -O0 computes
   x op y as movsd x, %xmm0; OPsd y, %xmm0, so the first source is x; sqrt and sqrtf are musl's sqrtsd and sqrtss (one
   source). cvtsd2ss narrows a quiet NaN keeping its sign and its payload's top 22 bits. Checks itself: each value against
   those bits, worked out by hand from the SDM (derived: gcc 15.2's run on x86-64 is to confirm it, bin/ci record-ref
   --corpus ci-run --only on the main host); a difference returns 1. Its output, derived the same way:
     z/z            fff8000000000000
     inf-inf        fff8000000000000
     z*inf          fff8000000000000
     sqrt(-1)       fff8000000000000
     sqrt(qn1)      fff8000000000123
     qn1+1          fff8000000000123
     1+qn1          fff8000000000123
     qn1+qn2        fff8000000000123
     qn2+qn1        7ff8000000000456
     qn2-qn1        7ff8000000000456
     qn1*qn2        fff8000000000123
     qn2/qn1        7ff8000000000456
     sn+1           7ff8000000000789
     qn1+sn         fff8000000000123
     sn+qn1         7ff8000000000789
     -qn2           fff8000000000456
     zf/zf          ffc00000
     inff-inff      ffc00000
     zf*inff        ffc00000
     sqrtf(-1)      ffc00000
     qf1+1          ffc00123
     qf1+qf2        ffc00123
     qf2+qf1        7fc00456
     sf+1           7fc00789
     qf1+sf         ffc00123
     (float)wide    ffd2d2d2
     (float)qn1     ffc00000
     (float)(z/z)   ffc00000 */
#include <stdio.h>
#include <string.h>
#include <math.h>

static int bad;

static unsigned long db(double v) { unsigned long u; memcpy(&u, &v, 8); return u; }
static unsigned fb(float v) { unsigned u; memcpy(&u, &v, 4); return u; }
static double bd(unsigned long u) { double v; memcpy(&v, &u, 8); return v; }
static float bf(unsigned u) { float v; memcpy(&v, &u, 4); return v; }

static void d(const char *what, double v, unsigned long want) {
  printf("%-14s %016lx\n", what, db(v));
  if (db(v) != want) bad = 1;
}

static void f(const char *what, float v, unsigned want) {
  printf("%-14s %08x\n", what, fb(v));
  if (fb(v) != want) bad = 1;
}

int main(void) {
  volatile double z = 0.0, inf = INFINITY, m1 = -1.0, one = 1.0;
  volatile double qn1 = bd(0xfff8000000000123ul), qn2 = bd(0x7ff8000000000456ul), sn = bd(0x7ff0000000000789ul);
  volatile double wide = bd(0xfffa5a5a5a5a5a5aul);
  volatile float zf = 0.0f, inff = INFINITY, m1f = -1.0f, onef = 1.0f;
  volatile float qf1 = bf(0xffc00123u), qf2 = bf(0x7fc00456u), sf = bf(0x7f800789u);
  /* the default NaN: invalid operations of non-NaN operands */
  d("z/z", z / z, 0xfff8000000000000ul);
  d("inf-inf", inf - inf, 0xfff8000000000000ul);
  d("z*inf", z * inf, 0xfff8000000000000ul);
  d("sqrt(-1)", sqrt(m1), 0xfff8000000000000ul);
  d("sqrt(qn1)", sqrt(qn1), 0xfff8000000000123ul);
  /* a NaN operand propagated: one NaN, then two in both orders */
  d("qn1+1", qn1 + one, 0xfff8000000000123ul);
  d("1+qn1", one + qn1, 0xfff8000000000123ul);
  d("qn1+qn2", qn1 + qn2, 0xfff8000000000123ul);
  d("qn2+qn1", qn2 + qn1, 0x7ff8000000000456ul);
  d("qn2-qn1", qn2 - qn1, 0x7ff8000000000456ul);
  d("qn1*qn2", qn1 * qn2, 0xfff8000000000123ul);
  d("qn2/qn1", qn2 / qn1, 0x7ff8000000000456ul);
  /* a signaling NaN quieted; with a quiet one, the first source still wins */
  d("sn+1", sn + one, 0x7ff8000000000789ul);
  d("qn1+sn", qn1 + sn, 0xfff8000000000123ul);
  d("sn+qn1", sn + qn1, 0x7ff8000000000789ul);
  d("-qn2", -qn2, 0xfff8000000000456ul);
  /* float's */
  f("zf/zf", zf / zf, 0xffc00000u);
  f("inff-inff", inff - inff, 0xffc00000u);
  f("zf*inff", zf * inff, 0xffc00000u);
  f("sqrtf(-1)", sqrtf(m1f), 0xffc00000u);
  f("qf1+1", qf1 + onef, 0xffc00123u);
  f("qf1+qf2", qf1 + qf2, 0xffc00123u);
  f("qf2+qf1", qf2 + qf1, 0x7fc00456u);
  f("sf+1", sf + onef, 0x7fc00789u);
  f("qf1+sf", qf1 + sf, 0xffc00123u);
  /* narrowed from double */
  f("(float)wide", (float)wide, 0xffd2d2d2u);
  f("(float)qn1", (float)qn1, 0xffc00000u);
  f("(float)(z/z)", (float)(z / z), 0xffc00000u);
  return bad;
}
