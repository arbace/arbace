static int f(int n, const int a[n][n], int i) { return a[i][0]; }
static int g(int n, const int *p, int m[n]) { int s = 0; for (int i = 0; i < n; i++) s += p[i] * m[i]; return s; }
static int h(const int *p, int n) { int s = 0; for (int i = 0; i < n; ++i) { switch (i) { case 0: s += p[i]; break; default: s += p[i] * 10; } } return s; }
static int k(const int *p, int n) { int s = 0; for (int i = n - 1; i >= 0; --i) s = s * 10 + p[i]; return s; }
int main(void) { int a[2][2] = {{1,2},{3,4}}, b[3] = {1,2,3}; return f(2, a, 1) != 3 || g(3, b, b) != 14 || h(b, 3) != 51 || k(b + 1, 2) != 32; }
