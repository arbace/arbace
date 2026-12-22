extern int nowhere (void);
static const double cd = 2.0; int main (void) { return __builtin_constant_p (__imag__ cd) ? 51 : 61; }
