extern int nowhere (void);
static int calls; static float sidef (void) { calls++; return 2.0f; }
int main (void) { if (__builtin_isnanf (__imag__ (sidef () + 2.5if))) return nowhere (); return 40 + calls; }
