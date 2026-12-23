union u { struct { int x, y; } a; struct { int p, q; } b; };
static void f(int *d, int *s) { *d = 1; *s = 2; *d = 3; }
int main(void) { union u v = {{0, 0}}; f(&v.a.x, &v.b.p); return v.a.x != 3; }
