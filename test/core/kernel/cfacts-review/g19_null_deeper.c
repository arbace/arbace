struct s { int v; int w[2]; };
static int f(const int *p) { return p ? *p : 9; }
static int g(const struct s *q) { return f(q ? &q->v : 0); }
static int h(const struct s *q) { return q ? f(&q->v) : 9; }
static int k(const int *a, const int *b) { return f(a) * 10 + f(b); }
static int l(const int *a, int d) { return d ? l(d == 1 ? 0 : a, d - 1) : f(a); }
static int m(const int *a, int d) { return d ? m((const int *)(void *)0, 0) : f(a); }
static int n(const int *a, int d) { if (d) return n((d, (int *)0), 0); return f(a); }
int main(void) { struct s v = {1}; int x = 2; return g(0) != 9 || h(0) != 9 || k(&x, 0) != 29 || l(&x, 2) != 9 || m(&x, 1) != 9 || n(&x, 1) != 9; }
