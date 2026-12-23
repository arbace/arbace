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
  int none = {}, k = 2; struct a l = {.c = k, .h = k + 1, .b = 5}; struct p q[3] = {[0 ... 1] = {k, k * 2}};
  for (int i = 0; i < 6; i++) printf("%d ", idx[i]);
  for (int i = 0; i < 4; i++) printf("%d,%d ", range[i].x, range[i].y);
  for (int i = 0; i < 3; i++) printf("%d,%d %d,%d ", grid[i][0], grid[i][1], q[i].x, q[i].y);
  printf("%zu %d %d\n", sizeof idx / sizeof *idx, w.m, w.n);
  /* on inside what a designator of two steps names; back over a struct, its braces left out; written over, so not evaluated */
  int on[2][3] = {[0][1] = k, 6, 7, 8}; struct p after[4] = {[0 ... 1].y = k, 2, 3}; struct { int h; struct p q; int t; } back = {.q = {4, k}, .h = 9, 7};
  union { struct { int b, c; }; long l; } gone = {.l = printf("no"), .b = k}, each[2] = {[0 ... 1].l = -1, [0 ... 1].b = 1};
  int unread = 3; struct { int h; struct { int b, c; }; int t; } over2 = {1, {unread, 3}, .b = 7, 8};
  for (int i = 0; i < 6; i++) printf("%d ", on[i / 3][i % 3]);
  for (int i = 0; i < 4; i++) printf("%d,%d ", after[i].x, after[i].y);
  printf("%d %d %d %d %d %d %d %d %d %d %d\n", back.h, back.q.x, back.q.y, back.t, gone.b, gone.c, each[0].c, each[1].c, over2.b, over2.c, none);
  show(&apart); show(&onward); show(&over); show(&l); return 0;
}
