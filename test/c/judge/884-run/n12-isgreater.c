extern int nowhere (void);
int main (void) { if (__builtin_isgreater (__builtin_nan (""), 1.0)) return nowhere (); return 112; }
