/* Our own writing. */
#include <stdio.h>
typedef unsigned long ul; typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32;
int rounds_u8(u8, u8), rounds_u16(u16, u16), rounds_u32(u32, u32), rounds_ul(ul, ul), handed(u32 *, u32, u32), kind(int), none(int), past(int), winds(int); extern int late; ul turned(ul, u32, u16, u8);
int main(void) {
  printf("%d %d %d %d\n", rounds_u8(200, 9), rounds_u16(200, 9), rounds_u32(1000, 1u << 25), rounds_ul(5, 1ul << 60));
  printf("%lx %lx\n", turned(0x0102030405060708ul, 0, 0, 0), turned(0, 0x11223344, 0x5566, 0x77));
  u32 locker = 7; int r = handed(&locker, 7, 12); printf("%d %u ", r, locker); r = handed(&locker, 7, 20); printf("%d %u ", r, locker); r = handed(&locker, 12, 0); printf("%d %u %d\n", r, locker, late);
  printf("%d %d %d\n", kind(4), none(4), past(4));
  for (int k = 0; k < 95; k += 9) printf("%d ", winds(k)); printf("\n"); return 0;
}
