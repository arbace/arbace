/* object-numbers-held.c's harness: what each gives, and what it told. Arbace's own, EPL-1.0. */
#include <stdio.h>
static int told;
void tell(int n) { told += n; }
int use(int *a) { return a[0]; }
int rows(int), kinds(int), bys(int, int *), cast(int, void *);
#define SAY(f, ...) do { told = 0; int r = f(__VA_ARGS__); printf(#f " %d: %d, told %d\n", m, r, told); } while (0)
int main(void) { int in[16] = { 3 }; for (int m = 0; m < 12; m += 2) { SAY(rows, m); SAY(kinds, m); SAY(bys, m, in); SAY(cast, m, in); } return 0; }
