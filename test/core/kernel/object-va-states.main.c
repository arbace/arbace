/* object-va-states.c's harness. Arbace's own, EPL-1.0. */
#include <stdio.h>
#include <stdarg.h>
int tally(int, va_list), twice_over(int);
static int hand(int n, ...) { va_list ap; va_start(ap, n); int r = tally(n, ap); va_end(ap); return r; }
int main(void) { printf("%d %d %d %d\n", hand(3, 5, 0, 9), hand(-3, 5, 0, 9), hand(-2, 90, 40), twice_over(6)); return 0; }
