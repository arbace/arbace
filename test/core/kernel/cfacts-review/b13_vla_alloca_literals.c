#include <stdlib.h>
static int f(int *p, int n) { int s = 0; for (int i = 0; i < n; i++) s = s * 10 + p[i]; return s; }
static int g(int *p) { return p[1]; }
static int c(const char *p) { return p[2]; }
static int d(int *p, int *q) { *p = 1; return *q; }
int main(void) { int n = 3, v[n]; for (int i = 0; i < 3; i++) v[i] = i + 1; union { int a[4]; long l; } u = {{1,2,3,4}};
  int r = f(v, n) == 123 && f(u.a, 4) == 1234 && g((int[]){4,5}) == 5 && c("ab") == 0 && d(&(int){3}, &(int){4}) == 4 && f(&n, 1) == 3;
  int m[n][2]; m[0][0] = 1; m[1][0] = 2; r = r && d(&m[0][0], &m[1][0]) == 2; return !r; }
