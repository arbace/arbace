#include <stdio.h>
static void done(int *p) { printf("cleanup %d\n", *p); }
int main() {
  { int v __attribute__((cleanup(done))) = 9; printf("in\n"); }
  printf("out\n");
  return 0;
}
