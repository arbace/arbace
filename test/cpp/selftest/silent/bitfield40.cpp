#include <stdio.h>
struct B { unsigned long long w : 40; };
int main() {
  B b{}; b.w = 0xFFFFFFFFFFull;
  printf("%d %llu\n", (int)sizeof(b.w + 0), (unsigned long long)(b.w + 1));
  return 0;
}
