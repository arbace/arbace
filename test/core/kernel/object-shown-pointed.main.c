/* object-shown-pointed.c's harness (core-kernel c2r-objects-judge): gcc and c2r refuse the fixture, so it says who calls and never runs. Arbace's own, EPL-1.0. */
extern int porter(int (*)(int)), supper(int);
int swing(int n) { return n; }
static int other(int n) { return n + 1; }
int main(void) { return porter(other) + supper(2); }
