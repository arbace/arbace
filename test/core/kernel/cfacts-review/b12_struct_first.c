struct s { int a, b; };
static int f(int *p) { *p = 5; return ((struct s *)p)->b; }
static int g(int *p, struct s *q) { *p = 5; return q->a; }
static int h(int *p) { *p = 5; return 0; }
static int *k2(struct s *q) { return &q->b; }
static int m(int *p, int *q) { *p = 5; return *q; }
int main(void) { struct s v = {1, 2}; int r = f(&v.a) == 2 && g(&v.a, &v) == 5; h((int *)&v); r = r && m(&v.b, k2(&v)) == 5; return !r; }
