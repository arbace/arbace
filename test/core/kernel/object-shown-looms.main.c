/* object-shown-looms.c's harness (core-kernel c2r-objects-judge): gcc and c2r refuse the fixture, so it says who calls and never runs. Arbace's own, EPL-1.0. */
struct loom { long weft, warp; };
extern int weave(struct loom *, struct loom *), mend(struct loom *);
int tread(int n) { return n; }
int main(void) { struct loom a = { 1, 12 }, b = { 3, 4 }; return weave(&a, &b) + mend(&a); }
