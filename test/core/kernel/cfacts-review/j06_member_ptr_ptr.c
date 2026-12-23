struct b { int *p; int len; int in[2]; };
static int g = 1;
static int rd(const struct b *q) { int s = *q->p; g = 9; return s * 10 + *q->p; }
static int rd2(const struct b *q, int *v) { *v = 5; return *q->p; }
static int rd3(struct b *q) { *q->p = 9; return q->len; }
static int rd4(struct b *q, const int *v) { q->p[0] = 5; return *v; }
static int wr(struct b *q) { q->p = q->in; *q->p = 4; return q->in[0]; }
static int wr2(struct b *q, int *v) { *v = 3; return q->in[1]; }
static int pp(int **q) { **q = 6; return **q; }
static int pp2(int **q, int *r) { *r = 7; return **q; }
int main(void) { struct b x = {&g, 1}; int r = rd(&x) == 19; int l = 1; struct b y = {&l, 1}; r = r && rd2(&y, &l) == 5; struct b z = {0}; z.p = &z.len; r = r && rd3(&z) == 9 && rd4(&z, &z.len) == 5 && wr(&z) == 4 && wr2(&z, z.in + 1) == 3; int t = 1, *tp = &t; return !(r && pp(&tp) == 6 && pp2(&tp, &t) == 7); }
