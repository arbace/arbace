// null, the middle of an array, a neighbour, a constant object: passed on through a parameter
#include <stdlib.h>
static int leaf_null(const int *p) { return p ? *p : 9; }
static int mid_null(const int *q) { return leaf_null(q); }
static int leaf_mid(const int *p, int i) { return p[i]; }
static int mid_mid(const int *q, int i) { return leaf_mid(q, i); }
static int leaf_sum(const int *p, int i) { return p[i - 1 + 0]; }
static int leaf_minus(const int *p, unsigned i) { return p[i - 1]; }
static int late(const int *p, int c) { if (c) exit(0); return *p; }
static int later(const int *p) { rand(); return *p; }
static int looped(const int *p, int n) { for (;;) { if (n) break; } return *p; }
static int always(const int *p) { return *p; }
static void poke(char *p) { p[0] = 'x'; }
static int peek2(const int *p, int c) { return c ? p[0] : 0; }
static int from2(const int *q, int c) { return peek2(q, c); }
static int slice1(const int *q) { return q[1] + peek2(q, 0); }
int main(void) { int a[4] = {1, 2, 3, 4}, x = 1; const char *s = 0; if (s) poke("ab");
  if (x == 2) { late(a + 4, 1); looped(a + 4, 0); }
  return mid_null(0) + mid_null(&x) + mid_mid(a + 2, -1) + leaf_sum(a + 1, 0) + leaf_minus(a + 1, 0u + 1) + late(a + 3, 0) + later(&a[1]) + looped(&a[3], 1)
    + always(&a[2]) + from2(a + 4, 0) + slice1(a) != 9 + 1 + 2 + 1 + 2 + 4 + 2 + 4 + 3 + 0 + 2; }
