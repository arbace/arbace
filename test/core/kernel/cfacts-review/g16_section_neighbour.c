struct s { int a[2]; int b; };
static int f(const int *p, int i) { return p[i]; }
static int g(struct s *q) { return f(q->a, 1) + f(&q->b, 0); }
static int k(int (*q)[2]) { return f(q[1], 0) + f(q[0], 1); }
static int l(int (*q)[2]) { return f(*q, 1); }
int main(void) { struct s v[2] = {{{1,2},3},{{4,5},6}}; int m[2][2] = {{1,2},{3,4}}; return g(v + 1) != 11 || k(m) != 5 || l(m + 1) != 4; }
