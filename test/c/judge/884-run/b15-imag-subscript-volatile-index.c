extern int nowhere (void);
int main (void) { double a[2] = { 1.0, 2.0 }; volatile int i = 1; if (__imag__ a[i]) return nowhere (); return 4; }
