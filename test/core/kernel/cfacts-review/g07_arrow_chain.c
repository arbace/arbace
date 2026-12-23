struct in { int b; int c[3]; }; struct ou { struct in *a; struct in d[2]; };
static int f(int *p, const int *q) { *p = 5; return *q; }
static int g(struct ou *p) { return f(&p->a->b, &p->d->b); }
static int h(const int *p) { return p[2]; }
static int k(struct ou *p) { return h(p->a->c) + h((*p->a).c) + h(p->d[1].c); }
int main(void) { struct ou o = { .d = {{1, {1,2,3}}, {4, {4,5,6}}} }; o.a = &o.d[0]; return g(&o) != 5 || k(&o) != 12; }
