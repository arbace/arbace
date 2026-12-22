static int n; static void h (int *p) { n += *p; }
static int f (void) { { extern int gl __attribute__ ((cleanup (h))); } return n; }
int gl = 5;
int main (void) { int a = f (); { extern int gl __attribute__ ((cleanup (h))); } return a * 10 + n; }
