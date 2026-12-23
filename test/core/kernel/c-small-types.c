/* c2r-run: equal
   Every place C promotes a value narrower than an int and the target language does not (core-diff-1223, SPEC §50): a line a place,
   on values where the narrow type's answer differs. Faults switch-narrow (cgo, c2r) and bits-type (both:
   a bit-field promoted as its type, not its width). */
#include <stdio.h>
typedef signed char sc; typedef unsigned char uc; typedef unsigned short us;
struct b { unsigned u : 5; signed s : 5; uc c : 3; };

static int sw(sc c) { switch (c) { case 255: return 1; case -1: return 2; case 1: return 3; } return 4; }
static int uw(uc c) { switch (c) { case -1: return 1; case 3: return 2; } return 3; }
static int rw(sc c) { switch (c) { case 100 ... 130: return 1; case 200: return 2; default: return 3; } }
static int hw(us c) { switch (c + 1) { case 65536: return 1; case 0: return 2; } return 3; }
static int bw(struct b x) { switch (x.u) { case 32: return 1; case -1: return 2; case 31: return 3; } return 4; }

static void shifts(uc a, sc b, short c, struct b x, int n) {
  printf("shift %d %d %d %d %d %d\n", a << n, b * 16 >> 1, c * 2, a << 8 >> 8, x.u << n, x.s >> 1);
  printf("shift by %d %d\n", 1 << ((uc)(a + 100) & 31), a >> (sc)n);
}
static void unary(uc a, sc b, us c, _Bool d, struct b x) {
  printf("unary %d %d %d %d %d %d\n", -a, ~a, -b, -c, ~c, ~d);
  printf("unary %d %d %d %d %d\n", -d, +a, -x.u, ~x.c, !a);
  printf("unary %d %d %d\n", ~a == 0, -b > 0, (~a >> 4) == 15);
}
static void arith(uc a, uc b, sc c, us d, struct b x) {
  printf("arith %d %d %d %u %d\n", a + b, a - b, a * b, d * 3u, c * c);
  printf("arith %d %d %d %d\n", (a + b) / 2, (a - b) / 2, c / -1, (a + b) >> 1);
  printf("arith %d %d %d\n", (uc)(a + b) / 2, x.u + x.u, x.c - 7);
}
static void compound(uc a, uc b, sc c, us d, short e, struct b x) {
  uc p = a, q = a, r = a, t = a; sc u = c, v = c, w = c; us y = d; short z = e;
  p += b; q = (q + b) / 2; r /= -1; t >>= 1; u /= -1; v >>= 1; w %= 200; y *= d; z -= 40000;
  printf("compound %d %d %d %d %d %d %d %d %d\n", p, q, r, t, u, v, w, y, z);
  uc i = 255, j = 0; sc k = 127, l = -128; i++; j--; k++; --l; x.u++; x.s -= 20; x.c += 5; b *= 1.5; c *= 2;
  printf("compound %d %d %d %d %d %d %d %d %d\n", i, j, k, l, x.u, x.s, x.c, b, c);
  printf("compound %d %d\n", (a += b) > 255, a++ + 1);
}
static void compare(uc a, sc b, us c, short d, struct b x, unsigned n) {
  printf("compare %d%d%d%d%d%d", a == b, a > b, c == d, c > d, (uc)b == a, b < n);
  printf(" %d%d%d%d\n", a == -1, c == 65535, x.u > -1, x.s < 0u + x.u);
}
static void select(uc a, sc b, us c, short d, int n) {
  printf("select %d %d %d %d\n", n ? a : b, n ? b : a, (n ? c : d) + 1, -(n ? a : a));
  printf("select %d %d\n", (n ? a : b) * 16, (n ? b : a) == 255);
}
static void fields(struct b *p, int n) {
  struct b x = *p, y = *p, z = *p;
  printf("fields %d%d%d%d%d", x.u > -1, p->u > n, x.u < n, x.c > n, (x.u - 32) < 0);
  printf(" %d %d %d %d", x.u / n / 2, x.u * n >> 1, -x.u / 2, (n ? x.u : n) > n);
  y.u /= n; z.u %= -4; x.u >>= 1; p->c *= n;
  printf(" %d %d %d %d\n", y.u, z.u, x.u, p->c);
}
static long wide(uc a, sc b, us c) { return (a << 23 > 0) + (long)(b * 65536) + ((unsigned long)b >> 60) + ~(long)c; }

int main(void) {
  struct b x = {31, -16, 7};
  printf("switch %d%d%d %d%d%d %d%d%d %d%d %d\n", sw(-1), sw(1), sw(5), uw(255), uw(3), uw(0), rw(-56), rw(100), rw(-126), hw(65535), hw(0), bw(x));
  shifts(200, -100, -30000, x, 4);
  unary(255, -128, 65535, 1, x); unary(0, 5, 0, 0, x);
  arith(200, 100, -128, 65535, x); arith(100, 200, 5, 1, x);
  compound(200, 100, -128, 255, -30000, x); compound(3, 7, 9, 700, 5, x);
  compare(255, -1, 65535, -1, x, 5); compare(1, 1, 1, 1, x, 5);
  select(200, -56, 65535, -1, 1); select(200, -56, 65535, -1, 0);
  fields(&x, -1);
  printf("wide %ld\n", wide(200, -3, 65535));
  return 0;
}
