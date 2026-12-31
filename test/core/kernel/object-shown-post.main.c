/* object-shown-post.c's harness (core-kernel c2r-objects-judge): gcc and c2r refuse the fixture, so it says who calls and never runs. Arbace's own, EPL-1.0. */
extern int ring(long), choose(long), round(long), knock(long);
int leave(long n) { return n; }
int main(void) { return ring(1) + choose(2) + round(3) + knock(7); }
