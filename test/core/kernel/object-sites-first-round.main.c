/* object-sites-first-round.c's harness. Arbace's own, EPL-1.0. */
#include <stdio.h>
int sum(const char *from, unsigned long n) { int all = 0; while (n--) all = all * 2 + from[n]; return all; }
int from_low(int), from_top(int);
int main(void) { for (int i = 0; i < 5; i++) printf("%d %d\n", from_low(i), from_top(i)); return 0; }
