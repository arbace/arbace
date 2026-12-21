static int calls; static double side (void) { calls++; return 2.0; }
int main (void) { return __builtin_constant_p (__builtin_roundeven (__imag__ (side () + 2.5i))) ? 7 : 17; }
