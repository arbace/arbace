static int f(const int *p, int n) { int s = 0; for (int i = 0; i < n; ) { s = s * 10 + p[i]; if (0) i = 0; for (; i < n && i++ < 100; ) { s = s * 10 + p[i]; break; } } return s; }
int main(void) { int a[4] = {1,2,3,4}; return f(a, 3) != 122334; }
