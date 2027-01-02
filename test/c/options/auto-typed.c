/* c2r-cures-0102: `auto` without a type is an int before C99, a double here since C23, and between them no declaration to gcc 15.2 but under -fpermissive or
   -Wno-implicit-int: an int in silence would be another number. Arbace's own. */
#include <stdio.h>

int main (void)
{
  auto price = 1.75;
  printf ("%d\n", (int) (price * 4));
  return 0;
}
