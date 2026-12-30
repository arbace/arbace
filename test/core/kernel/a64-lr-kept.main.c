/* a64-lr-kept.c's harness, plain C; a64-lr-kept.out is gcc 15.2.0's. Arbace's own, EPL-1.0. */
#include <stdio.h>
unsigned long fares(const unsigned long *, unsigned long), post(unsigned long); void tide(unsigned long *);
int main(void)
{
  unsigned long purse[5] = { 3, 1, 4, 1, 5 }, marks[14];
  for (int i = 0; i < 14; i++) marks[i] = 100 + i * i;
  printf("fares %lu %lu\n", fares(purse, 5), fares(purse, 0));
  for (int day = 0; day < 3; day++) tide(marks);
  for (int i = 0; i < 14; i++) printf("%lu%c", marks[i], i < 13 ? ' ' : '\n');
  printf("post %lu\n", post(12));
  return 0;
}
