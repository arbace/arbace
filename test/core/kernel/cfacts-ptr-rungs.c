// The shapes of rungs-by-hand-1222 (eight C programs with their Rust and Go written by hand, the Rust compiled by rustc 1.99.1
// and run): Arbace's own C, each parameter's answer beside it as in cfacts-ptr-params.c. Where the answer is a cause, the shape the
// hand-written form uses stands after it: the widenings to come (doc/core/SPEC.md §15.7.1).
#include <stdio.h>
#include <stdlib.h>

// 1: scans to a length (by hand: &[f64], &mut [f64])
static int below(int n, const double c[], const double b[], const double w[], double x) {  //: below.c slice len n, below.b slice len n, below.w slice len n
  int k = 0;
  double q = 1.0;
  for (int i = 0; i < n; i++) {
    if (q != 0.0) q = (c[i] - x) - w[i] / q;
    else q = (c[i] - x) - b[i] * 4.0;
    if (q < 0) k++;
  }
  return k;
}
static void diag(int n, double *c, double *b) {                               //: diag.c slice-mut len n, diag.b slice-mut len n
  for (int i = 0; i < n; i++) { b[i] = i * 0.5; c[i] = (double) (i + 1) * (i + 2); }
}

// 2 and 8: a pointer stepped to an end and returned (by hand: a slice and an index)
static char *field(char *p, char *lim, int tab) {                             //: field.p - reassigned, field.lim - compared
  while (p < lim && *p != tab) ++p;
  return p;
}
static char *stamp(char *dest, char c) { dest[0] = c; return dest; }          //: stamp.dest - returned

// 3: out-parameters: bound and count stored first, then read (by hand: the results; make's too, whose exit after its store
// may not hand v back); e read before it is written (by hand: &mut)
static void make(int n, double **v) {                                         //: make.v ref-mut
  *v = calloc(n, sizeof **v);
  if (*v == NULL) exit(2);
}
static void range(const double *c, int n, double *bound, int *count) {        //: range.c slice len n, range.bound out, range.count out
  double lo = c[0], hi = c[0];
  for (int i = 1; i < n; i++) { if (c[i] < lo) lo = c[i]; if (c[i] > hi) hi = c[i]; }
  *bound = (hi - lo) / n;
  *count = 0;
  for (int i = 0; i < n; i++) if (c[i] > *bound) *count = *count + 1;
}
static int halvings(double x, int *e) {                                       //: halvings.e ref-mut
  if (x != x) return -1;
  while (x >= 2.0) { x /= 2.0; *e += 1; }
  return 0;
}

// 4: a tree of the heap (by hand: &TreeNode over an owned tree)
struct tree { struct tree *left, *right; };
static long check(struct tree *t) { return t->left ? 1 + check(t->left) + check(t->right) : 1; }  //: check.t - source loaded

// 5: a swap whose two pointers may be equal (by hand: Cell, or the slice's own swap)
static void swap(int *a, int *b) { int t = *a; *a = *b; *b = t; }             //: swap.a ref-mut borrow two-names, swap.b ref-mut borrow two-names
static int second(int *p) { return p[1]; }                                    //: second.p slice
static void pairs(int *base, int n) {                                         //: pairs.base slice-mut borrow passed-to
  for (int i = 0; i < n; i++) for (int j = n - 1; j >= i; j--) swap(&base[i], &base[j]);
}

// 6: a matrix by rows (by hand: &[[i32; 2]])
static int trace(int a[][2]) { int s = 0; for (int j = 0; j < 2; ++j) s += a[j][0] + a[j][1]; return s; }  //: trace.a slice
static void rows(unsigned char *map, int width, int n) {                      //: rows.map - copied
  for (int y = 0; y < n; y++) { unsigned char *row = map + width * y; for (int x = 0; x < width; x++) row[x] |= 1; }
}

// 7: a string to its 0 (by hand: &[u8] and an index)
static int digits(const char *s) { int n = 0; while (*s) n = 10 * n + (*s++ - '0'); return n; }  //: digits.s - reassigned

int main(void) {
  enum { N = 12 };
  double c[N], b[N], w[N], *heap, bound;
  int count, e = 0, v[7] = {5, 3, 9, 1, 0, 7, 2}, x = 4, y = 5, m[3][2] = {{10, 20}, {30, 40}, {50, 60}};
  char s[] = "alpha:beta";
  unsigned char map[12] = {0};
  struct tree *t = calloc(1, sizeof *t);
  diag(N, c, b);
  for (int i = 0; i < N; i++) w[i] = b[i] * b[i];
  printf("%d %d\n", below(N, c, b, w, 19.0), below(5, c, b, w, 30.0));
  make(4, &heap);
  range(c, N, &bound, &count);
  printf("%.2f %d %d %d\n", bound, count, halvings(10.0, &e), e);
  swap(&x, &x); swap(&x, &y); pairs(v, 7); pairs(v + 2, 3);
  rows(map, 3, 4);
  printf("%d %d %d %d %ld %d\n", second(v), trace(m), trace(m + 1), digits("42"), check(t), (int) (field(s, s + 10, ':') - s));
  printf("%s %d\n", stamp(s, 'A'), map[3]);
  return 0;
}
