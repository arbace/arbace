static int calls; static double side (void) { calls++; return 2.0; }
int main (void) { long double r = __builtin_roundevenl (__imag__ (side () + 2.5i) + 0.5); return 40 + calls + (int) r; }
