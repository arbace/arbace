/* object-static-arm.c's harness. Arbace's own, EPL-1.0. */
#include <stdio.h>
struct sign { const char *text; int *to; int n; };
const struct sign *first(void); int second(int); const char *third(void); int fourth(int); int fifth(int);
int main(void) { const struct sign *s = first(); printf("%s %d %d %d\n", s->text, *s->to, s->n, first()->n); printf("%d %d %s %d %d %d %d\n", second(0), second(1), third(), fourth(1), fourth(2), fifth(0), fifth(1)); return 0; }
