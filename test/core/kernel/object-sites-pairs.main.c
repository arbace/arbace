/* object-sites-pairs.c's harness (core-kernel c2r-objects-judge). Arbace's own, EPL-1.0. */
#include <stdio.h>
static int at;
int ask(void) { return at += 3; }
int u1(void), u2(void), u3(void);
int main(void) { printf("%d", u1()); printf(" %d", u2()); printf(" %d\n", u3()); return 0; }
