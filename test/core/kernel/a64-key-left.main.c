/* a64-key-left.c's harness, plain C; a64-key-left.out is gcc 15.2.0's. Arbace's own, EPL-1.0. */
#include <stdio.h>
struct gate { int bars, drops; };
extern struct gate upper, lower; extern struct gate *__start_keeper[], *__stop_keeper[];
int pass_convoy(int, int); int night_watch(int);
int main(void)
{
  int up = 0, low = 0;
  printf("a convoy %d, by an open gate ", pass_convoy(6, 11));
  upper.bars = 0; upper.drops = 2;
  printf("%d\n", pass_convoy(6, 11));
  printf("the watch %d, ", night_watch(3));
  lower.drops = 0;
  printf("and when it is dry %d\n", night_watch(3));
  for (struct gate **g = __start_keeper; g < __stop_keeper; g++) { up |= *g == &upper; low |= *g == &lower; }
  printf("in the book: upper %d, lower %d\n", up, low);
  return 0;
}
