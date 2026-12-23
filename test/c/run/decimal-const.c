/* ci-run verdict: exit 0. A decimal constant expression is folded in its own format: ci folded each through a double, in silence
   (0.1DD + 0.2DD was not 0.3DD, 1E-383DD was 0, 1E6144DL no greater than 1E6143DL, (_Decimal128) 0.1DD had a double's digits). The
   comparisons, truth, conversions, arithmetic rounded once, quanta (IEEE 754's preferred exponents), a static object's bytes and
   an automatic one's. A binary value exact in the format has the quantum nearest 1 at run time. gcc 15.2.0, -O0 and -O2: 0. */
#include <string.h>
static int same(const void *p, unsigned long long lo, unsigned long long hi, size_t n) {
  unsigned long long q[2] = {0}; memcpy(q, p, n); return q[0] == lo && q[1] == hi;
}
#define B(T, LO, HI, ...) do { static T s = __VA_ARGS__; T a = __VA_ARGS__; n++; if (!same(&s, LO, HI, sizeof s) || !same(&a, LO, HI, sizeof a)) return n; } while (0)
#define Q(...) do { static int s = __VA_ARGS__; n++; if (!s || !(__VA_ARGS__)) return n; } while (0)
int main(void) {
  int n = 0;
  Q(1E-383DD > 0); Q(0.1DD + 0.2DD == 0.3DD); Q(1E6144DL > 1E6143DL); Q(9007199254740993.DD != 9007199254740992.DD);
  Q(1E-6143DL ? 1 : 0); Q(!!1E-383DD); Q((int) (9007199254740993.DD - 9007199254740992.DD) == 1); Q((int) -3.99DD == -3);
  Q(1.0DD == 1.00DD); Q(0.1DF == 0.1DL); Q((_Bool) 1E-383DD); Q(2 > 1.5DD); Q((int) (1E-383DD * 1E383DD) == 1);
  B(_Decimal64, 0x31a0000000000003, 0, 0.1DD + 0.2DD); B(_Decimal64, 0x318000000000014a, 0, 1.10DD + 2.2DD);
  B(_Decimal64, 0x2fcbd7a625405555, 0, 1.DD / 3.DD); B(_Decimal64, 0x31a000000000001e, 0, 6.0DD / 2.DD);
  B(_Decimal64, 0x3160 * 0x1000000000000 + 0x7d, 0, 1.DD / 8.DD); B(_Decimal64, 0xb1c0000000000000, 0, -1.DD * 0.DD);
  B(_Decimal64, 0x31e38d7ea4c68000, 0, 9999999999999999.DD + 1.DD); B(_Decimal64, 0, 0, 1E-398DD / 2.DD);
  B(_Decimal64, 2, 0, 3E-398DD / 2.DD); B(_Decimal64, 0x5fe38d7ea4c68000, 0, 1E384DD);
  B(_Decimal32, 0x2f32dcd5, 0, 1.DF / 3.DF); B(_Decimal32, 0x3292d688, 0, 1234567.8DD); B(_Decimal32, 0x32000001, 0, 0.1DL);
  B(_Decimal128, 1, 0x303e000000000000, 0.1DD); B(_Decimal128, 0x67d9da2155555555, 0x2ffca45894e48295, 1.DL / 3.DL);
  B(_Decimal128, 0x14, 0x303c000000000000, 0.1DF + 0.10DL); B(_Decimal64, 0x31c0000000000005, 0, 5);
  B(double, 0x3fb999999999999a, 0, 0.1DD); B(double, 0x7ff0000000000000, 0, 1E400DL); B(double, 0x4340000000000000, 0, 9007199254740993.DL);
  { constexpr _Decimal64 c = 0.1DD; constexpr _Decimal64 d = c + 0.2DD; static _Decimal64 s = c * 3; Q(d == 0.3DD); n++; if (s != 0.3DD) return n; }
  { volatile double h = 100.0, t = 0.5, u = 0.1, z = 0.0; volatile float f = 1.5f; volatile long double l = 100.0L; _Decimal64 a = h, b = t, c = f, d = l, e = u, g = z; _Decimal128 k = h;
    n++; if (!same(&a, 0x31c0000000000064, 0, 8) || !same(&b, 0x31a0000000000005, 0, 8) || !same(&c, 0x31a000000000000f, 0, 8) || !same(&d, 0x31c0000000000064, 0, 8)) return n;
    n++; if (!same(&e, 0x2fc38d7ea4c68000, 0, 8) || !same(&g, 0x31c0000000000000, 0, 8) || !same(&k, 0x64, 0x3040000000000000, 16)) return n; }
  return 0;
}
