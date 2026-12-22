extern int nowhere (void);
int main (void) { if (__builtin_isunordered (__builtin_nan (""), 1.0)) return 116; return nowhere (); }
