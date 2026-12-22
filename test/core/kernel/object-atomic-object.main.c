#include <stdio.h>
struct S { int k; _Atomic long m; };
int next(void); int bump(void); long member(struct S *, long);
int main(void) { struct S s = { 1, 0 }; int a = next(), b = bump(); printf("%d %d %ld\n", a, b, member(&s, 40)); return 0; }
