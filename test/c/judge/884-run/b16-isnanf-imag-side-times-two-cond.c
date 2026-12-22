extern int nowhere (void);
static int calls; static double side (void) { calls++; return 2.0; }
int main (void) { if (__builtin_isnanf (__imag__ (side () + 2.5i) * 2.0)) return nowhere (); return 40 + calls; }
