extern int nowhere (void);
double d = 1.0; int main (void) { if (d == __builtin_nan ("")) return nowhere (); return 121; }
