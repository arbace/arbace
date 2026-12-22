extern int nowhere (void);
static int calls; static int side (void) { calls++; return 2; }
int main (void) { long r = __builtin_expect (__imag__ (side () + 3i), 0); return 40 + calls + (int) r; }
