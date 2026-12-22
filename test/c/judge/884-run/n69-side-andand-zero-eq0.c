extern int nowhere (void);
static int side (void) { return 1; } int main (void) { if ((side () && 0) == 0) return 169; return nowhere (); }
