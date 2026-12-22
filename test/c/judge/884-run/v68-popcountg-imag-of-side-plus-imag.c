extern int nowhere (void);
static int calls; static int side (void) { calls++; return 2; }
int main (void) { int r = __builtin_popcountg ((unsigned) __imag__ (side () + 3i)); return 40 + calls + r; }
