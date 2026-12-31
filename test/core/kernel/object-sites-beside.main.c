/* object-sites-beside.c's harness (core-kernel c2r-objects-judge): gcc and c2r refuse the fixture, so it says who calls and never runs. Arbace's own, EPL-1.0. */
extern long full(void), half(long), third(void), any(long);
long scales(long sack) { return sack * 2; }
int main(void) { return (int)(full() + half(50) + third() + any(7)); }
