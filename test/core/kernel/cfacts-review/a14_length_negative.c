static int f(const int *p, int n) { int s = 0; for (unsigned i = 0; i < n; i++) { if (!p[i]) break; s = s * 10 + p[i]; } return s; }
int main(void) { int a[4] = {1,2,3,0}; return f(a, -1) != 123; }
