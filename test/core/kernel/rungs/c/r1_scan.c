/* rungs-by-hand, shape 1: a scan over an array with a length. The fixture's own code (Arbace's), written to the shape of
   CompCert-3.6 test/c/bisect.c:44 sturm (three arrays walked to a length n and read, the length passed beside them) and :319
   test_matrix (two arrays written), as bisect.c's dbisect (:297) and main (:357) call them; bisect.c is cited, not copied.
   Its callers pass whole arrays and a prefix. */
#include <stdio.h>

/* how many of the running quotients fall below zero over the first n entries: c, b and w read only */
static int below(int n, const double c[], const double b[], const double w[], double x)
{
  int k = 0;
  double q = 1.0;
  for (int i = 0; i < n; i++) {
    if (q != 0.0)
      q = (c[i] - x) - w[i] / q;
    else
      q = (c[i] - x) - b[i] * 4.0;
    if (q < 0)
      k++;
  }
  return k;
}

/* the diagonal and the off-diagonal of a test matrix: both written */
static void diag(int n, double *c, double *b)
{
  for (int i = 0; i < n; i++) {
    b[i] = i * 0.5;
    c[i] = (double) (i + 1) * (i + 2);
  }
}

int main(void)
{
  enum { N = 12 };
  double c[N], b[N], w[N];

  diag(N, c, b);
  for (int i = 0; i < N; i++)
    w[i] = b[i] * b[i];
  for (int j = 0; j <= 8; j++) {
    double x = j * 20.0 - 1.0;
    printf("below(%d) = %d\n", j, below(N, c, b, w, x));
  }
  /* a prefix: the length is the caller's, smaller than the arrays */
  printf("below prefix 5 = %d\n", below(5, c, b, w, 30.0));
  printf("c[%d] %.1f b[%d] %.1f\n", N - 1, c[N - 1], N - 1, b[N - 1]);
  return 0;
}
