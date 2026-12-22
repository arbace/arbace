extern int nowhere (void);
int main (void) { if (__builtin_roundeven (2.5) != 2.0) return nowhere (); return 1; }
