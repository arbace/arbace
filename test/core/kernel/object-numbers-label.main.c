/* object-numbers-label.c's harness (core-kernel c2r-objects-judge): the fixture is refused by gcc and by c2r, so it says who calls and never runs. Arbace's own, EPL-1.0. */
extern long carried(long, long);
int ask(int n) { return n; }
int main(void) { return (int) carried(1, 2) - 1; }
