/* object-sites-acts-arms.c's harness: V on both sides of the first condition. Arbace's own, EPL-1.0. */
#include <stdio.h>
int middle(int), either(int);
int main(void) { for (int v = 0; v < 4; v++) printf("%d %d\n", middle(v), either(v)); return 0; }
