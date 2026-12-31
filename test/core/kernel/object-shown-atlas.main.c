/* object-shown-atlas.c's harness (core-kernel c2r-objects-judge): gcc and c2r refuse the fixture, so it says who calls and never runs. Arbace's own, EPL-1.0. */
struct book { int leaves, year; };
extern int lend(const struct book *), shelve(const struct book *), take_back(const struct book *);
int desk(int n) { return n; }
int main(void) { struct book b = { 5, 1900 }; return lend(&b) + shelve(&b) + take_back(&b); }
