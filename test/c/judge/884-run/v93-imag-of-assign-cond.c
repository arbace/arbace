extern int nowhere (void);
static int calls; static double side (void) { calls++; return 2.0; } static int sidei (void) { calls++; return 2; }
int main (void) { double d; if (__imag__ (d = 2.0)) return nowhere (); return 9 + (int) d; }
