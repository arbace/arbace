/* object-shown-promised.c's harness (core-kernel c2r-objects-judge): gcc and c2r refuse the fixture, so it says who calls and never runs. Arbace's own. */
extern int smoke(int), feed(int, int);
int hum(int n) { return n; }
int main(void) { return smoke(3) + feed(11, 4); }
