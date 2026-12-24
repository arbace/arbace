// Arguments side by side: the order of their effects, ci's (right to left), and one object given twice by two of its places
// (SPEC.md §15.7.2). The programs s09, m02, t08, u19 and a04 of the review of refs-rust-1222, and its x06, u13.
// c2r-ref: sw.x - declined places of one object that may overlap
// c2r-ref: two.p cell
// c2r-ref: cp.d slice-mut
// c2r-ref: cp.s slice
// c2r-ref-text: &(&(*&raw mut S).b)[2 ..]
#include <stdio.h>
static int tr(int k) { printf("t%d ", k); return k; }
static int f(int *p, int a, const int *q, int b) { *p += a; return *p * 100 + *q * 10 + b; }
static int g(int *v, const int *w, int n) { v[0] += n; return v[0] + w[0]; }
static void traced(void) {
  int a[4] = {1, 2, 3, 4}, b[4] = {5, 6, 7, 8}, i = 0;
  printf("%d\n", f(&a[tr(1)], tr(2), &b[tr(3)], tr(1))); printf("%d\n", g(a + tr(1), b + tr(2), tr(3))); printf("%d\n", g(&a[i++], b, 1));
  printf("%d\n", f(&a[a[0] & 3], a[1], &b[a[2] & 3], a[a[3] & 1])); printf("%d %d %d %d %d\n", a[0], a[1], a[2], a[3], i);
}
static int inc(int *p) { return ++*p; }
static int add(int *p, int n) { *p += n; return *p; }
static int rd(const int *p, int n) { return *p * n; }
static int G = 3;
static int gi(void) { return G += 2; }
static void nested(void) {
  int x = 1, y = 2, a[3] = {1, 2, 3}, i = 0;
  printf("%d\n", add(&x, inc(&x))); printf("%d\n", add(&x, inc(&y))); printf("%d\n", add(&x, add(&x, add(&x, 1)))); printf("%d %d\n", x, y);
  printf("%d\n", rd(&x, inc(&x))); printf("%d\n", rd(&G, gi())); printf("%d\n", add(&G, gi())); printf("%d\n", rd(&a[i], inc(&i)));
  printf("%d\n", rd(&a[inc(&i) - 1], inc(&a[0]))); a[i] = inc(&a[0]) + a[2]; printf("%d %d\n", a[0], a[2]);
  while (inc(&x) < 40); printf("%d\n", x); for (i = 0; add(&i, 1) < 3;) printf("%d ", i); puts("");
}
static int scale(const int *p, int n) { return *p * n; }
static void beside(void) {
  int x = 1, a[3] = {1, 2, 3}, k = 0;
  printf("%d\n", scale(&x, x = 5)); printf("%d\n", scale(&x, (x = 6, 2))); printf("%d\n", scale(&x, ({ x = 7; 3; })));
  printf("%d\n", scale(&a[0], a[1]++)); printf("%d\n", scale(&a[k], (k = 2)));
}
struct s { int k; struct { int a, b; } p[3]; };
static void sw(int *x, int *y) { int t = *x; *x = *y; *y = t; }
static void parts(void) {
  struct s s = {1, {{2, 3}, {4, 5}, {6, 7}}}; int i = 0, j = 2, m[2][3] = {{1, 2, 3}, {4, 5, 6}};
  sw(&s.p[i].a, &s.p[j].b); sw(&s.p[i].a, &s.p[j].a); sw(&m[0][i], &m[1][j]); sw(&m[1][i], &m[1][j]);
  printf("%d %d %d %d %d\n", s.p[0].a, s.p[2].b, s.p[2].a, m[0][0], m[1][2]);
}
static int tot(const int *v, int n, int *cnt) { int t = 0; for (int i = 0; i < n; i++) { t += v[i]; ++*cnt; } return t; }
static int k; static int nx(void) { return ++k; }
static void within(void) {
  int c = 0; struct { int v[3]; } s[3] = {{{1, 2, 3}}, {{4, 5, 6}}, {{7, 8, 9}}};
  printf("%d", tot(s[nx()].v, 3, &c)); printf(" %d", tot(&s[nx() - 1].v[1], 2, &c)); printf(" %d", tot(s[nx() - 3].v + nx() - 4, 2, &s[2].v[0]));
  printf(" %d %d %d\n", c, k, s[2].v[0]);
}
// two literals are two objects, whatever they hold (x06)
static int two(int *p, int *q) { *p += 5; *q += 7; return *p * 100 + *q; }
static void literals(void) { int x = 1; printf("%d %d\n", two(&x, &x), two(&(int) {1}, &(int) {1})); }
// a static's member lent beside another of its members (u13)
struct st { int n, a[4], b[4]; };
static struct st S = {5, {1, 1, 1, 1}, {2, 3, 4, 5}};
static int cp(int *d, const int *s, int n) { for (int i = 0; i < n; i++) d[i] = s[i] * 2; return d[0]; }
static void members(void) { printf("%d %d\n", cp(S.a, S.b + 2, 2), S.a[1]); }
int main(void) { traced(); nested(); beside(); parts(); within(); literals(); members(); return 0; }
