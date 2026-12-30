/* object-numbers-put.c's harness (core-kernel c2r-objects-judge): the fixture is refused by gcc and by c2r, so it says who calls and never runs. Arbace's own, EPL-1.0. */
struct box { int slots, letters; };
extern int posted(struct box *);
int ask(int n) { return n; }
int main(void) { struct box b; return posted(&b); }
