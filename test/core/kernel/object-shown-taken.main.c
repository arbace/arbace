/* object-shown-taken.c's harness (core-kernel c2r-objects-judge): gcc and c2r refuse the fixture, so it says who calls and never runs. Arbace's own, EPL-1.0. */
extern int (*keepers[2])(int), market(int), ferry(int);
int pay(int n) { return n; }
int main(void) { return market(8) + ferry(4) + keepers[0](2); }
