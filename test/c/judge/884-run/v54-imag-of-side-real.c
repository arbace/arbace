extern int nowhere (void);
static int calls; static double side (void) { calls++; return 2.0; } int main (void) { if (__imag__ side ()) return nowhere (); return 53 + calls; }
