/* object-shown-deep.c's harness (core-kernel c2r-objects-judge): gcc and c2r refuse the fixture, so it says who calls and never runs. Arbace's own, EPL-1.0. */
extern int send(long), weigh(long);
int stamp(int n) { return n; }
int main(void) { return send(30) + weigh(3); }
