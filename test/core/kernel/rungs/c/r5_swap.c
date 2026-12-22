/* rungs-by-hand, shape 5: a swap of two pointers that may be equal.
   swap, second and swapped: test/core/kernel/pass2-sample.c:22, :23 and :42 (the passes' second sample), verbatim.
   pairs: the fixture's, the shape of CompCert-3.6 test/c/qsort.c:16 (`temp=base[i]; base[i]=base[hi]; base[hi]=temp;`,
   i == hi when the pivot is the largest; cited, not copied: CompCert's tests are under INRIA's non-commercial licence)
   written as calls of swap: every pair of one array's elements, the equal ones included. main: the fixture's. */
#include <stdio.h>

static void swap(int *a, int *b) { int t = *a; *a = *b; *b = t; }
static int second(int *p) { return p[1]; }
static int swapped(int n) { int a = n, b = n * 2 + 1; swap(&a, &b); int c[2]; c[0] = a; c[1] = b; return a * 1000 + second(c); }

/* the fixture's: base[i] and base[j] one object when i == j */
static void pairs(int *base, int n)
{
  for (int i = 0; i < n; i++)
    for (int j = n - 1; j >= i; j--)
      swap(&base[i], &base[j]);
}

int main(void)
{
  int v[7] = {5, 3, 9, 1, 0, 7, 2};
  int x = 4;
  printf("swapped %d\n", swapped(4));
  swap(&x, &x);                                 /* one object twice: C swaps it with itself */
  printf("self %d\n", x);
  pairs(v, 7);
  for (int i = 0; i < 7; i++) printf("%d%c", v[i], i == 6 ? '\n' : ' ');
  pairs(v + 2, 3);                              /* a window of the array */
  for (int i = 0; i < 7; i++) printf("%d%c", v[i], i == 6 ? '\n' : ' ');
  return 0;
}
