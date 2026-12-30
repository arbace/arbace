/* object-numbers-beside.c's harness (core-kernel c2r-objects-judge): the fixture is refused by gcc and by c2r, so it says who calls and never runs. Arbace's own, EPL-1.0. */
struct herd { long owner; int sheep; };
extern int counted(struct herd *);
int ask(int n) { return n; }
int main(void) { struct herd h = { 0, 0 }; return counted(&h); }
