/* Our own writing: measured.c's other side. */
#include <stdio.h>
int plank(int), rack(int), sheet(int), pattern(int), chips(int), notch(int);
#define SHOW(f) for (int n = 0; n < 4; n++) printf("%s(%d) = %d\n", #f, n, f(n));
int main(void) { SHOW(plank) SHOW(rack) SHOW(sheet) SHOW(pattern) SHOW(chips) SHOW(notch) return 0; }
