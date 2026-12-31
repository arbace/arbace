/* object-shown-counted.c's harness (core-kernel c2r-objects-judge): gcc and c2r refuse the fixture, so it says who calls and never runs. Arbace's own, EPL-1.0. */
extern int last(int), next(int);
int admit(int n) { return n; }
int main(void) { return last(1) + next(4); }
