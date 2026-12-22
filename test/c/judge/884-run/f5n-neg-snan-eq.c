extern int nowhere (void);
int main (void) { if (-__builtin_nans ("") == 1.0) return nowhere (); return 15; }
