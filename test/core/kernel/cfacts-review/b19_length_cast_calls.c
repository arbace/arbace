static int f(const int *p, unsigned n) { int s = 0; for (unsigned i = 0; i < n; i++) { if (!p[i]) break; s = s * 10 + p[i]; } return s; }
static int g(const int *p, int k) { return f(p, k); }
int main(void) { int a[4] = {1,2,3,0}; return g(a, -1) != 123; }
