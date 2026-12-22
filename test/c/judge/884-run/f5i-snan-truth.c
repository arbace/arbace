extern int nowhere (void);
int main (void) { if (__builtin_nans ("")) return 10; return nowhere (); }
