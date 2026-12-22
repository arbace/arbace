extern int nowhere (void);
static int calls; static double side (void) { calls++; return 2.0; } int main (void) { if (__imag__ (side () + 1.0i) > 0.0) return 40 + calls; return nowhere (); }
