static int f(const int *p, int n) { int s = 0; (void)sizeof(int[n += 2]); for (int i = 0; i < n; i++) s = s * 10 + p[i]; return s; }
int main(void) { int a[4] = {1,2,3,4}; return f(a, 2) != 1234; }
