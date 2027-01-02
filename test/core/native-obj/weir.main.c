/* Our own writing. */
#include <stdio.h>
typedef unsigned long u64;
static u64 seen; void gauge(u64 x) { seen = seen * 31 + x; }
u64 season(const u64 *), year(const u64 *, const int *, int, u64 *), again(u64, u64, int); long level(long, long, int);
int main(void) {
  u64 w[24]; int open[24]; u64 r = 0x2b7c5a91e3d64f08;
  for (int k = 0; k < 30; k++) {
    for (int i = 0; i < 24; i++) { r ^= r << 13; r ^= r >> 7; r ^= r << 17; w[i] = r >> (k % 5 * 9); open[i] = (int) (r >> 50) % 4 - 1; }
    u64 high; u64 low = year(w, open, 24, &high);
    printf("%lx %lx %lx %lx %lx %lx", season(w), low, high, again(w[0], w[1], k % 6), (u64) level((long) w[2], (long) w[3], k & 1), (u64) level((long) w[4] % 1000, -(long) (w[5] % 77), k % 3)); printf(" %lx\n", seen); }
  return 0;
}
