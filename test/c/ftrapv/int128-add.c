/* ftrapv-1224: __int128 + past its maximum */
#include <stdio.h>
#include <limits.h>
static volatile __int128 a = (__int128) (((unsigned __int128) 1 << 127) - 1), b = 1;
int main(void) {
  printf("before\n"); fflush(stdout);
  __int128 r = a + b; printf("%d\n", (int) (r < 0));
  return 0;
}
