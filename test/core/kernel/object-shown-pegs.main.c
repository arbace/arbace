/* object-shown-pegs.c's harness (core-kernel c2r-objects-judge): gcc and c2r refuse the fixture, so it says who calls and never runs. Arbace's own, EPL-1.0. */
struct peg { long coats, hats; };
extern int hang(struct peg *, long), look(struct peg *);
int ask(long n) { return n; }
int main(void) { struct peg wall[2] = { { 1, 2 }, { 3, 4 } }; return hang(wall, 1) + look(wall); }
