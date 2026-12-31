/* object-shown-inner.c's harness (core-kernel c2r-objects-judge): gcc and c2r refuse the fixture, so it says who calls and never runs. Arbace's own, EPL-1.0. */
extern int sing(int), solo(int);
int breathe(int n) { return n; }
int main(void) { return sing(4) + solo(1); }
