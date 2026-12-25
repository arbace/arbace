/* ftrapv-1224: signed long * */
#include <stdio.h>
#include <limits.h>
static volatile long a = 4294967296L, b = 4294967296L;
int main(void) {
  printf("before\n"); fflush(stdout);
  long r = a * b; printf("%ld\n", r);
  return 0;
}
