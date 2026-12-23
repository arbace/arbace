static int f(const int *p, int n) { int s = 0, i = 0; while (i < n && ++i) s = s * 10 + p[i]; return s; }
int main(void) { int a[4] = {1,2,3,4}; return f(a, 3) != 234; }
