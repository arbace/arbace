/* ftrapv-1224: signed int * */
#include <stdio.h>
#include <limits.h>
static volatile int a = 65536, b = 65536;
int main(void) {
  printf("before\n"); fflush(stdout);
  int r = a * b; printf("%d\n", r);
  return 0;
}
