extern int nowhere (void);
static int calls; static double side (void) { calls++; return 2.0; }
int main (void) { int r = __builtin_isnanf (__imag__ (side () + 2.5i)) + 1; return 40 + calls + r; }
