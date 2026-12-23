static int one(const int *q) { return *q; }
static int f(const int *p, int n, int k) { int s = one(&p[k]); for (int i = 0; i < n; i++) s = s * 10 + p[i]; return s; }
int main(void) { int a[4] = {1,2,3,4}; return f(a, 2, 3) != 412; }
