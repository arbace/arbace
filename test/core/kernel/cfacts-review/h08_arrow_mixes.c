struct t { int v; int w; }; struct n { struct n *next; struct t in; struct t *tp; struct n *ar[2]; struct { struct t *q; }; };
static struct t gt = {1, 1};
static int f(int *d, const int *s) { *d = 5; return *s; }
static int a(struct n *p) { return f(&p->tp->v, &gt.v); }
static int b(struct n *p) { return f(&p->next->in.v, &gt.w); }
static int c(struct n *p) { return f(&(p->tp)->v, &gt.v); }
static int d(struct n *p) { return f(&p->q->v, &gt.v); }
static int e(struct n *p) { return f(&p->next->tp->v, &gt.v); }
static int g(struct n p) { return f(&p.tp->v, &gt.v); }
static int h(struct n *p) { return f(&p->ar[0]->tp->v, &gt.v); }
static int i(struct n *p) { int s = p->tp->v; gt.v = 9; return s * 10 + p->tp->v; }
static void put(struct n *p, struct t *t) { p->next->tp = t; }
static void set(struct n *p) { p->next->in.v = 3; }
int main(void) { struct n m = {0}, o = {&m, {1, 1}, &gt, {&m, &m}, {&gt}}; m.tp = &gt; int r = a(&o) == 5; gt.v = 1; r = r && b(&o) == 1; r = r && c(&o) == 5; gt.v = 1; r = r && d(&o) == 5; gt.v = 1; r = r && e(&o) == 5; gt.v = 1; r = r && g(o) == 5; gt.v = 1; r = r && h(&o) == 5; gt.v = 1; r = r && i(&o) == 19; put(&o, &gt); set(&o); return !(r && m.in.v == 3); }
