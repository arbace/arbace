static int f(const int *p, int n, int (*q)[n += 2]) { int s = 0; for (int i = 0; i < n; i++) s = s * 10 + p[i]; return s + (q == 0); }
int main(void) { int a[4] = {1,2,3,4}; return f(a, 2, 0) != 1235; }
