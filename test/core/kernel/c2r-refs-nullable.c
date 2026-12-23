// A null-able parameter that is written is an Option<&mut T>, borrowed by each use: read inside its own place, or lent beside
// another use, it is named once after the test that shows it is not null (SPEC.md §15.7.2). From the review of refs-rust-1222.
// c2r-ref: push.s ref-mut null
// c2r-ref: push2.s ref-mut null
// c2r-ref: top.s ref-mut null
// c2r-ref: self.v slice-mut null
// c2r-ref: go.s ref-mut null
// c2r-ref: part.s ref-mut null
// c2r-ref: twice.p ref-mut null
// c2r-ref: inner.s ref-mut null
// c2r-ref: other.s ref-mut null
// c2r-ref: either.s ref-mut null
// c2r-ref: chosen.s ref-mut null
// c2r-ref: looped.s ref-mut null
// c2r-ref: handed.s ref-mut null
// c2r-ref: labelled.s ref-mut null
// c2r-ref: unproved.s - declined a null-able reference used while it is lent
// c2r-ref: lent.p - declined a null-able reference used while it is lent
#include <stdio.h>
struct st { int n, m; int a[4], b[4]; };
static void swap2(int *x, int *y) { int t = *x; *x = *y; *y = t; }
static int rd(const int *p, int n) { return *p * n; }
static int cp(int *d, const int *s, int n) { for (int i = 0; i < n; i++) d[i] = s[i] * 2; return d[0]; }
static int sum(const int *v, int n) { int t = 0; for (int i = 0; i < n; i++) t += v[i]; return t; }
static void push(struct st *s, int x) { if (!s) return; s->a[s->n] = x; s->n++; }
static void push2(struct st *s, int x) { if (s == 0) return; s->a[s->n++] = x; }
static int top(struct st *s) { if (!s) return -1; s->m = 1; return s->a[s->n - 1]; }
static int self(int *v) { if (!v) return 0; v[v[0]] = 2; v[v[1]] += v[2]; return v[v[0]]; }
static int go(struct st *s) { if (!s) return 0; swap2(&s->n, &s->m); return cp(s->a, s->b, 4) + s->n; }
static int part(struct st *s) { if (!s) return 0; s->n = 1; return rd(&s->a[s->n], s->n) + sum(s->a + s->n, 4 - s->n) + sum(&s->a[s->n], s->n); }
static int twice(int *p) { if (!p) return 0; int r = rd(p, *p = 4); r += rd(p, ++*p) + rd(p, *p); return r; }
static int inner(struct st *s, int k) { int r = k; if (s) { s->b[s->n & 3] = k; r += s->b[s->n & 3]; } return r + (s != 0); }
static int other(struct st *s) { if (!s) { return 9; } else { s->a[s->m & 3] = 5; } return s->a[s->m & 3]; }
static int either(struct st *s, int k) { if (!s || k < 0) return k; s->a[s->n & 3] = k; return s->a[s->n & 3] + 1; }
static int chosen(struct st *s, int k) { return s && k ? s->b[s->m & 3] * k + (s->a[s->m & 3] = k) : -k; }
static int looped(struct st *s, int n) { int t = 0; for (int i = 0; i < n; i++) { if (!s) continue; s->a[s->n & 3] += i; t += s->a[s->n & 3]; } return t + (s ? s->n : 0); }
static int handed(struct st *s) { if (!s) return 3; push(s, 6); inner(s, 2); return top(s) + s->n; }
static int labelled(struct st *s, int k) { int t = 1; if (!s) { if (k) goto out; return 5; } s->n = 2; t = 2; out: return t + (s ? s->n : 0); }
static int unproved(struct st *s, int k) { if (k) { s->a[s->n & 3] = k; } return k; }
static int raw(const int *p, int n) { return *p * n; }
static int lent(int *p, int k) { int r = p != 0; if (k) { *p += r; r = raw(p, *p); } return r; }
static void show(const struct st *s) { printf("%d %d | %d %d\n", s->n, s->m, sum(s->a, 4), sum(s->b, 4)); }
int main(void) {
  struct st s = {0, 2, {1, 1, 1, 1}, {1, 2, 3, 4}}; int v[3] = {1, 2, 5}, x = 1;
  struct st u = {1, 0, {0}, {0}}; int y = 3;
  push(&s, 3); push(0, 1); push2(&s, 4); push2(0, 3); show(&s);
  printf("%d %d\n", top(&s), top(0)); printf("%d %d %d\n", self(v), self(0), v[1]); show(&s);
  printf("%d %d\n", go(&s), go(0)); show(&s);
  printf("%d %d %d %d\n", part(&s), part(0), twice(&x), twice(0));
  printf("%d %d %d %d\n", inner(&s, 3), inner(0, 3), other(&s), other(0)); show(&s);
  printf("%d %d %d %d\n", either(&s, 4), either(0, 4), either(&s, -4), chosen(&s, 5) + chosen(0, 5) + chosen(&s, 0)); show(&s);
  printf("%d %d %d %d\n", looped(&s, 3), looped(0, 3), (s.n = 1, handed(&s)), handed(0)); show(&s);
  printf("%d %d %d\n", labelled(&s, 0), labelled(0, 0), labelled(0, 1));
  printf("%d %d %d %d\n", unproved(&u, 2), unproved(0, 0), lent(&y, 2), lent(0, 0)); printf("%d %d\n", u.a[1], y);
  return 0;
}
