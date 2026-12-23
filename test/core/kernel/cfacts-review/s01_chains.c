// every mixed form of a chain: what *p itself holds, and what stands behind a pointer read from it
struct leaf { int b; int c[3]; }; struct mid { struct leaf *u; struct leaf in; struct leaf ar[2]; };
struct top { struct mid *a; struct mid s; struct mid r[2]; struct mid *q[2]; struct { struct leaf *w; int z; }; };
static struct leaf gl = {1, {1, 2, 3}};
static int put(int *d, const int *s) { *d = 5; return *s; }
static int c1(struct top *p) { return put(&p->s.u->b, &gl.b); }
static int c2(struct top *p) { return put(&(*p).a->u->b, &gl.b); }
static int c3(struct top *p, int i) { return put(&p->r[i].u->b, &gl.b); }
static int c4(struct top *p, int i) { return put(&p->q[i]->u->b, &gl.b); }
static int c5(struct top *p) { return put(&p->w->b, &gl.b); }
static int own(int *d, const int *s) { *d = 5; return *s; }
static int c6(struct top *p) { return own(&p->r->in.b, &p->r[1].in.b); }
static int two(int *d, const int *s) { *d = 5; return *s; }
static int c7(struct top *p) { return two(&p->r->ar->b, &p->r[0].ar[0].b); }
static int len(const int *p, int i) { return p[i]; }
static int c8(struct top *p) { return len(p->r->ar->c, 1); }
static int next(const struct mid *p) { return p->ar->b; }
int main(void) { struct mid m = { .u = &gl }; struct top t = { .a = &m, .s = {&gl}, .r = {{&gl}, {&gl}}, .q = {&m, &m} }; t.w = &gl; int n = 0;
  n += c1(&t) == 5; gl.b = 1; n += c2(&t) == 5; gl.b = 1; n += c3(&t, 1) == 5; gl.b = 1; n += c4(&t, 1) == 5; gl.b = 1; n += c5(&t) == 5;
  t.r[1].in.b = 7; n += c6(&t) == 7; n += c7(&t) == 5; t.r[0].ar[0].c[1] = 4; n += c8(&t) == 4; m.ar[0].b = 3; n += next(&m) == 3; return n != 9; }
