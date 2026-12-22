extern int nowhere (void);
static int calls; static int side (void) { calls++; return 0; }
int main (void) { if (side () + 1.0i) return 18 + calls; return nowhere (); }
