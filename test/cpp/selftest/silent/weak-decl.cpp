#include <stdio.h>
extern "C" void absent() __attribute__((weak));
extern int absent_v __attribute__((weak));
int main() {
  printf("%d %d\n", absent == nullptr, &absent_v == nullptr);
  if (absent) absent();
  return 0;
}
