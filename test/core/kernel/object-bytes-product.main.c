/* object-bytes-product.c's harness: `measured` is asked for what fits alone, for beyond that the two compilers differ. Arbace's own, EPL-1.0. */
#include <stdio.h>
#include <string.h>
typedef unsigned long size;
struct cloth;
static long bench[40];
int rolls[5] = { 9, 8, 7, 6, 5 };
void *from_roll(int roll, size bytes) { printf("roll %d, %lu: ", roll, bytes); return bench; }
void *woven(size bytes) { printf("%lu: ", bytes); return bench; }
void turned_away(size bytes, size room) { printf("%lu beyond %lu, turned away\n", bytes, room); }
void thread(void *cloth, const void *yarn, size bytes) { memcpy(cloth, yarn, bytes); printf("%lu threaded\n", bytes); }
struct cloth *flag(const char *, size);
int plain(const char *, size), seamed(const char *, size), far_too_large(const char *, size), ordered(const char *, size, size), measured(const char *, size);
int main(void) {
  static const char yarn[300] = "red and blue and red again";
  for (size n = 56; n < 90; n += 4) printf("%d ", flag(yarn, n) != 0), printf("%d ", plain(yarn, n)), printf("%d\n", seamed(yarn, n));
  printf("%d\n", far_too_large(yarn, 0)); printf("%d\n", far_too_large(yarn, 1));
  printf("%d\n", ordered(yarn, 210, 72)); printf("%d\n", measured(yarn, 63));
  return 0;
}
