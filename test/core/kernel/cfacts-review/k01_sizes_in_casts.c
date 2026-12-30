// a size in a cast's type, or below a pointer in a sizeof's, is evaluated; one in a structure's body there has no operation in the unit: what it reads is in the data alone
static volatile int v;
static int longer(const int *p, int n) { int s = 0; (void)(int (*)[n += 2])0; for (int i = 0; i < n; i++) s = s * 10 + p[i]; return s; }
static int backwards(const int *p) { int i = 1; (void)(int (*)[i -= 2])0; return p[i]; }
static int deeper(const int *p, int n) { int i = 1, k = sizeof(int (*[n])[i -= 2]) == n * sizeof p; return k * p[i]; }
static int by_cast(int *p) { *p = 1; (void)(int (*)[v + 1])0; return *p; }
static int by_body(int *p) { *p = 1; (void)(struct { char a[v + 1]; } *)0; return *p; }
int main(void) { int a[4] = {1, 2, 3, 4}, b[2] = {5, 6}, c[2] = {7, 8}, d;
  return !(longer(a, 2) == 1234 && backwards(b + 1) == 5 && deeper(c + 1, 2) == 7 && by_cast(&d) == 1 && by_body(&d) == 1); }
