extern int nowhere (void);
extern double ud; int main (void) { if (ud == __builtin_nan ("")) return nowhere (); return 11; }
