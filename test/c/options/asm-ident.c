/* c-options-1224: asm an identifier where it is no keyword (gcc 15.2: -std=c90 to c23), a keyword in every gnuNN */
#include <stdio.h>
int main(void) {
  int asm = 1;
  printf("%d\n", asm);
  return 0;
}
