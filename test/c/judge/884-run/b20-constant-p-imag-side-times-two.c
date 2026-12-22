static int calls; static double side (void) { calls++; return 2.0; }
int main (void) { return __builtin_constant_p (__imag__ (side () + 2.5i) * 2.0) ? 20 : 30; }
