static int f(const int *p, int n) { int s = 0; for (int i = 0; i < n; i++) s = s * 10 + p[i]; return s; }
static int g(int (*q)[3]) { return f(*q, 6); }
static int h(const int *p, int n) { int s = 0; for (int i = 0; i < n; i++) s = s * 10 + p[i]; return s; }
int main(void) { int m[2][3] = {{1,2,3},{4,5,6}}; return g(m) != 123456 || h(&m[0][0], 6) != 123456; }
