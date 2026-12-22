extern int nowhere (void);
static int calls; static double side (void) { calls++; return 2.0; } static int sidei (void) { calls++; return 2; }
int main (void) { long double r = __builtin_roundevenl (__imag__ (side () + 2.5i)); return 40 + calls + (int) r; }
