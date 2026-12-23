// what must keep its shape: an index in the middle of an array that a closed form keeps from below zero
static int up(const int *p, int n) { int s = 0; for (int i = 0; i < n; i++) s += p[i]; return s; }
static int by2(const int *p, int n) { int s = 0; for (long i = 0; i < n; i += 2) s += p[i]; return s; }
static int down(const int *p, int n) { int s = 0; for (int i = n - 1; i >= 0; i--) s += p[i]; return s; }
static int above(const int *p, int n) { int s = 0, i = n; while (i > -1 && s < 99) { s += p[i]; { int k = i; s += k * 0; } if (s > 90) break; break; } return s; }
static int pair(const int *p, int n) { int s = 0; for (int i = 0; i < n; i++) for (int j = n - 1; j >= i; j--) s += p[j]; return s; }
static int uns(const int *p, unsigned i) { return p[i]; }
static int uch(const int *p, unsigned char i) { int k = i; return p[i] + k * 0; }
static int both(const int *p, int n) { int s = 0; for (int i = 0; i < n && p[i] != 9; i++) s += p[i]; return s; }
static int right(const int *p, int n, int m) { int s = 0; for (int i = 0; m > 0 && i <= n; i++) s += p[i]; return s; }
static void one(int *p) { *p = 1; }
static int quiet(int *p, int c) { *p = 1; c = __builtin_expect(c, 1); one(&c); return c + *p; }
struct s { int x, y; struct { int a, b; } in; };
static void parts(int *p, int *q) { *p = *q + 1; }
static void deep(int *p, int *q) { *p = *q + 1; }
int main(void) { int a[6] = {1, 2, 3, 4, 5, 6}, k; struct s v = {1, 2, {3, 4}};
  int r = up(a + 1, 3) == 9 && by2(a + 1, 3) == 6 && down(a + 1, 3) == 9 && above(a + 1, 2) == 4 && pair(a + 1, 2) == 8 && uns(a + 1, 2) == 4
    && uch(a + 1, 2) == 4 && both(a + 1, 3) == 9 && right(a + 1, 2, 1) == 9 && quiet(&k, 3) == 2;
  parts(&v.x, &v.y); deep(&v.in.a, &v.in.b); return !(r && v.x == 3 && v.in.a == 5); }
