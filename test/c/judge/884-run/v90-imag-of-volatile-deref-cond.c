extern int nowhere (void);
static int calls; static double side (void) { calls++; return 2.0; } static int sidei (void) { calls++; return 2; }
int main (void) { volatile double d = 2.0, *p = &d; if (__imag__ *p) return nowhere (); return 7; }
