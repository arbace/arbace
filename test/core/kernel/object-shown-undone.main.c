/* object-shown-undone.c's harness (core-kernel c2r-objects-judge): gcc and c2r refuse the fixture, so it says who calls and never runs. Arbace's own, EPL-1.0. */
extern int grind(int), sweep(unsigned);
int mill(long n) { return (int)n; }
int main(void) { return grind(3) + sweep(4); }
