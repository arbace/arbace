extern int nowhere (void);
int main (void) { if (__real__ ((1e308 + 1.0i) * 10.0) > 0.0) return 14; return nowhere (); }
