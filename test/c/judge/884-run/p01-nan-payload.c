extern int nowhere (void);
int main (void) { if (__builtin_nan ("1")) return 131; return nowhere (); }
