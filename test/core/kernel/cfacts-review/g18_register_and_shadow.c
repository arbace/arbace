static int f(const int *p, int n) { int s = 0; for (int i = 0; i < n; i++) { int i = -1; s = s * 10 + p[i]; } return s; }
static int g(const int *p, int n) { int s = 0; for (int i = 0; i < n; i++) { { int n = 5; (void)n; } s = s * 10 + p[i + ({ int i = -2; i; })]; } return s; }
static int h(const int *p) { int s = 0; for (int i = 0; i < 2; i++) s = s * 10 + p[-i]; return s; }
static int k(const int *p) { unsigned u = 0; return p[u - 1u + 0ul == 4294967295ul ? -1 : 0]; }
static int l(const int *p, unsigned char c) { return p[c - 1]; }
static int m(const int *p, unsigned c) { return *(p - c); }
int main(void) { int a[4] = {1,2,3,4}; return f(a + 1, 2) != 11 || g(a + 2, 2) != 12 || h(a + 1) != 21 || k(a + 1) != 1 || l(a + 1, 0) != 1 || m(a + 1, 1) != 1; }
