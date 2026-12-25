/* c-options-1224: typeof an identifier where it is no keyword (gcc 15.2: -std=c90 to c17), a keyword in C23 and every gnuNN */
#include <stdio.h>
int main(void) {
  int typeof = 1;
  printf("%d\n", typeof);
  return 0;
}
