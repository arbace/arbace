/* object-shown-place.c's harness (core-kernel c2r-objects-judge): gcc and c2r refuse the fixture, so it says who calls and never runs. Arbace's own, EPL-1.0. */
struct gauge { int rain, mark; };
extern int morning(const struct gauge *), evening(const struct gauge *, int);
int pour(int n) { return n; }
int main(void) { struct gauge g = { 1, 2 }; return morning(&g) + evening(&g, 3); }
