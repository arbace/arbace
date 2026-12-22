extern int nowhere (void);
static int calls; static double side (void) { calls++; return 2.0; }
int main (void) { double r = __builtin_choose_expr (1, __imag__ (side () + 2.5i), 0.0); return 40 + calls + (int) r; }
