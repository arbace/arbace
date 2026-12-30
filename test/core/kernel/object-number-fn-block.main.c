/* object-number-fn-block.c's harness. Arbace's own, EPL-1.0. */
#include <stdio.h>
int pedal(int, int), swell(int);
int main(void) { for (int i = 0; i < 3; i++) printf("%d %d\n", pedal(i, 6 + i), swell(i + 1)); return 0; }
