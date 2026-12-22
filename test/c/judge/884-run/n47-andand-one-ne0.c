extern int nowhere (void);
int main (void) { if ((__builtin_nan ("") < 1.0 && 1) != 0) return nowhere (); return 147; }
