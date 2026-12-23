struct s { int a; int b; }; struct w { struct s x, y; };
static void f(struct s *p, int v) { *p = (struct s){v, 2}; }
static int g(struct w *w) { f(&w->x, w->y.a); f(&w->y, w->x.a); return w->x.a * 10 + w->y.a; }
static void h(struct s *p, struct s v) { *p = v; p->a++; }
static int k(int *p, int v) { return *p = v; }
static int l(int *p, int *q) { *p = 1; *q = *p + 1; return *p; }
static void m(int *p, int c) { if (c) { *p = 1; } else { *p = 2; } }
static void o(int *p, int c) { *p = c ? 1 : 2; if (c) return; *p += 1; }
int main(void) { struct w w = {{0}, {3}}; int r = g(&w) == 33; h(&w.x, w.y); int x, y, z; r = r && w.x.a == 4 && k(&x, 7) == 7 && l(&y, &z) == 1 && z == 2; m(&x, 0); o(&y, 0); return !(r && x == 2 && y == 3); }
