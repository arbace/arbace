extern int nowhere (void);
int main (void) { if (__builtin_isless (__builtin_nan (""), 1.0)) return nowhere (); return 111; }
