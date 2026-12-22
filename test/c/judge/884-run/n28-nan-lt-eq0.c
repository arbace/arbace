extern int nowhere (void);
int main (void) { if ((__builtin_nan ("") < 1.0) == 0) return 128; return nowhere (); }
