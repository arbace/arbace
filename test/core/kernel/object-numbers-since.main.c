/* object-numbers-since.c's harness (core-kernel c2r-objects-judge): the fixture is refused by gcc and by c2r, so it says who calls and never runs. Arbace's own, EPL-1.0. */
struct bag { int nuts; long figs; };
extern int open_bag(struct bag *);
int ask(int n) { return n; }
int main(void) { struct bag b = { 0, 0 }; return open_bag(&b); }
