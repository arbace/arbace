extern int nowhere (void);
static int calls; static double side (void) { calls++; return 2.0; }
extern double roundeven (double); int main (void) { double r = roundeven (__imag__ (side () + 2.5i)); return 40 + calls + (int) r; }
