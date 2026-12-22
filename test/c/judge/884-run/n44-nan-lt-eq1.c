extern int nowhere (void);
int main (void) { if ((__builtin_nan ("") < 1.0) == 1) return nowhere (); return 144; }
