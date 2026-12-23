// An allocation a local of the caller's owns (SPEC.md §15.7.2, rule A, refs-rust-2-1223): the pointer is read from memory, the
// local, and the facts give no object; the printer's own facts (arbace.kernel.cfacts.alloc) prove it the only path to a fresh
// allocation, and the call lends it, `core::slice::from_raw_parts_mut(u, n)` or `&mut *u`, null-able where no test covers it.
// c2r-ref: fill.v slice-mut null
// c2r-ref: total.v slice null
// c2r-ref: scale.v slice-mut
// c2r-ref: bump.c ref-mut
// c2r-ref: twice.a - declined an allocation given twice in one call
// c2r-ref: twice.b - declined an allocation given twice in one call
// c2r-ref: keep.v - declined an allocation's pointer that goes elsewhere
// c2r-ref: tail.v - declined an address inside an allocation passed
// c2r-ref: grown.v - declined an allocation of no known length
// c2r-ref: inner.v slice null
// c2r-ref: outer.v slice null
#include <stdio.h>
#include <stdlib.h>
struct counter { int n; long sum; };
static double *kept;
static void fill(int n, double *v) { for (int i = 0; i < n; i++) v[i] = i * 0.5; }
static double total(int n, const double *v) { double s = 0; for (int i = 0; i < n; i++) s += v[i]; return s; }
static void scale(int n, double *v, double k) { for (int i = 0; i < n; i++) v[i] *= k; }
static void bump(struct counter *c, long x) { c->n++; c->sum += x; }
static long twice(const long *a, const long *b) { return a[0] + b[1]; }
static void keep(double *v) { v[0] = 1; }
static double tail(const double *v) { return v[0]; }
static int grown(int n, const int *v) { int s = 0; for (int i = 0; i < n; i++) s += v[i]; return s; }
static double inner(int n, const double *v) { return v[n - 1]; }
static double outer(int n, const double *v) { return inner(n, v) + v[0]; }
int main(void) {
  const int n = 6;
  double *u = malloc(n * sizeof(double));            /* untested: fill.v and total.v are null-able */
  fill(n, u);
  double *w = calloc(4, sizeof *w);
  if (!w) return 1;                                  /* tested: scale.v is not */
  scale(4, w, 3.0);
  struct counter *c = malloc(sizeof *c);
  if (c == NULL) return 1;
  c->n = 0; c->sum = 0;
  bump(c, 5); bump(c, 7);
  long *l = malloc(2 * sizeof(long));
  l[0] = 40; l[1] = 2;
  long t = twice(l, l);
  double *e = malloc(3 * sizeof(double));
  kept = e;                                           /* the pointer goes elsewhere */
  keep(e);
  double *f = malloc(4 * sizeof(double));
  f[1] = 9;
  double tl = tail(f + 1);
  int m = 2;
  if (c->n > 1) m = 3;
  int *g = malloc(m * sizeof(int));                   /* m is written twice: no length to name */
  for (int i = 0; i < m; i++) g[i] = i + 1;
  printf("%g %g %d %ld %ld %g %g %d %g\n", total(n, u), total(4, w), c->n, c->sum, t, kept[0], tl, grown(m, g), outer(n, u));
  free(u); free(w); free(c); free(l); free(e); free(f); free(g);
  return 0;
}
