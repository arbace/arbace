/* The harness of object-sites-last.c. Arbace's own, EPL-1.0. */
#include <stdio.h>
int ask(int n) { static int turn; printf("ask %d\n", n); return ++turn % 5 == 4 ? -n : n / 2; }
int again(int), topped(int), handed_round(int), armed(int), later(int), twice(int);
int main(void) {
  printf("%d\n", again(11)); for (int jug = 0; jug < 99; jug += 14) printf("topped %d: %d\n", jug, topped(jug));
  for (int jug = 0; jug < 12; jug += 2) printf("round %d: %d\n", jug, handed_round(jug));
  printf("%d %d\n", armed(1), armed(20)); printf("%d\n", later(8)); printf("%d\n", twice(4));
  return 0;
}
