/* rungs-by-hand, shape 6: a matrix by rows. The fixture's own code (Arbace's), written to the shapes of gcc 9.1.0's
   gcc.c-torture/execute/pr38048-2.c:3 inv_J (a parameter int a[][2], two rows read, the caller's int mat[2][2]) and of the
   Benchmarks Game's mandelbrot-3.c:42 (row_bitmap = bitmap + (bytes_per_row * y), one row written per y); both cited, not
   copied. */
#include <stdio.h>
#include <stdlib.h>

/* the sum of the first two rows' cells */
static int two_rows(int a[][2])
{
  int s = 0;
  for (int r = 0; r < 2; r++)
    s += a[r][0] * 10 + a[r][1];
  return s;
}

static int local(void)
{
  int m[2][2] = {{1, 2}, {4, 8}};
  return two_rows(m);
}

static void rows(unsigned char *bitmap, int bytes_per_row, int n)
{
  for (int y = 0; y < n; y++) {
    unsigned char *row = bitmap + bytes_per_row * y;
    for (int x = 0; x < bytes_per_row * 8; x += 2)
      row[x >> 3] |= (unsigned char) (((x + y) % 3 == 0 ? 3 : 1) << 6 >> (x & 7));
  }
}

int main(void)
{
  if (local() != 60)
    abort();
  int big[3][2] = {{10, 20}, {30, 40}, {50, 60}};
  printf("local %d big %d tail %d\n", local(), two_rows(big), two_rows(big + 1));
  unsigned char bm[4 * 3] = {0};
  rows(bm, 3, 4);
  for (int i = 0; i < 12; i++)
    printf("%02x%c", bm[i], i % 3 == 2 ? '\n' : ' ');
  return 0;
}
