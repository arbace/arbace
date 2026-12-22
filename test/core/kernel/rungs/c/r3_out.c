/* rungs-by-hand, shape 3: out-parameters. The fixture's own code (Arbace's), written to the shapes of CompCert-3.6
   test/c/bisect.c (cited, not copied): :34 dallocvector(n, &D), an out-parameter that receives an allocation; :181 dbisect's
   eps2 and z, written before they are read, and its x, passed as &S[-1] (:365) and indexed from 1; and of musl 1.2.6's
   src/math/frexp.c:4 (cited), whose *e is left unwritten on one path and read after a write on another. */
#include <stdio.h>
#include <stdlib.h>

/* v receives the allocation: written before any read */
static void alloc_vec(int n, double **v)
{
  *v = calloc(n, sizeof **v);
  if (*v == NULL)
    exit(2);
}

/* bound and count written before they are read; x[m1..m2] written, 1-based */
static void scan(const double *c, int n, int m1, int m2, double *bound, int *count, double x[])
{
  double lo = c[0], hi = c[0];
  for (int i = 1; i < n; i++) {
    if (c[i] < lo) lo = c[i];
    if (c[i] > hi) hi = c[i];
  }
  *bound = (hi - lo) / n;
  *count = 0;
  for (int k = m1; k <= m2; k++) {
    x[k] = c[k - 1] - *bound;
    while (x[k] < lo) {
      x[k] += *bound;
      *count = *count + 1;
    }
  }
}

/* e read before it is written (+=), and not written for a NaN: in and out */
static int halvings(double x, int *e)
{
  if (x != x)
    return -1;
  while (x >= 2.0) {
    x /= 2.0;
    *e += 1;
  }
  return 0;
}

int main(void)
{
  int n = 8, k, e, r;
  double bound, *c, *s;

  alloc_vec(n, &c);
  alloc_vec(n, &s);
  for (int i = 0; i < n; i++)
    c[i] = (i * 37 % 11) * 1.5 - 3.0;
  scan(c, n, 1, n, &bound, &k, &s[-1]);
  for (int i = 0; i < n; i++)
    printf("%d %.4f %.4f\n", i, c[i], s[i]);
  printf("bound %.4f count %d\n", bound, k);

  e = 0;
  r = halvings(10.0, &e);
  printf("halvings(10) %d e %d\n", r, e);
  e = 5;
  r = halvings(0.0 / 0.0, &e);
  printf("halvings(nan) %d e %d\n", r, e);
  r = halvings(1.0, &e);
  printf("halvings(1) %d e %d\n", r, e);
  free(c);
  free(s);
  return 0;
}
