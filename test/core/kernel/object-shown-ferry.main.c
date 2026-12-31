/* object-shown-ferry.c's harness (core-kernel c2r-objects-judge): gcc and c2r refuse the fixture, so it says who calls and never runs. Arbace's own, EPL-1.0. */
extern int board(long, int), wait(long, int);
int row(long n) { return n; }
int main(void) { return board(4, 1) + wait(3, 0); }
