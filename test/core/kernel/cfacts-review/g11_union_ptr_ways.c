union u { struct { int x, y; } a; struct { short p[2]; int q; } b; int r[2]; };
struct w { union u u[2]; int z; };
static int f(int *d, const int *s) { *d = 5; return *s; }
static int g(struct w *w, int i) { return f(&w->u[i].a.y, &w->u[1].b.q); }
static int h(int *d, const int *s) { *d = 5; return s[1]; }
static int k(struct w *w) { return h(&w->u->a.y, w->u->r); }
int main(void) { struct w w = {0}; union u *q = w.u; int r = g(&w, 1) == 5 && k(&w) == 5; return !(r && f(&(*w.u).a.x, &w.u[0].r[0]) == 5); }
