extern int nowhere (void);
static int calls; static double side (void) { calls++; return 2.0; } static int sidei (void) { calls++; return 2; }
int main (void) { switch (1) { case __imag__ (sidei () + 1i): return 20 + calls; } return 30; }
