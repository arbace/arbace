/* K2's c2r, the first rung (arbace.kernel.c2r): every shape the rung translates, each computed value printed, the run judged
   against ci's. Scalars at every width, C's promotions and wrapping, shifts by a variable, division and remainder, conversions,
   structured control (loops with break and continue, a switch with fallthrough and ranges, a switch of no fallthrough), local
   arrays, calls in ci's order (arguments right to left), a cast to void and a comma computed for their effects (CR4b's e9e47827a),
   division by a variable (c2r_rt's), the abs family (ci's builtins), a constant shifted by a variable (`1i32.wrapping_shl`), a
   do-while and a while of a constant false condition (a test of no form: one pass, and none), chains of three or more && and || (one
   operation, a region an operand after the first: bitfld-9, pr95731, pr97386-1). No static and no float to integer (rust-front's G2 and G4: test/core/kernel/c2r-statics.c). */
#include <stdio.h>
#include <stdlib.h>

static int trace(int x) { printf("trace %d\n", x); return x; }
static unsigned char uc(int x) { return x; }
static signed char sc(int x) { return x; }
static short sh(long x) { return (short) x; }
static unsigned long long mul64(unsigned long long a, unsigned long long b) { return a * b; }
static long long neg64(long long a) { return -a; }
static int shl(int x, int n) { return x << n; }
static unsigned shr(unsigned x, int n) { return x >> n; }
static int sar(int x, int n) { return x >> n; }
static int sdiv(int a, int b) { return a / b + a % b; }
static unsigned long udiv(unsigned long a, unsigned long b) { return a / b * 10 + a % b; }

static int classify(int x) {
  int r = 0;
  switch (x) {
  case 0: r += 1;
  case 1: r += 10; break;
  case 2 ... 4: r = 100;
  default: r += 1000;
  }
  return r;
}

static int plain(unsigned char c) {
  switch (c) { case 'a': return 1; case 'b': case 'c': return 2; default: return 3; }
}

static int lsh(int n) { return 1 << n; }

static int chain(int a, int b, int c, long long d) {
  return (a && b && c) * 1000 + (a && b && c && d < 0) * 100 + (a || b || c) * 10 + (!a || b < 0 || c < 0 || d < 0);
}

static double mix(float f, double d, int i) { return f * 2 + d / 4 + i; }

int main(void) {
  int a[5] = {1, 2, 3}, i, j, s = 0, x = 5, y;
  unsigned u = 4000000000u;
  long l = 0x7fffffffffffffffL;
  for (i = 0; i < 5; i++) {
    if (i == 1) continue;
    for (j = 0; ; j++) { if (j >= i) break; s += a[j] * i; }
  }
  i = 0;
  do { i += 3; if (i == 6) continue; s ^= i; } while (i < 12);
  while (x--) s += x << 2;
  printf("s %d i %d x %d\n", s, i, x);
  printf("u %u l %ld u+u %u l+1 %ld\n", u, l, u + u, l + 1);
  printf("uc %d sc %d sh %d\n", uc(300), sc(200), sh(70000));
  printf("mul64 %llu neg64 %lld\n", mul64(0xffffffffffffffffULL, 3), neg64(-9223372036854775807LL - 1));
  printf("shl %d shr %u sar %d\n", shl(1, 33), shr(0x80000000u, 31), sar(-16, 2));
  printf("div %d rem %d udiv %u\n", -7 / 2, -7 % 2, 7u / 2);
  printf("sdiv %d %d udiv %lu\n", sdiv(-7, 2), sdiv(9, -4), udiv(1000003, 7));
  printf("classify %d %d %d %d\n", classify(0), classify(1), classify(3), classify(9));
  printf("plain %d %d %d\n", plain('a'), plain('c'), plain('z'));
  printf("mix %f %f\n", mix(1.5f, 3.0, 2), mix(0.25f, 1.0, -1));
  printf("order %d %d\n", trace(1), trace(2));
  y = 0;
  do { y += 2; if (y > 100) continue; y += 1; } while (0);
  while (0) y = 100;
  printf("abs %d %ld %lld lsh %d %d dw %d\n", abs(-5), labs(-7L), llabs(-9LL), lsh(4), lsh(33), y);
  y = 0;
  (void)(y += 7);
  y++, printf("comma %d\n", y);
  x = (y > 3) ? y * 2 : -y;
  printf("cond %d not %d and %d or %d\n", x, !x, x && y, 0 || y);
  printf("chain %d %d %d %d %d\n", chain(1, 1, 1, -1), chain(1, 1, 0, -1), chain(0, 0, 1, 1), chain(0, 0, 0, 1), chain(1, 2, 3, 4));
  printf("chain fx %d %d\n", 1 && x && trace(3), 0 || !x || trace(4));
  return s == 0 ? 1 : 0;
}
