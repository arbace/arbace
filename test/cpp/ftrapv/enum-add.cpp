/* ftrapv-1224: an int + an enumerator + k past INT_MAX */
#include <stdio.h>
#include <limits.h>
enum { E = 1 }; static volatile int m = INT_MAX - 1, k = 1;
int main(void) {
  printf("before\n"); fflush(stdout);
  int r = m + E + k; printf("%d\n", r);
  return 0;
}
