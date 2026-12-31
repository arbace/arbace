/* object-shown-told.c's harness (core-kernel c2r-objects-judge): gcc and c2r refuse the fixture, so it says who calls and never runs. Arbace's own, EPL-1.0. */
extern int dusk(int), dawn(int);
int hour_now(int d) { return d; }
int hour_by_rule(int d) { return d; }
int strike(int a, int b) { return a - b; }
int main(void) { return dusk(3) + dawn(4); }
