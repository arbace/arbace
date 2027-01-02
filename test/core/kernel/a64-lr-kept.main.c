/* a64-lr-kept.c's harness, plain C; a64-lr-kept.out is gcc 15.2.0's. Arbace's own. */
#include <stdio.h>
unsigned long low(const unsigned long *, unsigned long, unsigned long), over(unsigned long); void turned(unsigned long *);
int main(void)
{
  unsigned long stone[6] = { 9, 4, 7, 2, 8, 5 }, way[14];
  for (int i = 0; i < 14; i++) way[i] = 1000 - i * 37;
  printf("low %lu %lu %lu\n", low(stone, 6, 6), low(stone, 6, 1), low(stone, 0, 6));
  for (int turn = 0; turn < 3; turn++) { turned(way); way[turn] += 5; }
  for (int i = 0; i < 14; i++) printf("%lu%c", way[i], i < 13 ? ' ' : '\n');
  printf("over %lu\n", over(29));
  return 0;
}
