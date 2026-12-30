/* object-numbers-narrow.c's harness (core-kernel c2r-objects-judge): the fixture is refused by gcc and by c2r, so it says who calls and never runs. Arbace's own, EPL-1.0. */
extern void scored(unsigned long);
int ask(unsigned long n) { return (int) n; }
void read_row(const char *r) { (void) r; }
int main(void) { scored(2); return 0; }
