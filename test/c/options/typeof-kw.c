/* c-options-1224: typeof (x) y a declaration where typeof is a keyword (gcc 15.2: -std=c23 and every gnuNN), refused where it
   is none (-std=c90 to c17) */
#include <stdio.h>
int main(void) {
  int x = 2;
  typeof (x) y = x;
  printf("%d\n", y);
  return 0;
}
