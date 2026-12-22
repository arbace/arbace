extern int nowhere (void);
static int calls; static double side (void) { calls++; return 2.0; } static int sidei (void) { calls++; return 2; }
int main (void) { static volatile double vd = 2.0; static double x = __imag__ (vd + 1.0i); return 18 + (int) x; }
