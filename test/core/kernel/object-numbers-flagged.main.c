/* object-numbers-flagged.c's harness (core-kernel c2r-objects-judge): the fixture is refused by gcc and by c2r, so it says who calls and never runs. Arbace's own, EPL-1.0. */
extern int packed(unsigned);
int ask(int n) { return n; }
int main(void) { return packed(20) - 4; }
