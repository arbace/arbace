/* Our own writing. */
#include <stdio.h>
int day_ticket(int), cheapest(int), family(int, int), through_the_door(int), maybe(int);
static int rung;
int ring(int n) { rung = rung * 3 + n; return n + 1; }
int main(void) {
  for (int i = 0; i < 50; i += 7) printf("%d %d %d %d %d %d,", day_ticket(i), cheapest(i), family(i, i / 7), through_the_door(i), maybe(i / 7), rung);
  printf("\n");
  return 0;
}
