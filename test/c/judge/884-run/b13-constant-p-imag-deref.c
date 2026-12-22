int main (void) { double d = 2.0, *p = &d; return __builtin_constant_p (__imag__ *p) ? 2 : 12; }
