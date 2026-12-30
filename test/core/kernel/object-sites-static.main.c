/* The harness of object-sites-static.c. Arbace's own, EPL-1.0. */
#include <stdio.h>
void hang(unsigned int);
long *lend(void);
unsigned int posts(unsigned int);
int above(long);
int main(void) {
  printf("%u %u\n", posts(3), posts(39)); hang(8); printf("%u %u %u\n", posts(1), posts(5), posts(99)); hang(38); printf("%u\n", posts(1)); hang(39); printf("%u\n", posts(1)); hang(70); printf("%u\n", posts(6));
  printf("%d\n", above(5)); *lend() = 7; printf("%d %d\n", above(5), above(8));
  return 0;
}
