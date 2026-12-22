extern int nowhere (void);
double d = 1.0; int main (void) { if (d + 1.0 == __builtin_nan ("")) return nowhere (); return 6; }
