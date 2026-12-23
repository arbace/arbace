// cgo's reference rungs (doc/core/SPEC.md §15.7.2): an outer index's effect kept once when the decay it indexes is consumed by
// another index, the place given to a Go pointer or a Go slice (the switch on) or to crt (off): nx() called once for
// &m[nx()][1], i stepped once by m[i++][0]-- (c2r-left's HIGH, the same form).
#include <stdio.h>

static int calls;
static int nx(void) { return calls++ % 2; }
static int get(const int *p) { return *p; }
static void dec(int *p) { --*p; }
static long sum(const int *a, int n) { long s = 0; for (int k = 0; k < n; k++) s += a[k]; return s; }

int main(void) {
  int m[2][3] = { { 1, 2, 3 }, { 4, 5, 6 } }, a[5] = { 1, 2, 3, 4, 5 };
  int i = 0, j = 0;
  m[i++][0]--;
  m[j++][2] += 10;
  int g = get(&m[nx()][1]);
  dec(&m[nx()][1]);
  long s = sum(&a[nx() + 1], 2);
  printf("%d %d %d %d %d %d i %d j %d g %d s %ld calls %d\n", m[0][0], m[0][1], m[0][2], m[1][0], m[1][1], m[1][2], i, j, g, s, calls);
  return 0;
}
