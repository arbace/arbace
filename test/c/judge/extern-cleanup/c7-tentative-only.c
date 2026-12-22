static int n; static void h (int *p) { n += *p; }
int main (void) { { extern int gl __attribute__ ((cleanup (h))); gl = 9; } return n; }
int gl;
