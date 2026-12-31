/* object-shown-ends.c's harness (core-kernel c2r-objects-judge): both ways of the beam. Arbace's own, EPL-1.0. */
int printf(const char *, ...);
int uphill(void), downhill(void);
int step(int n) { return n * 7; }
int main(void) { printf("%d %d\n", uphill(), downhill()); return 0; }
