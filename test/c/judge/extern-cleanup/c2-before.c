static int n; static void h (int *p) { n += *p; }
int gl = 5;
int main (void) { { extern int gl __attribute__ ((cleanup (h))); } return n; }
