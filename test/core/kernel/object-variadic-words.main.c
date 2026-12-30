/* object-variadic-words.c's hosted harness (core-kernel c2r-objects-judge). Arbace's own, EPL-1.0. */
#include <stdio.h>
struct half { double d; };
int twice(int n, ...);
int main(void) { struct half h = { 20.5 }; printf("%d\n", twice(1, h)); return 0; }
