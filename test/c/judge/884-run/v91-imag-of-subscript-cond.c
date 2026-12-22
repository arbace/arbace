extern int nowhere (void);
static int calls; static double side (void) { calls++; return 2.0; } static int sidei (void) { calls++; return 2; }
int main (void) { double a[2] = { 1.0, 2.0 }; int i = 1; if (__imag__ a[i]) return nowhere (); return 8; }
