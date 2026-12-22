extern int nowhere (void);
int main (void) { if (__builtin_expect (__builtin_nan ("") < 1.0, 0)) return nowhere (); return 131; }
