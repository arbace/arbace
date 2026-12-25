/* A variable length array's sizes are evaluated from the elements outwards, gcc 15.2's order (C leaves it open): an array, a pointer to
   one, a sizeof's type, a constant size between them, and in a loop whose goto takes the dispatch tier (c2r-vla-params-1225, a9cec's
   row: they were taken from the outermost). ci's own order: c-order-rest-b-1224.
   c2r-run: equal
   Arbace's own, EPL-1.0. */
#include <stdio.h>

static int g;
static int f (int k) { g = g * 10 + k; return k; }
static int took (void) { int r = g; g = 0; return r; }

static void jumps (int n) {
  int i = 0;
again:;
  int a[f (n)][f (n + 1)];
  a[n - 1][n] = i;
  printf ("%d %d %d\n", took (), (int) sizeof a, a[n - 1][n]);
  if (++i < 2) goto again;
}
int main (void) {
  int a[f (2)][f (3)];
  int (*p)[f (4)][f (5)] = 0;
  printf ("%d %d %d\n", took (), (int) sizeof a, (int) sizeof *p);
  int s = sizeof (int[f (2)][f (3)]);
  printf ("%d %d\n", took (), s);
  int b[f (2)][3][f (4)];
  b[1][2][3] = 7;
  printf ("%d %d %d\n", took (), (int) sizeof b[0], (*(b + 1))[2][3]);
  jumps (3);
  return 0;
}
