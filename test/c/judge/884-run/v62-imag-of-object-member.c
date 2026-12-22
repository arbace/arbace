extern int nowhere (void);
struct s { double a; }; int main (void) { struct s s = { 2.0 }; if (__imag__ s.a) return nowhere (); return 62; }
