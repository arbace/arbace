/* object-shown-still.c's harness (core-kernel c2r-objects-judge): gcc and c2r refuse the fixture, so it says who calls and never runs. Arbace's own, EPL-1.0. */
struct tower { int steps, lamps; };
extern int count(void), harbour(const struct tower *);
int shine(int n) { return n; }
int main(void) { struct tower t = { 1, 2 }; return count() + harbour(&t); }
