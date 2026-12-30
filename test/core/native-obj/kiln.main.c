/* Our own writing: kiln.c's other side. */
#include <stdio.h>
int firing(int), shelf(int);
extern int (*const by_hand)(int, int);
int noted(int n) { static int times; return ++times * 3 + n; }
int main(void) { for (int n = 1; n < 5; n++) printf("%d %d %d\n", firing(n), shelf(n), by_hand(n, 6)); return 0; }
