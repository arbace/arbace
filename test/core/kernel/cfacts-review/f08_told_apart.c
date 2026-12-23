// what tells one rule of the analysis from its absence: signs, guards, a length that is not the callee's, qualifiers behind a cast
extern char **environ;
struct in { int a, b; }; union two { struct in s; int i[2]; };
static const struct in fixed = {4, 5};
static volatile int tick;
static int sum(const int *p, unsigned u) { return *(p + u - 1); }
static int above(const int *p, int i, int m) { int s = 0; while (i > m) { s += p[i]; break; } return s; }
static int spin(const int *p, int n) { for (; n; ) tick++; return *p; }
static int cast(int *p) { return *(volatile int *) p; }
static void put(int *p, int c) { if (c) *p = 1; }
static void put2(int *p, int c) { if (c) *p = 1; }
static int upto(const int *p, int n) { int s = 0; for (int i = 0; i < n; i++) s += p[i]; return s; }
static int less(const int *p, int n) { n--; return upto(p, n); }
static int past(const int *p, int n) { return upto(p + 1, n); }
static void none(volatile int (*p)[2]) { }
static int back(const int *p, int c) { int s = 0; for (int i = 0; c--; i += -1) s += p[i]; return s; }
static int once(const int *p, int k) { int i = k, s = 0; do s += p[i]; while (i >= 0 && s > 99); return s; }
static int again(const int *p, int d) { static int i = 1; int s = 0; if (!d) { i = -1; return 0; } while (i >= 0) { again(p, 0); s = p[i]; break; } return s; }
static int env(char **const *p) { return *p != 0; }
static int huge(const int *p, int c) { return c ? p[(unsigned long) -1] : *p; }
static int dec(const int *p, int k) { int i = k, s = 0; while (i >= 0 && i-- > -5) s += p[i]; return s; }
static void same(int *p, int *q) { *p = *q + 1; }
int main(void) { int a[4] = {1, 2, 3, 4}, x = 1; volatile int v[2] = {0, 0}; union two u = {{1, 2}};
  if (x == 2) spin(a + 4, 1);
  int r = sum(a + 1, 1) == 2 && sum(a + 1, 0) == 1 && above(a + 1, -1, -2) == 1 && spin(a + 3, 0) == 4 && cast(&x) == 1 && upto(a, 2) == 3 && less(a, 3) == 3
    && past(a, 2) == 5 && back(a + 1, 2) == 3 && once(a + 1, -1) == 1 && again(a + 1, 1) == 1 && env(&environ) && huge(a + 1, 0) == 2 && dec(a + 1, 0) == 1;
  put((int *) &fixed.a, 0); put2(&((struct in *) &fixed)->b, 0); put(&x, 1); none(&v); same(&u.s.a, &u.s.b); return !(r && u.s.a == 3 && x == 1); }
