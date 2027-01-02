/* Our own writing: the caller of hosted-turns.c. */
#include <stdio.h>
typedef unsigned long long u64; typedef unsigned u32;
u64 mixed(const u64 *, u32); long signs(long), skips(long), steps(long); int leaves(int), from(int), wraps(int), never(int), calls(int (*)(int), int); u32 of_tables(int), copied(const unsigned char *, int); void change(int, u32);
const u32 elsewhere[4] = {9, 8, 7, 6};
static int count; static int next(int x) { return x * 3 + count++; }
int main(void) {
  static const u64 p[8] = {0x0123456789abcdefull, ~0ull, 5, 1ull << 63, 99, 0xfedcba9876543210ull, 12, 13};
  printf("%llx %llx %ld %ld\n", mixed(p, 77), mixed(p, 0x89abcdefu), signs(3), signs(-1000));
  printf("%ld %ld %ld %d %d %d %d %d\n", skips(2), skips(5), steps(3), leaves(9), leaves(1), from(0), from(3), from(8));
  printf("%d %d %d %d\n", wraps(5), never(6), calls(next, 4), calls(next, -9));
  printf("%x %x\n", copied((const unsigned char *) p, 3), copied((const unsigned char *) p, 7));
  printf("%u ", of_tables(1)); change(1, 500); printf("%u ", of_tables(4)); printf("%u\n", of_tables(6));
}
