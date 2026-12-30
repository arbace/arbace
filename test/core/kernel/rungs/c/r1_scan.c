/* rungs-by-hand, shape 1: a scan over an array with a length. The task and the code are Arbace's own; the shape (three arrays
   walked to a length and read, the length passed beside them; two arrays written) is one the samples have, in CompCert-3.6's
   test/c/bisect.c:44 and :319. Its callers pass whole arrays and a prefix. */
#include <stdio.h>

/* on how many of the first n days a shop's shelf, what was sold and what was broken taken off, ends under the mark: all three read only */
static int short_days(int n, const double shelf[], const double sold[], const double broken[], double mark)
{
  int days = 0;
  for (int i = 0; i < n; i++)
    if (shelf[i] - sold[i] - broken[i] < mark)
      days++;
  return days;
}

/* made-up mornings and sales: both written */
static void fill(int n, double *shelf, double *sold)
{
  for (int i = 0; i < n; i++) {
    shelf[i] = 40 - i * 7 % 23;
    sold[i] = i % 4 * 2.5 + 3;
  }
}

int main(void)
{
  enum { DAYS = 12 };
  double shelf[DAYS], sold[DAYS], broken[DAYS];

  fill(DAYS, shelf, sold);
  for (int i = 0; i < DAYS; i++)
    broken[i] = sold[i] * 0.125;
  for (int mark = 5; mark <= 35; mark += 5)
    printf("under %d: %d days\n", mark, short_days(DAYS, shelf, sold, broken, mark));
  /* a prefix: the length is the caller's, smaller than the arrays */
  printf("the first 5 days: %d\n", short_days(5, shelf, sold, broken, 22.5));
  printf("the last: %.1f less %.1f\n", shelf[DAYS - 1], sold[DAYS - 1]);
  return 0;
}
