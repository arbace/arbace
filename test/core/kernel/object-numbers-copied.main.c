/* object-numbers-copied.c's harness (core-kernel c2r-objects-judge): the fixture is refused by gcc and by c2r, so it says who calls and never runs. Arbace's own, EPL-1.0. */
struct jar { int beans, lids; };
extern int striped(struct jar *), copied(struct jar *);
int ask(int n) { return n; }
int main(void) { struct jar j = { 1, 2 }; return striped(&j) + copied(&j); }
