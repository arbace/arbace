/* Our own writing. */
#include <stdio.h>
typedef unsigned int ui; typedef unsigned long ul; typedef unsigned char uc; typedef unsigned short us;
#define EACH(N, A, B, R) int sum_##N(A, B, R *); int less_##N(A, B, R *); int product_##N(A, B, R *); int asked_##N(A, B);
#include "overflow.h"
#undef EACH
int twice(ul *, ul **); _Bool byte_off(volatile uc *, int); int dozen(ul, ul *), dozens(ul, ul *);
int main(void) {
  static const ul v[] = { 0, 1, 2, 3, 127, 128, 255, 256, 0x7fff, 0xffff, 0x10000, 0x7fffffff, 0x80000000, 0xffffffff, 0x100000000, 0x100000001, 0x5555555555555555, 0x7fffffffffffffff,
                          0x8000000000000000, 0x8000000000000001, 0xc000000000000000, 0xfffffffeffffffff, 0xffffffff00000001, 0xffffffff80000000, 0xffffffffffffff80, 0xfffffffffffffffe, 0xffffffffffffffff };
  enum { n = sizeof v / sizeof *v };
#define EACH(N, A, B, R) for (int i = 0; i < n; i++) for (int j = 0; j < n; j++) { R r[3] = { 9, 9, 9 }; \
    int a = sum_##N((A) v[i], (B) v[j], r), b = less_##N((A) v[i], (B) v[j], r + 1), c = product_##N((A) v[i], (B) v[j], r + 2); \
    printf(#N " %d %d: %d%d%d %d %lx %lx %lx\n", i, j, a, b, c, asked_##N((A) v[i], (B) v[j]), (ul) r[0], (ul) r[1], (ul) r[2]); }
#include "overflow.h"
  ul m = 0x5555555555555555, out[2] = { 0, 7 }, *at = out; int k = twice(&m, &at); volatile uc b; int o = byte_off(&b, 5); int q = b; int p = byte_off(&b, 6);
  printf("%d %lx %lx %lx %d %d %d %d %d\n", k, m, out[0], out[1], (int) (at - out), o, q, p, b);
  for (ul i = 0; i < 5; i++) { ul x = 7, y = 7; int d = dozen(0x1555555555555553 + i, &x), e = dozens(i, &y); printf("%d %lx %d %lx\n", d, x, e, y); }
  return 0;
}
