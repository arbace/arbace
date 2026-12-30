/* object-numbers-member.c's harness (core-kernel c2r-objects-judge): the fixture is refused by gcc and by c2r, so it says who calls and never runs. Arbace's own, EPL-1.0. */
struct shed { long rakes; int hoses; };
extern int stocked(struct shed *);
int ask(int n) { return n; }
int main(void) { struct shed s = { 0, 0 }; return stocked(&s); }
