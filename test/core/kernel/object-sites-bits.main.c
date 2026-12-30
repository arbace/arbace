/* object-sites-bits.c's harness (core-kernel c2r-objects-judge): the fixture is refused by gcc and by c2r, so it says who calls and never runs. Arbace's own, EPL-1.0. */
#include <stdio.h>
int ask(void) { return 3; }
struct part { unsigned three : 3; int sign : 3; };
int b1(const struct part *), b2(const struct part *), b3(const struct part *), b4(const struct part *), b5(const struct part *), b6(const struct part *), b7(const struct part *), b8(const struct part *), b9(const struct part *), b10(const struct part *), b11(const struct part *), b12(const struct part *), b13(const struct part *), b14(const struct part *), b15(const struct part *), b16(const struct part *), b17(const struct part *), b18(const struct part *), b19(const struct part *);
int main(void) { struct part p = { 5, -2 }; printf("%ld %ld %ld %ld %ld %ld %ld %ld %ld %ld %ld %ld %ld %ld %ld %ld %ld %ld %ld\n", (long)b1(&p), (long)b2(&p), (long)b3(&p), (long)b4(&p), (long)b5(&p), (long)b6(&p), (long)b7(&p), (long)b8(&p), (long)b9(&p), (long)b10(&p), (long)b11(&p), (long)b12(&p), (long)b13(&p), (long)b14(&p), (long)b15(&p), (long)b16(&p), (long)b17(&p), (long)b18(&p), (long)b19(&p)); return 0; }
