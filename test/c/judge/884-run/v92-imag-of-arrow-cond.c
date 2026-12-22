extern int nowhere (void);
static int calls; static double side (void) { calls++; return 2.0; } static int sidei (void) { calls++; return 2; }
int main (void) { struct s { double a; } s = { 2.0 }, *p = &s; if (__imag__ p->a) return nowhere (); return 9; }
