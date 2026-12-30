/* object-sites-span.c's harness (core-kernel c2r-objects-judge): the fixture is refused by gcc and by c2r, so it says who calls and never runs. Arbace's own, EPL-1.0. */
#include <stdio.h>
int ask(void) { return 3; }
volatile int gauge = 4;
int e3(void), e4(void), e6(void), e7(void), e8(void), e9(void), e10(void), e11(void), e13(void), e14(void), e15(void), e16(void);
int e17(int);
int main(void) { printf("%ld %ld %ld %ld %ld %ld %ld %ld %ld %ld %ld %ld %ld\n", (long)e3(), (long)e4(), (long)e6(), (long)e7(), (long)e8(), (long)e9(), (long)e10(), (long)e11(), (long)e13(), (long)e14(), (long)e15(), (long)e16(), (long)e17(3)); return 0; }
