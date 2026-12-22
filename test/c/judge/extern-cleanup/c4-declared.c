static int n; static void h (int *p) { n += *p; }
extern int gl;
int main (void) { { extern int gl __attribute__ ((cleanup (h))); } return n; }
int gl = 5;
