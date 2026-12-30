/* Our own writing: guards.c's other side. */
#include <stdio.h>
int market(int, int), lent(int, int), week(int, int), fined(int), wagers(int, int);
int main(void) {
  printf("%d %d %d\n", market(23, 1), market(3, 3), market(-2, 0));
  for (int coins = -1; coins < 20; coins += 5) printf("%d %d %d, ", lent(coins, 0), lent(coins, 1), lent(coins, 5));
  printf("\n%d %d %d\n", week(30, 6), week(9, 7), week(0, 3));
  for (int coins = 1; coins < 9; coins++) printf("%d ", fined(coins)); printf("%d %d %d\n", wagers(50, 4), wagers(9, 3), wagers(3, 2)); return 0; }
