#include <stdio.h>
extern long average(const char *name);
int main(void) {
  printf("%ld\n", average("tea"));
  return 0;
}
