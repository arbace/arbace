/* object-shown-turns.c's harness (core-kernel c2r-objects-judge): gcc and c2r refuse the fixture, so it says who calls and never runs. Arbace's own, EPL-1.0. */
extern int rounds(int), gate(int);
int climb(int n) { return n; }
int main(void) { return rounds(3) + gate(4); }
