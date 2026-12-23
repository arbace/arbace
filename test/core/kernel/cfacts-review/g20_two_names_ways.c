struct s { int a, b; };
static int f(int *p, struct s v, const int *q) { *p = 5; return *q + v.a; }
static int g(struct s *p, struct s *q) { p->a = 5; return q->a; }
static int h(int *p, const int *q) { return g((struct s *)p, (struct s *)q); }
static int k(int (*p)[2], const int *q) { (*p)[0] = 5; return *q; }
static int l(int *p, const int *q, int d) { if (d) return l((int *)q, p, d - 1); *p = 5; return *q; }
static struct s sg = {1, 2};
static int m(struct s *p) { return g(p, &sg); }
int main(void) { struct s v = {1, 2}; int a[2] = {1, 2}; int r = f(&v.a, v, &v.a) == 6; v.a = 1; r = r && g(&v, &v) == 5 && k(&a, &a[0]) == 5 && l(&a[0], a, 1) == 5; return !(r && m(&sg) == 5); }
