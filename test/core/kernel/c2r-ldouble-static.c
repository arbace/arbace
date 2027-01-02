/* c2r-run: equal
   A static object's initializer that is a long double constant and whose object is of another type: a number in the text, for Rust calls no
   c2r_rt function there. Rounded once to double and float (a tie, a tie broken far down, past the largest, below the normal ones), cut toward
   zero to an integer; one the type or the bit-field doesn't hold, which C leaves undefined, the nearest end as gcc folds it. Our own writing. */
#include <stdio.h>
static const double root_of_five = 2.23606797749978969640917L, d[] = {0x1.00000000000008p0L, 0x1.00000000000018p0L, 0x1.0000000000000802p0L, -0x1.8p-1074L, 0x1p-1075L, 1e400L, -0.0L, 0x1.fffffffffffff8p1023L, -7};
static const float f[] = {0x1.000001p0L, 0x1.000003p0L, 0x1.0000010000000002p0L, 0x1.8p-149L, -1e39L, 0.1L, 0x1.fffffefffffp127L};
static const unsigned char c[] = {255.99L, 0.5L, 300.0L, -1.0L};
static const int i[] = {-2147483648.9L, 2147483647.5L, 3e9L};
static const unsigned long u = 0x1.fffffffffffffffep63L;
static const long l[] = {-0x1p63L, 0x1.fffffffffffffffcp62L};
static const __int128 w = -0x1.0000000000000002p100L;
static const _Bool b[] = {0x1p-16000L, 0.0L, -0.0L, 0.25L};
static const struct part { unsigned a : 4; signed s : 5; float x; _Bool y : 1; } p[2] = {{15.9L, -15.5L, 0.3L, 1e-9L}, {99.0L, -99.0L, 2, 0.0L}};

int main(void) {
  static const double inner[2] = {1.25992104989487316476L, 1.5L};
  static const short few[] = {-32768.5L, 99.99L};
  static const struct part q = {7.5L, 3.5L, 0.7L, 1.0L};
  printf("%a", root_of_five);
  for (int k = 0; k < 9; k++) printf(" %a", d[k]);
  printf("\n");
  for (int k = 0; k < 7; k++) printf(" %a", f[k]);
  printf("\n%d %d %d %d %d %d %d\n", c[0], c[1], c[2], c[3], i[0], i[1], i[2]);
  printf("%lu %ld %ld %lx %lx %d%d%d%d\n", u, l[0], l[1], (unsigned long)(w >> 64), (unsigned long)w, b[0], b[1], b[2], b[3]);
  for (int k = 0; k < 2; k++) printf("%d %d %a %d\n", p[k].a, p[k].s, p[k].x, p[k].y);
  printf("%a %a %d %d %d %d %a %d\n", inner[0], inner[1], few[0], few[1], q.a, q.s, q.x, q.y);
  return 0;
}
