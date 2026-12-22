static int f(const int *p, int n) { int s = 0, i = 0; a: while (i < n) { s = s * 10 + p[i]; i++; } if (s < 100) { i = 0; if (s) { n = 2; } goto a; } return s; }
static int g(const int *p, int n) { int s = 0; for (int i = 0; i < n; i++) { switch (p[i]) { case 1: s += 1; break; default: s += p[i]; } } return s; }
static int h(const int *p, int c) { int s = 0, i = -1; switch (c) { do { case 0: s = s * 10 + p[i]; i++; } while (i < 0); } return s; }
static int k(const int *p, int n) { int s = 0; for (int i = 0; ({ int r = i < n; r; }); i++) s += p[i]; return s; }
static int l(const int *p, int n) { int s = 0; for (int i = -1; (i < n) != 0 && i >= -1; i++) s = s * 10 + p[i]; return s; }
int main(void) { int a[4] = {1,2,3,4}; return f(a, 3) != 123 || g(a, 4) != 10 || h(a + 1, 0) != 1 || k(a, 2) != 3 || l(a + 1, 1) != 12; }
