union u { struct { int x, y; } a; struct { int p, q; } b; };
static int f(int *d, const int *s) { *d = 5; return *s; }
static void g(int *d, int *s) { *d = 1; *s = 2; }
int main(void) { union u v = {{1, 2}}; int r = f(&v.a.x, &v.b.p); g(&v.a.y, &v.b.q); return r != 5 || v.a.y != 2; }
