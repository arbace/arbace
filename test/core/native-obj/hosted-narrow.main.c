#include <stdio.h>
typedef unsigned long long u64;
u64 both(u64, u64), sums(u64, u64), cut(u64, u64), downwards(u64, int);
int main(void) {
  u64 v[] = {0, 1, 0xffffffffull, 0x100000000ull, 0x123456789abcdef1ull, 0xfedcba9876543210ull, ~0ull};
  for (int i = 0; i < 7; i++) for (int j = 0; j < 7; j++) printf("%llx %llx %llx %llx\n", both(v[i], v[j]), sums(v[i], v[j]), cut(v[i], v[j]), downwards(v[i], j * 9));
}
