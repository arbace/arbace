int main (void) { double d; return __builtin_constant_p (__imag__ (d = 2.0)) ? 3 : 13; }
