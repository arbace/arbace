/* object-shown-callers.c's harness (core-kernel c2r-objects-judge): gcc and c2r refuse the fixture, so it says who calls and never runs. Arbace's own, EPL-1.0. */
extern int noon(unsigned long), sell(unsigned long);
int oven(unsigned long n) { return (int)n; }
int main(void) { return noon(3) + sell(5); }
