/* Our own writing: hide.c's other side. */
#include <stdio.h>
int theirs = 100, open_one = 7; int help(int a) { return a * 10; }
struct point { int x, y; }; int inside(struct point *), plain(int);
int main(void) { struct point p = { 3, 5 }; printf("%d %d\n", inside(&p), plain(2)); return 0; }
