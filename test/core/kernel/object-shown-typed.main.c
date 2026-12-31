/* object-shown-typed.c's harness (core-kernel c2r-objects-judge): gcc and c2r refuse the fixture, so it says who calls and never runs. Arbace's own, EPL-1.0. */
extern int mint(int), forge(int);
int by_the_book(int n) { return n; }
int by_hand(int n) { return n; }
int ring(int a, int b) { return a - b; }
int main(void) { return mint(3) + forge(4); }
