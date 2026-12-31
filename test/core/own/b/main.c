#include <stdio.h>
extern double average(const char *name);
int main(void) {
  printf("%g\n", average("tea"));
  return 0;
}
