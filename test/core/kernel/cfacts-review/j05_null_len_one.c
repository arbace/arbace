struct l { struct l *n; int v; int a[3]; };
static int f(const int *p, int n) { int s = 0; for (int i = 0; p && i < n; i++) s = s * 10 + p[i]; return s; }
static int g(const struct l *p) { return p ? f(p->a, 3) + (p->n ? p->n->a[1] : 0) : f(0, 3); }
static int h(const int *p) { if (!p) return 0; return p[0]; }
static int k(const int *p) { return h(p) + h(p ? p : 0) + h(&p[0]); }
static int one(int *p) { p[0] = 1; return *(p + 0) + 0[p]; }
static int cnt(const char *s) { int n = 0; for (int i = 0; s[i]; i++) n++; return n; }
int main(void) { struct l x = {0, 1, {1,2,3}}; int o; return g(&x) != 123 || g(0) != 0 || k(0) != 0 || one(&o) != 2 || cnt("abc" + 1) != 2 || cnt((char[]){'a', 0}) != 1 || cnt(__func__) != 4; }
