/* object-numbers-around.c's harness (core-kernel c2r-objects-judge). Arbace's own, EPL-1.0. */
#include <stdio.h>
struct jar { long pits; int plums; };
extern int serve(struct jar *, int);
int ask(int n) { return n * 3 + 1; }
int main(void) { for (int i = -1; i < 7; i++) { struct jar j = { i, i * 5 }; printf("%d\n", serve(&j, i)); } return 0; }
