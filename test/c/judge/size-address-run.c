/* A local whose address is taken in a declarator's type alone, an array's size: it is in memory. ci refused the function ("the address of a register place"). gcc 15.2's
   answers. The fault type-unsaid. Checks itself. Arbace's own (small-c2-1231). */
static int lay (int *at, int n) { *at = n; return n; }
static int shelf (int n) { int k = 0; int v[lay (&k, n) + 1]; v[0] = 3; return k ? v[0] + (int) sizeof v : -1; }
static int board (int n) { int k = 0; typeof (int[lay (&k, n) + 1]) *p; return k ? k + (int) sizeof *p : -1; }
int main (void) { return !(shelf (0) == -1 && shelf (1) == 11 && shelf (2) == 15 && board (0) == -1 && board (2) == 14); }
