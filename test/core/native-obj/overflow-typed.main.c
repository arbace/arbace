/* Our own writing. */
#include <stdio.h>
#define ALL(N, T, P, L, O) int plus_##N(long, int, T *); int minus_##N(long, signed char, T *); int times_##N(long, unsigned, T *); int down_##N(unsigned long, T *); \
  int turned_##N(int, long, int, O *); int blind_##N(int, long, int, void *); int thin_##N(int, long, int, short *);
#include "overflow-typed.h"
#undef ALL
int main(void) {
  static const long v[] = { 0, 1, -1, 5, 127, -128, 0x7fffffff, 0x80000000, 0xffffffff, 0x100000003, 0x7fffffffffffffff, -0x7fffffffffffffff - 1 };
  enum { n = sizeof v / sizeof *v };
#define ALL(N, T, P, L, O) for (int i = 0; i < n; i++) { for (int j = 0; j < n; j++) { T r[3] = { 9, 9, 9 }; \
    int a = plus_##N(v[i], (int) v[j], r), b = minus_##N(v[i], (signed char) v[j], r + 1), c = times_##N(v[i], (unsigned) v[j], r + 2); \
    printf(#N " %d %d: %d%d%d %llx %llx %llx\n", i, j, a, b, c, (long long) r[0], (long long) r[1], (long long) r[2]); \
    for (int op = 0; op < 3; op++) { T w[4] = { 9, 9, 9, 9 }; O o = 9; /* each object is the type's own that is stored, or its other sign's: only the pointer is another */ \
      int x = turned_##N(op, v[i], (int) v[j], &o), y = blind_##N(op, v[i], (int) v[j], w), z = thin_##N(op, v[i], (int) v[j], (short *) (w + 2)); \
      printf(#N " %d %d %d: %d%d%d %llx %llx %llx %llx %llx\n", i, j, op, x, y, z, (long long) o, (long long) w[0], (long long) w[1], (long long) w[2], (long long) w[3]); } } \
    T r = 9; int d = down_##N((unsigned long) v[i], &r); printf(#N " %d: %d %llx\n", i, d, (long long) r); }
#include "overflow-typed.h"
  return 0;
}
