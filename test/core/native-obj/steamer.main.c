#include <stdio.h>
int tide (int n) { return n & 1; }
int ring (int n) { return 3 * n + 1; }
int oars (int), fare (int, int), berth (int), ways (int), turns (int), again (int), away (int);
int main (void)
{
  for (int n = 0; n < 12; n++)
    printf ("%d %d %d %d %d %d %d %d\n", oars (n), fare (n, 0), fare (n, 5), berth (n), ways (n), turns (n), again (n), away (n));
  return 0;
}
