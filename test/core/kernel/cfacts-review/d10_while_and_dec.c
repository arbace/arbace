static int f(const int *p, int i, int n) { int s = 0; while (i < n && (i = i + 2)) s = s * 10 + p[i]; return s; }
int main(void) { int a[6] = {1,2,3,4,5,6}; return f(a, 0, 3) != 35; }
