extern int nowhere (void);
static int calls; static double side (void) { calls++; return 2.0; } static int sidei (void) { calls++; return 2; }
int main (void) { double r = __builtin_roundeven ((side (), 2.5)); return 40 + calls + (int) r; }
