extern int nowhere (void);
static int calls; static int side (void) { calls++; return 1; } int main (void) { if ((side () && 0) == 0) return 168 + calls; return nowhere (); }
