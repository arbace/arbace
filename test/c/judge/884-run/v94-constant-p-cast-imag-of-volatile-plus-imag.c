extern int nowhere (void);
static int calls; static double side (void) { calls++; return 2.0; } static int sidei (void) { calls++; return 2; }
int main (void) { volatile double vd = 2.0; return __builtin_constant_p ((double) __imag__ (vd + 1.0i)) ? 12 : 22; }
