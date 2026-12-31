/* object-shown-measured.c's harness (core-kernel c2r-objects-judge): gcc and c2r refuse the fixture, so it says who calls and never runs. Arbace's own, EPL-1.0. */
extern int rope(unsigned), chain(unsigned);
int walk(unsigned long n) { return (int)n; }
int main(void) { return rope(3) + chain(2); }
