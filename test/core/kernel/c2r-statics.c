/* K2's c2r: read-only statics (Rust statics, SPEC §15.3) and a float converted to an integer (c2r_rt's f2i_*), the shapes
   whose run waits on rust-front's G2 and G4 (§15.5): judged by the round trip and the front, classed c2r-judge-gap. */
#include <stdio.h>

static const int primes[6] = {2, 3, 5, 7, 11, 13};
static int scale = 3;
static double half = 0.5;
static unsigned char zeros[4];

static int to_int(double d) { return (int) d; }
static unsigned to_uint(float f) { return (unsigned) f; }

int main(void) {
  int s = 0, i;
  for (i = 0; i < 6; i++) s += primes[i] * scale + zeros[i & 3];
  printf("s %d half %f int %d uint %u\n", s, half, to_int(-2.75), to_uint(3e9f));
  return s == 0;
}
