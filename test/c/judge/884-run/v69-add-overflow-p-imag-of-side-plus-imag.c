extern int nowhere (void);
static int calls; static int side (void) { calls++; return 2; }
int main (void) { int r = __builtin_add_overflow_p (1, 2, __imag__ (side () + 2i)); return 40 + calls + r; }
