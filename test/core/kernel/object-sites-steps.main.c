/* The harness of object-sites-steps.c: next counts 1 2 3 4 5 1 .., so some steps fix their number and some do not. Arbace's own, EPL-1.0. */
#include <stdio.h>
struct tray { int count, sum; };
static int turn;
int next(void) { return turn++ % 7 + 1; }
int first(int k);
int second(struct tray *t);
int main(void) {
  struct tray t = { 9, 100 };
  int a = first(5), b = first(-20), c = second(&t);
  printf("%d %d %d %d %d\n", a, b, c, t.count, turn);
  return 0;
}
