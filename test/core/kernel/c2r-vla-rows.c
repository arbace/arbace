/* Pointers to variable length arrays, and arrays of more than one variable length (c2r-vla-params-1225, SPEC §15.30; refused c2r-vla
   before): parameters `double a[n][m]`, `int (*t)[n + 1]`, their rows, steps, differences and sizes; each size as it was where the
   declaration stood. gcc 15.2's answers.
   c2r-run: equal
   Arbace's own, EPL-1.0. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct pt { short x; int y; };

static int at (int n, int m, const int a[static n][m], int i, int j) { return a[i][j]; }
static int later (int n, int m, int a[][m]) { int k = m - 1; m = 1; n = 0; return a[1][k] + a[1][m] + n; }
static int row (const int *r, int m) { int s = 0; for (int i = 0; i < m; i++) s = s * 10 + r[i]; return s; }
static long cube (int n, int m, int q[n][3][m]) { q[1][2][0] = 7; return (char *) &q[1][2][m - 1] - (char *) q + (long) sizeof q[0]; }
static int pairs (int n, int m, struct pt p[n][m][2]) { p[n - 1][m - 1][1] = (struct pt) { 5, 6 }; return p[n - 1][m - 1][1].y; }

/* steps, differences and dereferences of the pointer itself; its size is the declaration's, n changed since */
static void steps (int n) {
  int (*t)[n + 1] = malloc (4 * sizeof *t), (*u)[n + 1] = t;
  int w = n + 1;
  for (int i = 0; i < 4 * w; i++) t[i / w][i % w] = i;
  n = 100;
  u++;
  printf ("%d %d", (*u)[0], u[1][1]);
  u += 2;
  printf (" %d %d", u[-1][2], (int) (u - t));
  --u;
  printf (" %d %d %d", **u, *(*(t + 1) + 2), (*(u - 1))[1]);
  int (*v)[w] = &t[1];
  printf (" %d %d %d %d\n", v[0][0], v == t + 1, v > t, (int) (sizeof *v + sizeof t[0] + sizeof (*u)[0]));
  int i = 1;
  t[i++][2]++;
  t[i--][0] += 50;
  printf ("%d %d %d\n", i, row (t[1], 3), t[2][0]);
  free (t);
}

static int depth (int n) {
  int a[n][n + 1];
  for (int i = 0; i < n; i++) for (int j = 0; j <= n; j++) a[i][j] = i * j;
  int below = n > 1 ? depth (n - 1) : 0;
  return below + a[n - 1][n] + (int) sizeof a + (int) sizeof a[0];
}

/* a jump back before the declaration: another array, of other sizes */
static int back (int n) {
  int s = 0;
again:;
  int a[2][n], (*p)[n] = a;
  a[1][n - 1] = n;
  s = s * 10 + p[1][n - 1] + (int) (sizeof a / sizeof (int));
  if (--n > 1) goto again;
  return s;
}

static int apply (int (*f) (int n, int m, const int a[n][m], int, int), int n, int (*a)[n]) { return f (2, n, a, 1, n - 1); }

int main (void) {
  int n = 2, m = 3;
  int a[n][m], fixed[2][3] = { { 1, 2, 3 }, { 4, 5, 6 } };
  memcpy (a, fixed, sizeof a);
  memcpy (a[0], a[1], sizeof a[0]);
  a[0][1] = 9;
  printf ("%d %d %d\n", at (n, m, a, 0, 1), at (2, 3, fixed, 1, 2), later (n, m, a));
  printf ("%d %d %d\n", row (a[1], m), row (*a, m), row (&a[0][1], m - 1));
  int q[n][3][m];
  long c = cube (n, m, q);
  printf ("%ld %d\n", c, q[1][2][0]);
  struct pt p[n][m][2];
  int y = pairs (n, m, p);
  printf ("%d %d\n", y, p[1][2][1].x);
  steps (3);
  printf ("%d %d %d\n", depth (3), back (4), apply (at, m, a));
  printf ("%zu %zu %zu\n", sizeof (int[n][m]), sizeof (struct pt[m][2][n]), sizeof q);
  return 0;
}
