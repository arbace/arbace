static int n; static void h (int *p) { n += *p; }
int main (void) { { extern int later __attribute__ ((cleanup (h))); } return n; }
int later = 5;
