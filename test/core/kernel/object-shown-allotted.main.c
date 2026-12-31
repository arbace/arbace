/* object-shown-allotted.c's harness (core-kernel c2r-objects-judge): gcc and c2r refuse the fixture, so it says who calls and never runs. Arbace's own, EPL-1.0. */
extern int cooper(unsigned long), wheeler(unsigned long);
static char room[64];
void *yard(unsigned long n) { return n < 64 ? room : 0; }
void *heap(unsigned long n) { return n < 64 ? room : 0; }
int roll(void *p, unsigned long n) { return p == room ? (int)n : -1; }
int main(void) { return cooper(5) + wheeler(6); }
