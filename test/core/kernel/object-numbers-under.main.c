/* object-numbers-under.c's harness (core-kernel c2r-objects-judge): the fixture is refused by gcc and by c2r, so it says who calls and never runs. Arbace's own, EPL-1.0. */
struct crate { long eggs; int layers; };
extern int relabelled(struct crate *);
int ask(int n) { return n; }
int main(void) { struct crate c = { 0, 0 }; return relabelled(&c) - 84; }
