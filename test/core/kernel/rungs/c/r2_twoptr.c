/* rungs-by-hand, shape 2: a two-pointer loop to an end pointer. The task and the code are Arbace's own; the shape (a pointer
   walked toward an end pointer of the same array, never past it, and returned; its caller compares the result with a place of the
   array) is one the samples have, in gcc 9.1.0's gcc.c-torture/execute/961125-1.c:2. */
#include <stdio.h>
#include <stdlib.h>

/* the end of a fraction's digits that are worth printing: past the digits that begin at p, then back over the zeros at their
   end, but `least` digits stay where there is room for them */
static char *worth(char *p, char *end, char zero, int least)
{
  char *keep = end - p >= least ? p + least : end;
  while (p < end && *p >= zero && *p <= zero + 9)
    p++;
  while (p > keep && p[-1] == zero)
    p--;
  return p;
}

int main(void)
{
  char sum[] = "7300";
  if (worth(sum, sum + 4, '0', 1) != sum + 2)
    abort();
  if (worth(sum, sum + 4, '0', 3) != sum + 3 || worth(sum, sum + 1, '0', 6) != sum + 1)
    abort();
  char line[] = "3.1400 m, 20.0000 kg, .5";
  for (int least = 0; least < 6; least += 2) {
    char *a = worth(line + 2, line + 8, '0', least), *b = worth(line + 13, line + 24, '0', least);
    printf("%d: %.*s and %.*s\n", least, (int) (a - line), line, (int) (b - (line + 10)), line + 10);
  }
  /* an empty window, and one that ends inside the digits */
  printf("%d %d\n", (int) (worth(line + 5, line + 5, '0', 0) - line), (int) (worth(line + 13, line + 16, '0', 1) - line));
  return 0;
}
