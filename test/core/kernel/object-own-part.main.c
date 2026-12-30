/* object-own-part.c's hosted harness (core-kernel c2r-objects-judge). Arbace's own, EPL-1.0. */
#include <stdio.h>
void trace(int v) { printf("trace %d\n", v); fflush(stdout); }
int counted(int);
int main(void)
{
  printf("%d\n", counted(2));
  printf("%d\n", counted(3));
  return 0;
}
