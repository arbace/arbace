/* A value enters an enumeration over bool as v != 0 while the program runs (enum-bool-1224; test/c/run/enum-bool.c has every other place). No object here has
   an initializer that converts one: there c2r holds its number beside the checker's (SPEC §15.39, rule 8), and the fault enum-byte, the value cut to its byte,
   would be refused before anything ran. Arbace's own, EPL-1.0. */
#include <stdio.h>
enum lamp : _Bool { OFF, ON };
struct room { enum lamp lamp; enum lamp hall : 1; unsigned chairs : 3; };
static int coins;
static enum lamp lit(int hours) { return hours; }
static int bill(enum lamp l) { return l + 1; }
int main(void) {
  coins = 256;
  enum lamp l = coins;
  printf("%d %d %d", l, lit(2), lit(coins));
  l = 0.5;
  printf(" %d", l + 1);
  struct room r = {coins, 6, 5};
  printf(" %d %d %d", r.lamp, r.hall, r.chairs);
  r.lamp = coins - 256;
  r.hall = coins;
  printf(" %d %d %d %d\n", r.lamp, r.hall, bill(coins), bill(0));
  return 0;
}
