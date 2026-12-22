extern int nowhere (void);
volatile double vd = 1.0; int main (void) { if (vd == __builtin_nan ("")) return nowhere (); return 2; }
