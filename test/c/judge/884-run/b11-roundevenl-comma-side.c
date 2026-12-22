extern int nowhere (void);
static int calls; static double side (void) { calls++; return 2.0; }
int main (void) { long double r = __builtin_roundevenl ((side (), 2.5)); return 40 + calls + (int) r; }
