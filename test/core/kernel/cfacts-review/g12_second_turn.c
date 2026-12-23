static int f(const int *p, int n) { int s = 0, i = 0; while (s < 100) { for (; i < n; i++) s = s * 10 + p[i]; i = -1; n = 1; } return s; }
static int g(const int *p, int n) { int s = 0, i = 0; for (int k = 0; k < 2; k++) { while (i < n) { s = s * 10 + p[i]; i++; } i = -1; } return s; }
static int h(const int *p) { int s = 0; for (int i = 1; i >= 0; i--) for (int j = i; j >= -1; j--) s = s * 10 + p[j]; return s; }
static int k(const int *p) { int s = 0, i = 0; do { s = s * 10 + p[i]; i--; } while (i >= -1); return s; }
int main(void) { int a[4] = {1,2,3,4}; f(a + 1, 1); return g(a + 1, 1) != 212 || h(a + 1) != 32121 || k(a + 1) != 21; }
