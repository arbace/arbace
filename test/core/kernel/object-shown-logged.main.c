/* object-shown-logged.c's harness (core-kernel c2r-objects-judge): gcc and c2r refuse the fixture, so it says who calls and never runs. Arbace's own, EPL-1.0. */
struct log { int souls, crossings; };
extern int cross(struct log *, int), moor(struct log *, int);
int row(int n) { return n; }
int main(void) { struct log l = { 1, 2 }; return cross(&l, 3) + moor(&l, 4); }
