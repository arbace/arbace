extern int nowhere (void);
static int calls; static double side (void) { calls++; return 2.0; } static int sidei (void) { calls++; return 2; }
int main (void) { switch (0) { case __imag__ sidei (): return 17; } return 27; }
