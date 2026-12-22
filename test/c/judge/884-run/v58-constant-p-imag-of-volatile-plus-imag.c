extern int nowhere (void);
int main (void) { volatile double vd = 2.0; return __builtin_constant_p (__imag__ (vd + 1.0i)) ? 58 : 68; }
