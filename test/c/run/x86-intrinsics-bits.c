/* What x86-intrinsics.c leaves out of its hashes (c-mm-1224, abf5's reading): _mm_round_pd's exception flags (inexact but with 8, invalid
   for a signalling NaN alone) and the quiet NaN it makes, in every mode and under each rounding mode; and which operand min and max
   give, bit for bit: the second, of a NaN on either side or two zeros, a scalar's upper lanes the first's. The hashes are gcc 15.2's
   own headers' (2026-12-24). Checks itself. */
#include <fenv.h>
#include <immintrin.h>
#include <stdio.h>
#include <string.h>
typedef unsigned long long u64;
static u64 h; static int bad;
static void eat(const void *p, int n) { const unsigned char *b = p; for (int i = 0; i < n; i++) h = (h ^ b[i]) * 1099511628211ull; }
static void is(const char *n, u64 want) { if (h != want) { printf("%s 0x%llxull\n", n, h); bad++; } h = 14695981039346656037ull; }
static const u64 D[] = {0, 1ull << 63, 0x3fe0000000000000, 0xbfe0000000000000, 0x3ff0000000000000, 0x4004000000000000, 0xc004000000000000, 0x400c000000000000,
  0xc00c000000000000, 0x3fdfffffffffffff, 0xbfe0000000000001, 0x4330000000000001, 0x432fffffffffffff, 0xc32fffffffffffff, 1, 0x8000000000000001, 0x7fe1ccf385ebc8a0,
  0x7ff0000000000000, 0xfff0000000000000, 0x7ff8000000000005, 0xfff8000000000006, 0x7ff4000000000001, 0xfff0000000000007};
static const unsigned S[] = {0, 1u << 31, 0x3f800000, 0xbf800000, 0x7f800000, 0xff800000, 0x7fc00005, 0xffc00006, 0x7fa00001, 0xff800007};
#define ND (int)(sizeof D / 8)
#define NS (int)(sizeof S / 4)
static __m128d pd(int i, int j) { u64 w[2] = {D[i % ND], D[j % ND]}; __m128d v; memcpy(&v, w, 16); return v; }
static __m128 ps(int i) { unsigned w[4] = {S[i % NS], S[(i + 1) % NS], S[(i + 3) % NS], S[(i + 7) % NS]}; __m128 v; memcpy(&v, w, 16); return v; }
#define ROUND(N) for (int m = 0; m < 4; m++) { fesetround(modes[m]); for (int i = 0; i < ND; i++) { __m128d a = pd(i, 4); \
  feclearexcept(FE_ALL_EXCEPT); __m128d v = _mm_round_pd(a, N); int e = fetestexcept(FE_INEXACT | FE_INVALID | FE_OVERFLOW | FE_UNDERFLOW | FE_DIVBYZERO); eat(&v, 16); eat(&e, 4); } } fesetround(FE_TONEAREST);
#define PD(F) for (int i = 0; i < ND; i++) for (int j = 0; j < ND; j++) { __m128d v = F(pd(i, j + 1), pd(j, i + 2)); eat(&v, 16); }
#define PS(F) for (int i = 0; i < NS; i++) for (int j = 0; j < NS; j++) { __m128 v = F(ps(i), ps(j)); eat(&v, 16); }
int main(void) {
  static const int modes[] = {FE_TONEAREST, FE_DOWNWARD, FE_UPWARD, FE_TOWARDZERO};
  h = 14695981039346656037ull;
  ROUND(0) is("round 0", 0x7107de19e63f3f3dull); ROUND(1) is("round 1", 0xc43bb5bfec9acc35ull);
  ROUND(2) is("round 2", 0x549a8e07e3650a45ull); ROUND(3) is("round 3", 0x23d914718f5f34edull);
  ROUND(4) is("round 4", 0x641c65a3fcb0f87cull);
  ROUND(8) is("round 8", 0xac8a676410df963dull); ROUND(9) is("round 9", 0x58819e2388515935ull);
  ROUND(10) is("round 10", 0x3539df5b03966e85ull); ROUND(11) is("round 11", 0x6765f05c781e7aedull);
  ROUND(12) is("round 12", 0x6256e410fe85e9bcull);
  PD(_mm_min_pd) is("min_pd", 0x63ea716f0428f4d1ull); PD(_mm_max_pd) is("max_pd", 0xdedc87ffa98a1b49ull);
  PD(_mm_min_sd) is("min_sd", 0x7509ecd83d22ae59ull); PD(_mm_max_sd) is("max_sd", 0x1a9db4645f4e2cc9ull);
  PS(_mm_min_ps) is("min_ps", 0x8d7084e1110f2e95ull); PS(_mm_max_ps) is("max_ps", 0x663ddad16e236f3dull);
  printf("%d wrong\n", bad);
  return bad != 0;
}
