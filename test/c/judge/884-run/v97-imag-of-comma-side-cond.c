extern int nowhere (void);
static int calls; static double side (void) { calls++; return 2.0; } static int sidei (void) { calls++; return 2; }
int main (void) { if (__imag__ (side (), 2.0)) return nowhere (); return 14 + calls; }
