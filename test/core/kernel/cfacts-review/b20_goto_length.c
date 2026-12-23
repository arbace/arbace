static int f(const int *p, int n) { int i = 3, s = 0; if (n == 1) goto in; for (i = 0; i < n; i++) { in: s = s * 10 + p[i]; } return s; }
static int d(const int *p, int n) { int i = 3, s = 0; switch (n) { for (; i < n; i++) { case 1: s = s * 10 + p[i]; } } return s; }
int main(void) { int a[4] = {1,2,3,4}; return f(a, 1) != 4 || d(a, 1) != 4; }
