/* object-shown-answer.c's harness (core-kernel c2r-objects-judge): gcc and c2r refuse the fixture, so it says who calls and never runs. Arbace's own, EPL-1.0. */
struct slate { int said, day; };
extern int book(int), chalk(struct slate *, int), sweep(int), air(int);
int candle(int n) { return n; }
int main(void) { struct slate s = { 1, 2 }; return book(4) + chalk(&s, 5) + sweep(4) + air(7); }
