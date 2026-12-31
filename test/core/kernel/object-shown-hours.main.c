/* object-shown-hours.c's harness (core-kernel c2r-objects-judge): gcc and c2r refuse the fixture, so it says who calls and never runs. Arbace's own, EPL-1.0. */
extern int strike(int), chime(unsigned);
int bell(int n) { return n; }
int main(void) { return strike(3) + chime(4); }
