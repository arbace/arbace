/* object-data.c's hosted harness (core-kernel c2r-objects-judge). Arbace's own, EPL-1.0. */
#include <stdio.h>
extern const unsigned char squares[6];
extern int start;
int main(void) {
  printf("%d %d %d\n", squares[3], squares[5], start);
  return 0;
}
