/* c2r-run: equal
   An integer constant converted to float is rounded once (core-diff-1223, SPEC §47): 2^60 + 2^36 + 1 through a double would be a
   tie, 2^60 and not 2^60 + 2^37. An assignment, an initializer, an operand, a comparison, a 128-bit constant; and a constant
   division whose divisor is a uint64 past a long's (cgo raised no program that held one). */
#include <stdio.h>
#define N 1152921573326323713
#define NU 1152921573326323713UL
static float g = N;
static float t[3] = {16777217, N, -N};
static const unsigned q = (9 & 15300932359125497819ul) / (~0x34l), r = 15300932359125497819ul % (~0x34ul) & 0xffffffff;

int main(void) {
  float f = N, h = (float)NU, w = (float)(((__int128)1 << 100) + ((__int128)1 << 76) + 1);
  long x = N;
  printf("%a %a %a %a %a\n", g, f, h, w, (float)x);
  printf("%a %a %a\n", t[0], t[1], t[2]);
  f = 1.0f;
  printf("%a %a %d %d\n", f * N, f + NU, N == 0x1.000002p+60f, N == 0x1p+60f);
  f += N;
  printf("%a %a\n", f, (double)N);
  printf("%u %u %llu %llu\n", q, r, 15300932359125497819ull / ~0x34ull, 18446744073709551615ull / 18446744073709551563ull);
  return 0;
}
