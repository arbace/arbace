static int f(const int *p, int n) { int s = 0; for (int i = 0; i < n; i++) s += p[i] + p[i + 1]; return s; }
static int g(const int *p, int n) { int s = 0, i = 0; while (i < n) { s = s * 10 + p[i]; i++; } return s * 10 + p[i]; }
static int h(const int *p, int n, int m) { int s = 0; for (int i = 0; i < n; i++) s = s * 10 + p[i]; for (int i = 0; i <= m; i++) s = s * 10 + p[i]; return s; }
static int k(const int *p, short n) { int s = 0; for (int i = 0; i < n; i++) s = s * 10 + p[i]; return s; }
static int l(const int *p, int n, int m) { return k(p, n) * 1000 + k(p, m); }
static int m(const int *p, int n) { return n ? p[n] + m(p, n - 1) : 0; }
static int o(const int *p, int n, int k) { int s = 0; for (int i = 0; i < n; i++) for (int j = 0; j < k; j++) s += p[j]; return s; }
int main(void) { int a[5] = {1,2,3,4,5}; return f(a, 2) != 8 || g(a, 2) != 123 || h(a, 1, 2) != 1123 || l(a, 1, 2) != 1012 || m(a, 2) != 5 || o(a, 2, 3) != 12; }
