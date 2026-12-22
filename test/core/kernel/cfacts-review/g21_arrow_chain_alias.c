struct in { int b; int c[3]; }; struct ou { struct in *a; struct in d; };
static struct in gi = {1, {1,2,3}};
static int f(int *d, const int *s) { *d = 5; return *s; }
static int g(struct ou *p) { return f(&p->a->b, &gi.b); }
static int h(const int *q) { int s = *q; gi.b = 9; return s * 10 + *q; }
static int k(struct ou *p) { return h(&p->a->b); }
int main(void) { struct ou o = { .a = &gi }; int r = g(&o); gi.b = 1; return r != 5 || k(&o) != 19; }
