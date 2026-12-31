/* object-shown-before.c's harness (core-kernel c2r-objects-judge): gcc and c2r refuse the fixture, so it says who calls and never runs. Arbace's own, EPL-1.0. */
extern int lift(unsigned), weigh(int), push(unsigned);
int carry(unsigned n) { return (int)n; }
int main(void) { return lift(2) + weigh(2) + push(9); }
