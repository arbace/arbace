extern int nowhere (void);
int main (void) { volatile double vd = 2.0; if (__imag__ (vd + 1.0i) > 0.0) return 47; return nowhere (); }
