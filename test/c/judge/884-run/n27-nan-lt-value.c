extern int nowhere (void);
int main (void) { int x = __builtin_nan ("") < 1.0; if (x) return nowhere (); return 127; }
