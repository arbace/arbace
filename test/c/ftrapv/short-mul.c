/* ftrapv-1224: unsigned short * unsigned short, promoted to int, past INT_MAX */
#include <stdio.h>
#include <limits.h>
static volatile unsigned short a = 65535, b = 65535;
int main(void) {
  printf("before\n"); fflush(stdout);
  int r = a * b; printf("%d\n", r);
  return 0;
}
