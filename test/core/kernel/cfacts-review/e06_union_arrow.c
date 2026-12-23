union u { struct { int x, y; } a; struct { int p, q; } b; };
static int f(int *d, const int *s) { *d = 5; return *s; }
static int g(union u *v) { return f(&v->a.x, &v->b.p); }
int main(void) { union u v = {{1, 2}}; return g(&v) != 5; }
