/* object-numbers-thrown.c's harness: what each gives, and how often it told. Arbace's own, EPL-1.0. */
#include <stdio.h>
static int told, turns;
void tell(int n) { told += n; }
int next(void) { return turns++ % 3 != 2; }
int late(int), left(int), back(int), round(int);
#define SAY(f, m) do { told = turns = 0; int r = f(m); printf(#f " %d: %d, told %d\n", m, r, told); } while (0)
int main(void) { for (int m = 0; m < 9; m += 2) { SAY(late, m); SAY(left, m); SAY(back, m); SAY(round, m); } return 0; }
