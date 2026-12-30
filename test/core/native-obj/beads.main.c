/* Our own writing. */
#include <stdio.h>
#include <stdlib.h>
typedef unsigned long u64; typedef unsigned u32;
int white(u32), white_l(u64), white_ll(unsigned long long), behind(u32), behind_l(u64), behind_ll(unsigned long long), first(int), first_l(long), narrow(u64); u32 turned(u32), turned_h(unsigned short); u64 turned_l(u64), places(u64);
int main(void) {
  u64 s = 0x9e3779b97f4a7c15;
  for (int i = 0; i < 64; i++) {
    u64 one = 1ul << i, x = (s = s * 6364136223846793005ul + 1442695040888963407ul) >> i; u32 w = (u32) one ? (u32) one : 1u << (i - 32); u64 y = x | one;
    printf("%d %d %d %d %d %d %d %d", white(w), white_l(one), white_ll(y), behind(w), behind_l(one), behind_ll(y), first((int) w), first_l((long) one));
    printf(" %x %lx %x %d %lu %d\n", turned((u32) x), turned_l(x), turned_h((unsigned short) x), narrow(y << 32 | w), places(x), white((u32) x | 1));
  }
  printf("%d %d\n", first(0), first_l(0));
  return 0;
}
