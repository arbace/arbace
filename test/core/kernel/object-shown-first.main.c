/* object-shown-first.c's harness (core-kernel c2r-objects-judge): gcc and c2r refuse the fixture, so it says who calls and never runs. Arbace's own, EPL-1.0. */
struct book { int leaves, seals; };
extern int enter(struct book *, struct book *, int), open_book(struct book *, int);
int stamp(int n) { return n; }
int main(void) { struct book a = { 1, 2 }, b = { 3, 4 }; return enter(&a, &b, 5) + open_book(&a, 6); }
