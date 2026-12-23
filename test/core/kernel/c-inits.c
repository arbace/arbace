// initializer lists as C23 6.7.11 fills them, for both raisers (doc/core/SPEC.md §15.7): an index that is a constant expression, a range given a list, members
// of a member without a name designated apart and followed by elements with no designator
#include <stdio.h>
enum { ONE = 1, FOUR = 1 << 2 };
struct p { int x, y; }; struct a { int h; struct { int b, c; }; union { int u; char v; }; int t; }; union w { struct { int m, n; }; long l; };
static int idx[] = {[ONE] = 5, [FOUR - 1 ... (1 << 2)] = 7, 8}; static struct p range[4] = {[1 ... 2] = {3, 4}, {5}};
static struct a apart = {.b = 1, .h = 2, .c = 3, .t = 9}, onward = {.c = 4, 5, 6}, over = {.u = 7, .v = 1}; static union w w = {.n = 8};
static int grid[3][2] = {[0 ... 1] = {1, 2}, [2][ONE] = 6};
static void show(const struct a *a) { printf("%d %d %d %d %d\n", a->h, a->b, a->c, a->u, a->t); }
int main(void) {
  int k = 2; struct a l = {.c = k, .h = k + 1, .b = 5}; struct p q[3] = {[0 ... 1] = {k, k * 2}};
  for (int i = 0; i < 6; i++) printf("%d ", idx[i]);
  for (int i = 0; i < 4; i++) printf("%d,%d ", range[i].x, range[i].y);
  for (int i = 0; i < 3; i++) printf("%d,%d %d,%d ", grid[i][0], grid[i][1], q[i].x, q[i].y);
  printf("%zu %d %d\n", sizeof idx / sizeof *idx, w.m, w.n);
  show(&apart); show(&onward); show(&over); show(&l); return 0;
}
