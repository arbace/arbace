// An allocation a local of the caller's owns (SPEC.md §15.7.2, rule A, refs-rust-2-1223): the pointer is read from memory, the
// local, and the facts give no object; the printer's own facts (arbace.kernel.cfacts.alloc) prove it the only path to a fresh
// allocation, and the call lends it, `core::slice::from_raw_parts_mut(u, c2r_len1)` or `&mut *u`, null-able where no test covers
// it. A slice's length is bound where the block is made, the bytes malloc got over the element's size (0 for null); one object
// lent whole needs at least one element known before the run. The review of the cure round's programs (rr-*.c) are rows here.
// c2r-ref: fill.v slice-mut null
// c2r-ref: total.v slice null
// c2r-ref: scale.v slice-mut
// c2r-ref: bump.c ref-mut
// c2r-ref: twice.a - declined an allocation given twice in one call
// c2r-ref: twice.b - declined an allocation given twice in one call
// c2r-ref: keep.v - declined an allocation's pointer that goes elsewhere
// c2r-ref: tail.v - declined an address inside an allocation passed
// c2r-ref: grown.v slice null
// c2r-ref: inner.v slice null
// c2r-ref: outer.v slice null
// c2r-ref: peek.p - declined an allocation of no known size
// c2r-ref: peek2.p - declined an allocation of no known size
// c2r-ref: peekc.c - declined an allocation of no known size
// c2r-ref: whole.c ref
// c2r-ref: firsts.v slice
// c2r-ref-text: / 8u64) as usize
// c2r-ref: flexn.f ref-mut
// c2r-ref: head.v slice
// c2r-ref: total3.v slice
// c2r-ref: total2.v slice
// c2r-ref: both.v - declined an allocation's pointer that goes elsewhere
// c2r-ref: both2.v - declined an allocation's pointer that goes elsewhere
// c2r-ref: clobber.v - declined an allocation's pointer that goes elsewhere
// c2r-ref: use_then_drop.v - declined an allocation's pointer that goes elsewhere
// c2r-ref: totf.v slice null
// c2r-ref: total4.v slice null
// c2r-ref: at1.v ref null
// c2r-ref: inside_f.v slice null
// c2r-ref: poke.v - declined an allocation's pointer that goes elsewhere
// c2r-ref: peekw.p - declined an allocation of no known size
// c2r-ref: peekb.p - declined an allocation of no known size
// c2r-ref: pokew.p ref-mut
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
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
/* a single object lent whole: an allocation smaller than its type is none (the callees never read it here, k = 0: C is defined) */
static int peek(int k, const double *p) { return k ? (int) *p : 0; }
static int peek2(int k, const double *p) { return k ? (int) *p : 0; }
static long peekc(int k, const struct counter *c) { return k ? c->sum : 0; }
static long whole(const struct counter *c) { return c->sum; }
/* a slice of an allocation of bytes: its whole elements, by floor (malloc(12) of doubles is one); a structure with a flexible last
   member lent whole: its own size alone */
static double firsts(int n, const double *v) { double s = 0; for (int i = 0; i < n; i++) s += v[i]; return s; }
struct flex { int n; int d[]; };
static int flexn(struct flex *f) { f->n += 1; return f->n; }
/* a 64-bit count whose product wraps in size_t: the slice is what malloc got (two doubles here); a length whose name another variable
   takes at the call; memset and memmove give back the block, a second name beside the one lent */
static double head(size_t k, const double *v) { double s = 0; for (size_t i = 0; i < k && i < 1; i++) s += v[i]; return s; }
static double total3(int k, const double *v) { double s = 0; for (int i = 0; i < k; i++) s += v[i]; return s; }
static double both(int k, double *v, double *w) { v[0] = 1; w[0] = 2; return v[0] + k * 0; }
static double both2(int k, double *v, double *w) { v[0] = 1; w[0] = 3; return v[0] + k * 0; }
/* the reader's programs (the cure round): a length's name shadowed in a callee's caller (rr-shadow.c's run); memcpy's and
   memmove's result, the block, kept in a global the callee writes through or frees (rr-memret.c, rr-free.c); the caller frees
   between two lends of one owner (rr-free.c); an allocation made in a loop's first turn, its length's variable longer in the later
   ones (rr-loop2.c); a test before a second store (rr-null.c's t); a call in the branch of the test that leaves (rr-inside.c); the
   block's address kept as an integer (rr-uint.c) */
static double total2(int k, const double *v) { double s = 0; for (int i = 0; i < k; i++) s += v[i]; return s; }
static double run(int n) {
  double *w = malloc(n * sizeof *w);
  if (!w) return -1;
  for (int i = 0; i < n; i++) w[i] = i;
  double r;
  { int n = 1000; r = total2(2, w) + n * 0; }
  free(w);
  return r;
}
static double *gm;
static double clobber(int k, double *v) { v[0] = 1; gm[0] = 2; return v[0] + k * 0; }
static double use_then_drop(int k, double *v) { v[0] = 3; double r = v[0] + k * 0; free(gm); return r; }
static double totf(int k, const double *v) { double s = 0; for (int i = 0; i < k; i++) s += v[i]; return s; }
static double total4(int k, const double *v) { double s = 0; for (int i = 0; i < k; i++) s += v[i]; return s; }
static double loop2(void) {
  double *u;
  int k = 0;
  double acc = 0;
  while (k < 3) {
    int n = 2 + k;
    if (k == 0) { u = malloc(n * sizeof(double)); u[0] = 1; u[1] = 2; }
    acc += total4(2, u);
    k++;
  }
  free(u);
  return acc;
}
static int at1(const int *v) { return v[0]; }
static int nulls(void) {
  int *t = malloc(sizeof *t);
  if (!t) return 1;
  free(t);
  t = malloc(sizeof *t);
  *t = 4;
  int e = at1(t);
  free(t);
  return e;
}
static int inside_f(int k, const int *v) { if (!v) return -7; int s = 0; for (int i = 0; i < k; i++) s += v[i]; return s; }
static int inside_g(int k) {
  int *u = malloc(k * sizeof *u);
  if (!u) return inside_f(1, u);
  u[0] = k;
  int r = inside_f(1, u);
  free(u);
  return r;
}
static uintptr_t kept_i;
static double poke(int k, double *v) { for (int i = 0; i < k; i++) v[i] = 1; *(double *) kept_i = 2; return v[0]; }
/* a constant byte count that wraps or narrows in C (the reader's r3-wrap.c): unsigned int's 4294967295u + 9u is 8 bytes,
   (unsigned char)300 is 44, under structures of 16 and 64 bytes; sizeof is one whole */
struct pairw { long a, b; };
struct bigw { char b[64]; };
static long peekw(int k, const struct pairw *p) { return k ? p->b : 0; }
static int peekb(int k, const struct bigw *p) { return k ? p->b[63] : 0; }
static long pokew(int k, struct pairw *p) { if (k) p->b = 1; return 0; }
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
  int *g = malloc(m * sizeof(int));                   /* m is written twice: the length bound at the allocation */
  for (int i = 0; i < m; i++) g[i] = i + 1;
  printf("%g %g %d %ld %ld %g %g %d %g\n", total(n, u), total(4, w), c->n, c->sum, t, kept[0], tl, grown(m, g), outer(n, u));
  double *z = malloc(0);
  if (!z) return 1;
  double *o = malloc(1);
  if (!o) return 1;
  struct counter *s = malloc(sizeof(int));
  if (!s) return 1;
  struct counter *h = malloc(16);
  if (!h) return 1;
  h->sum = 4;
  printf("%d %d %ld %ld\n", peek(0, z), peek2(0, o), peekc(0, s), whole(h));
  free(z); free(o); free(s); free(h);
  double *d = malloc(12);
  if (!d) return 1;
  d[0] = 2.5;
  struct flex *x = malloc(sizeof(struct flex) + 3 * sizeof(int));
  if (!x) return 1;
  x->n = 2; x->d[2] = 7;
  int fl = flexn(x);
  printf("%g %d %d\n", firsts(1, d), fl, x->d[2]);
  free(d); free(x);
  size_t big = ((size_t) -1) / 8 + 3;
  double *bu = malloc(big * sizeof(double));
  if (!bu) return 1;
  bu[0] = 4.5;
  double *sh, r3;
  {
    const int k = 2;
    sh = malloc(k * sizeof *sh);
    if (!sh) return 1;
    sh[0] = 1; sh[1] = 2;
    { int k = 1000; r3 = total3(2, sh) + k * 0; }
  }
  double *a2 = malloc(2 * sizeof *a2);
  if (!a2) return 1;
  double *q = memset(a2, 0, 2 * sizeof *a2);
  double bo = both(2, a2, q);
  double *e2 = malloc(2 * sizeof *e2);
  if (!e2) return 1;
  double *q2 = memmove(e2, e2, 0);
  double bo2 = both2(2, e2, q2);
  printf("%g %g %g %g\n", head(big, bu), r3, bo, bo2);
  free(bu); free(sh); free(a2); free(e2);
  {
    const int n2 = 2;
    double *mu = malloc(n2 * sizeof *mu);
    if (!mu) return 1;
    memset(mu, 0, n2 * sizeof *mu);
    double *me = malloc(n2 * sizeof *me);
    if (!me) return 1;
    gm = memcpy(me, mu, n2 * sizeof *mu);
    double cb = clobber(n2, me);
    free(mu); free(me);
    double *fu = malloc(n2 * sizeof *fu);
    if (!fu) return 1;
    gm = memmove(fu, fu, 0);
    double fa = use_then_drop(n2, fu);
    double *ft = malloc(n2 * sizeof *ft);
    if (!ft) return 1;
    ft[0] = 1; ft[1] = 1;
    double fb = totf(n2, ft);
    free(ft);
    ft = malloc(n2 * sizeof *ft);
    if (!ft) return 1;
    ft[0] = 2; ft[1] = 2;
    fb += totf(n2, ft);
    free(ft);
    double *pu = malloc(n2 * sizeof *pu);
    if (!pu) return 1;
    kept_i = (uintptr_t) pu;
    double pk = poke(n2, pu);
    free(pu);
    /* inside_g(-1): malloc of 2^64 - 4 bytes gives null where it is called (-7), but u never leaves inside_g, so gcc -O2 and rustc
       -O may drop the call and take it as a success (-1), which C allows: only the sign is the program's answer */
    printf("%g %g %g %g %g %d %d %d %g\n", run(3), cb, fa, fb, loop2(), nulls(), inside_g(5), inside_g(-1) < 0, pk);
  }
  {
    struct pairw *s = malloc(4294967295u + 9u);
    if (!s) return 1;
    struct bigw *g = malloc((unsigned char) 300);
    if (!g) return 1;
    struct pairw *e = malloc(sizeof(struct pairw));
    if (!e) return 1;
    printf("%ld %d %ld\n", peekw(0, s), peekb(0, g), pokew(1, e) + e->b);
    free(s); free(g); free(e);
  }
  free(u); free(w); free(c); free(l); free(e); free(f); free(g);
  return 0;
}
