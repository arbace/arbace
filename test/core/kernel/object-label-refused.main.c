/* object-label-refused.c's second unit and hosted harness (core-kernel c2r-objects-judge). Arbace's own, EPL-1.0. */
#include <stdio.h>
int my_abs(int a) { return a < 0 ? -a : a; }
unsigned long my_strlen(const char *s) { unsigned long n = 0; while (s[n]) n++; return n + 100; }
int inner_called(int), abs_called(int);
unsigned long strlen_called(const char *);
int main(void) { printf("%d %d %lu\n", inner_called(1), abs_called(-3), strlen_called("four")); return 0; }
