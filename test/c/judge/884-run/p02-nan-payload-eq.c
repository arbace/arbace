extern int nowhere (void);
int main (void) { if (__builtin_nan ("1") == __builtin_nan ("1")) return nowhere (); return 132; }
