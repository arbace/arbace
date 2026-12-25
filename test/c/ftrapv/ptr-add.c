/* ftrapv-1224: pointer + and - (a control: no check) */
#include <stdio.h>
#include <limits.h>
static char buf[16]; static volatile long k = 5;
int main(void) {
  printf("before\n"); fflush(stdout);
  char *p = buf + k; char *q = p - k; printf("%d %d\n", (int) (p - buf), (int) (q - buf));
  return 0;
}
