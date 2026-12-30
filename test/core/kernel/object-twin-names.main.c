#include <stdio.h>
struct thing { long a, b; };
struct thing first = { 1 }, other = { 2 }, none = { 100 }, table[4] = { { 1 }, { 2 }, { 3 }, { 50 } }, arr_first[1];
extern struct thing same __attribute__((alias("first"))), none_end __attribute__((alias("none"))), arr_end __attribute__((alias("arr_first")));
__asm__(".globl few, few_end\n.set few, table\n.set few_end, table + 48");
int one(void), two(void), numbers(void), inlined(void), member(void), arrays(void), which(struct thing *);
long sum_none(void), sum_few(void);
int main(void) {
  printf("%d %d %d %d %d %d\n", one(), two(), numbers(), inlined(), member(), arrays());
  printf("%ld %ld\n", sum_none(), sum_few());
  printf("%d %d %d\n", which(&first), which(&other), which(&none));
  return 0;
}
