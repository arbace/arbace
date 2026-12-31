/* object-shown-warned.c's harness (core-kernel c2r-objects-judge): gcc and c2r refuse the fixture, so it says who calls and never runs. Arbace's own, EPL-1.0. */
struct shore { int waves; };
extern int noon(struct shore *, int), dawn(int);
int swim(int n) { return n; }
int main(void) { struct shore s = { 1 }; return noon(&s, 2) + dawn(4); }
