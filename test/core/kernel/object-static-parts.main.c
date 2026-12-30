/* object-static-parts.c's harness. Arbace's own, EPL-1.0. */
#include <stdio.h>
struct berth { char mark; short depth[3]; };
struct harbour { int number; int tides[6]; struct berth berths[2]; union { int fee; char stamp[8]; }; };
struct rule { const char *name; void *at; int *tide; long far; };
struct harbour abroad = { .fee = 99, .berths = { { 'c', { 8 } } } }; int buoys[4] = { 31, 32, 33, 34 };
extern struct harbour harbour, *same; extern struct rule rules[4]; extern int *row, *quayed; extern char *stamp; extern unsigned long offset, held; extern long apart; extern int before, there, first, both;
int chart_at(int);
int main(void) {
  for (int i = 0; i < 4; i++) printf("%s %d %ld\n", rules[i].name, *rules[i].tide, rules[i].far);
  printf("%d %ld %c %ld\n", *(short *)rules[0].at, (long)rules[1].at, ((struct berth *)rules[2].at)->mark, (long)rules[3].at);
  printf("%d %d %s %ld %d %d %d %d %d\n", same == 0, *row, stamp, offset, *(int *)held, before, there, first, both);
  *rules[0].tide = 5; ++*row;
  printf("%ld %d %d %d\n", apart, harbour.tides[0], chart_at(12), *quayed);
  return 0;
}
