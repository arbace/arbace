extern int nowhere (void);
static int calls; static double side (void) { calls++; return 2.0; }
int main (void) { double r = __builtin_assoc_barrier (__imag__ (side () + 2.5i)); return 40 + calls + (int) r; }
