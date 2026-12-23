struct p { int x, y; }; struct q { struct p a[2]; int f[4]; };
static int w(int *a, int *b) { *a = 1; *b = 2; return *a; }
static int c1(struct q *q, int i, int j) { return w(&q->a[i].x, &q->a[j].x); }
static int c2(struct q *q, int i) { return w(&q->a[i].x, &q->a[1].y); }
static int c3(struct q *q, int i, int j) { return w(q->f + i, &q->f[j]); }
static int c4(struct q *q) { struct p *r = q->a; return w(&q->a[0].x, &r->x); }
static int c5(int *a, int n) { return n ? w(a, a + n) : w(a, a); }
static int sw(int *a, int *b, int n) { for (int i = 0; i < n; i++) { a[i] = b[i] + 1; } return b[0]; }
static int c6(int *a) { return sw(a, a + 1, 2) + sw(a + 1, a, 2); }
static int c7(int (*m)[2]) { return w(m[0], m[0] + 1) + w(&(*m)[1], *m + 1); }
int main(void) { struct q q = {0}; int a[3] = {1,2,3}, m[1][2]; return c1(&q, 1, 1) != 2 || c2(&q, 1) != 1 || c3(&q, 2, 2) != 2 || c4(&q) != 2 || c5(a, 0) != 2 || (a[0] = 1, c6(a)) != 0 * a[0] + c6((int[]){1,2,3}) || c7(m) != 3; }
